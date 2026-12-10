"""Verify, install, register, gate and document one recovered function.

The close-out sequence that used to be a dozen manual commands:

1. build the supplied source with the target's exact compiler/flags and require
   a byte-identical function;
2. write a canonical guarded source under decomp/src/<unit>/;
3. register it in config/retail-functions.json;
4. run the full gate (run_matches, metrics --verify, compile_all, asm_verify,
   remaining status);
5. recompute the headline C-only and combined coverage in STATUS.md/README.md.

Nothing is written to the manifest or docs unless the byte comparison succeeds.

    python decomp/tools/finalize.py --address 0x381b80 \
        --source decomp/build/mutate/381b80/best.cpp \
        --symbol emf2_normal_stand_up__FP15classEMNPC_CORE \
        --defsym DAT_004b1ee8=0x4b1ee8 --gp 0x4b8a70 \
        --note "state 0 stores +8 before the call, then +0xa in the delay slot"

Use --dry-run to verify only, --no-gate for a quick registration, and
--ledger-anchor/--ledger-row to insert a STATUS.md table row.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402


def canonical_source(function, text, note=''):
    name = function['name']
    guard = 'RECOVERED_%s_CPP' % re.sub(r'[^A-Za-z0-9]', '_', name).upper()
    header = []
    header.append('// Recovered from %s: %s at %s, %d bytes.' % (
        Path(wb.unit_for(function)).stem + '.cpp' if function.get('units') else 'retail',
        name, wb.hexaddr(function['address']), function['size']))
    for line in note.splitlines():
        if line.strip():
            header.append('// ' + line.strip())
    header.append('')
    body = text
    if not re.search(r'^#ifndef\s+%s' % re.escape(guard), body, re.MULTILINE):
        body = '#ifndef %s\n#define %s\n\n%s\n\n#endif\n' % (guard, guard, body.rstrip())
    return '\n'.join(header) + '\n' + body


def run(command, *, log, timeout=1800):
    log.parent.mkdir(parents=True, exist_ok=True)
    with log.open('w', encoding='utf-8') as handle:
        process = subprocess.run(command, cwd=str(wb.PROJECT), stdout=handle,
                                 stderr=subprocess.STDOUT, text=True,
                                 timeout=timeout)
    return process.returncode


def gate(jobs=16, timeout=1800):
    logs = wb.FINALIZE
    steps = [
        ('vu0', [sys.executable, 'decomp/tools/check_vu0.py']),
        ('inline_asm', [sys.executable, 'decomp/tools/asm_check.py',
                        '--report']),
        ('gate', [sys.executable, 'decomp/tools/run_matches.py',
                  'decomp/config/retail-functions.json', '--attempts', '3',
                  '--seconds', '2400', '--state',
                  'decomp/build/retail-functions.results.json', '--objdump',
                  'decomp/build/toolchains/ps2dev/ee/bin/'
                  'mips64r5900el-ps2-elf-objdump.exe', '--jobs', str(jobs)]),
        # run_matches compares code only; pinned jump tables and data too
        ('data', [sys.executable, 'decomp/tools/data_audit.py',
                  '--jobs', str(jobs), '--report',
                  '--known', 'decomp/config/data-audit-known.json']),
        ('metrics', [sys.executable, 'decomp/tools/metrics.py',
                     'SLES_529.50', '--verify', '--jobs', str(jobs),
                     '--output', 'decomp/build/retail-metrics.json']),
        ('compile', [sys.executable, 'decomp/tools/compile_all.py',
                     '--jobs', str(jobs)]),
        ('asm', [sys.executable, 'decomp/tools/asm_verify.py',
                 '--jobs', str(jobs)]),
        ('remaining', [sys.executable, 'decomp/tools/remaining.py', 'status']),
    ]
    results = {}
    for name, command in steps:
        print('gate:', name)
        results[name] = run(command, log=logs / (name + '.log'), timeout=timeout)
        if results[name]:
            tail = (logs / (name + '.log')).read_text(encoding='utf-8',
                                                       errors='replace')
            print('GATE FAILED:', name)
            print('\n'.join(tail.splitlines()[-25:]))
            return False, results
    return True, results


def coverage():
    metrics = wb.load_json(wb.METRICS, {})
    c_count = int(metrics.get('verified_byte_matching_functions', 0))
    c_bytes = int(metrics.get('verified_code_bytes', 0))
    total_count = int(metrics.get('identified_functions', 5456))
    total_bytes = int(metrics.get('identified_code_bytes', 2977896))
    asm = wb.asm_entries()
    asm_count = len(asm)
    asm_bytes = sum(int(entry.get('size', 0)) for entry in asm)
    # Read the manifest from disk: finalize.py resolved the function before
    # registration, and workbench caches that earlier snapshot.
    c_entries = wb.load_json(wb.MANIFEST, {'functions': []}).get('functions', [])
    c_addrs = {int(entry['address'], 16) for entry in c_entries}
    asm_addrs = {int(entry['address'], 16) for entry in asm}
    shared = c_addrs & asm_addrs
    by_address = {int(entry['address'], 16): entry for entry in c_entries}
    shared_bytes = sum(int(by_address[address].get('size', 0))
                       for address in shared)
    shared_names = []
    for address in sorted(shared):
        symbol = by_address[address].get('symbol') or wb.symbol_at(address)
        shared_names.append('`%s`' % symbol.split('__', 1)[0])
    combined_count = c_count + asm_count - len(shared)
    combined_bytes = c_bytes + asm_bytes - shared_bytes
    asm_only = [entry for entry in asm
                if int(entry['address'], 16) not in c_addrs]
    import asm_check
    asm_rows = [row for row in asm_check.audit() if row['address'] in c_addrs]
    asmc_count = len(asm_rows)
    asmc_bytes = sum(row['size'] for row in asm_rows)
    clean_count = c_count - asmc_count
    clean_bytes = c_bytes - asmc_bytes
    family = wb.load_json(wb.FAMILY_REPORT, {})
    family_totals = family.get('totals') or {}
    # Third-party library code whose C is recovered but which no compiler we
    # have reproduces (config/third-party.json): done with a caveat, never
    # counted as clean C, and left out of the backlog.
    third = wb.load_json(wb.DECOMP / 'config' / 'third-party.json',
                         {'functions': []}).get('functions', [])
    third = [entry for entry in third
             if int(entry['address'], 16) not in c_addrs]
    tp_count = len(third)
    tp_bytes = sum(int(entry.get('size', 0)) for entry in third)
    return {
        'asm_only_count': len(asm_only),
        'asm_only_bytes': sum(int(entry.get('size', 0)) for entry in asm_only),
        'family_count': int(family_totals.get('family_targets', 0)),
        'family_bytes': int(family_totals.get('family_bytes', 0)),
        'c_count': c_count, 'c_bytes': c_bytes,
        'asmc_count': asmc_count, 'asmc_bytes': asmc_bytes,
        'clean_count': clean_count, 'clean_bytes': clean_bytes,
        'clean_count_pct': 100.0 * clean_count / total_count,
        'clean_bytes_pct': 100.0 * clean_bytes / total_bytes,
        'total_count': total_count, 'total_bytes': total_bytes,
        'asm_count': asm_count, 'asm_bytes': asm_bytes,
        'shared_count': len(shared), 'shared_bytes': shared_bytes,
        'shared_names': ', '.join(shared_names),
        'combined_count': combined_count, 'combined_bytes': combined_bytes,
        'c_count_pct': 100.0 * c_count / total_count,
        'c_bytes_pct': 100.0 * c_bytes / total_bytes,
        'combined_count_pct': 100.0 * combined_count / total_count,
        'combined_bytes_pct': 100.0 * combined_bytes / total_bytes,
        'tp_count': tp_count, 'tp_bytes': tp_bytes,
        'tp_names': ', '.join('`%s`' % entry.get('symbol', entry['address'])
                              for entry in third),
        'done_count': clean_count + tp_count,
        'done_bytes': clean_bytes + tp_bytes,
        'done_count_pct': 100.0 * (clean_count + tp_count) / total_count,
        'done_bytes_pct': 100.0 * (clean_bytes + tp_bytes) / total_bytes,
        'remaining_count': total_count - c_count - tp_count,
        'remaining_bytes': total_bytes - c_bytes - tp_bytes,
        'average_remaining': (total_bytes - c_bytes - tp_bytes)
                             / max(1, total_count - c_count - tp_count),
    }


def update_docs(stats, ledger_anchor=None, ledger_row=None):
    status = wb.DECOMP / 'STATUS.md'
    text = status.read_text(encoding='utf-8')
    replacements = {
        r'\| Verified byte-identical \|[^\n]*':
            '| Verified byte-identical | {k:,} / {total:,} debug-derived ranges '
            'in clean C ({kp:.4f}%); plus {a:,} in C with inline asm '
            '({c:,} / {cp:.4f}% with them) |'.format(
                k=stats['clean_count'], total=stats['total_count'],
                kp=stats['clean_count_pct'], a=stats['asmc_count'],
                c=stats['c_count'], cp=stats['c_count_pct']),
        r'\| Verified code bytes \|[^\n]*':
            '| Verified code bytes | {k:,} / {t:,} in clean C ({kp:.4f}%); '
            'plus {a:,} in C with inline asm ({b:,} / {bp:.4f}% with them) |'.format(
                k=stats['clean_bytes'], t=stats['total_bytes'],
                kp=stats['clean_bytes_pct'], a=stats['asmc_bytes'],
                b=stats['c_bytes'], bp=stats['c_bytes_pct']),
        r'\| (?:Third-party, not reproducible|Documented exceptions) \|[^\n]*':
            '| Documented exceptions | {n:,} function(s) / {b:,} bytes '
            '({names}): third-party code or original hand-written assembly that no '
            'compiler we have rebuilds byte for byte; left out of the C build, not '
            'counted as clean C (config/third-party.json). Clean C plus '
            'these: {dc:,} / {t:,} ({dcp:.4f}%), {db:,} / {tb:,} bytes '
            '({dbp:.4f}%) |'.format(
                n=stats['tp_count'], b=stats['tp_bytes'],
                names=stats['tp_names'] or 'none', dc=stats['done_count'],
                t=stats['total_count'], dcp=stats['done_count_pct'],
                db=stats['done_bytes'], tb=stats['total_bytes'],
                dbp=stats['done_bytes_pct']),
        r'\| Recovered sources \|[^\n]*':
            '| Recovered sources | {c:,}, all byte-exact; {a:,} of them use '
            'inline asm outside vu0.h (build/asm_audit.md) |'.format(
                c=stats['c_count'], a=stats['asmc_count']),
        r'\| Combined with assembly \|[^\n]*':
            '| Combined with assembly | {cc:,} / {tc:,} ({cp:.4f}%), '
            '{cb:,} / {tb:,} bytes ({bp:.4f}%) after deduplicating the '
            '{s} shared ranges ({sn}; {sb} bytes; the naive '
            'manifest+assembly sum is {naive:,} / {naiveb:,}) |'.format(
                cc=stats['combined_count'], tc=stats['total_count'],
                cp=stats['combined_count_pct'], cb=stats['combined_bytes'],
                tb=stats['total_bytes'], bp=stats['combined_bytes_pct'],
                s=stats['shared_count'], sb=stats['shared_bytes'],
                sn=stats['shared_names'],
                naive=stats['c_count'] + stats['asm_count'],
                naiveb=stats['c_bytes'] + stats['asm_bytes']),
        r'\| Assembly transcription corpus \|[^\n]*':
            '| Assembly transcription corpus | {a:,} ranges / {ab:,} bytes, '
            'all reassembled exactly |'.format(a=stats['asm_count'],
                                               ab=stats['asm_bytes']),
        r'The manifest is now [\d,]+ entries\.':
            'The manifest is now {c:,} entries.'.format(c=stats['c_count']),
        r'The (?:remaining|C-only) backlog is [^\n]*':
            'The C-only backlog is {r:,} functions / {rb:,} bytes, average '
            '{avg:,.0f} bytes; {ao:,} of them already have assembly '
            'transcription.'.format(r=stats['remaining_count'],
                                   rb=stats['remaining_bytes'],
                                   avg=stats['average_remaining'],
                                   ao=stats['asm_only_count']),
        r'Most of them call other\s+functions \([\d,]+ of the [\d,]+ ranked\)\.':
            'The family-ranked subset is {fc:,} functions / {fb:,} bytes.'.format(
                fc=stats['family_count'], fb=stats['family_bytes']),
        r'The family-ranked subset is [\d,]+ functions / [\d,]+ bytes\.':
            'The family-ranked subset is {fc:,} functions / {fb:,} bytes.'.format(
                fc=stats['family_count'], fb=stats['family_bytes']),
    }
    for pattern, value in replacements.items():
        text = re.sub(pattern, value, text)
    if ledger_row and ledger_anchor:
        index = text.find(ledger_anchor)
        if index >= 0:
            end = text.find('\n', index)
            text = text[:end + 1] + ledger_row.rstrip() + '\n' + text[end + 1:]
        else:
            print('warning: ledger anchor not found:', ledger_anchor)
    status.write_text(text, encoding='utf-8')

    readme = wb.DECOMP / 'README.md'
    text = readme.read_text(encoding='utf-8')
    words = number_words(stats['c_count'])
    words = words[0].upper() + words[1:]
    c_only = ('{words} retail functions are verified byte-identical '
              'against the retail executable, with recovered source for {c:,}. '
              'Clean C (no inline asm outside vu0.h) covers {k:,} / {t:,} '
              'debug-derived ranges ({kp:.4f}%) and {kb:,} / {tb:,} '
              'debug-derived code bytes ({kbp:.4f}%); the other {a:,} '
              'functions / {ab:,} bytes are C with inline asm.').format(
                  words=words, c=stats['c_count'], k=stats['clean_count'],
                  t=stats['total_count'], kp=stats['clean_count_pct'],
                  kb=stats['clean_bytes'], tb=stats['total_bytes'],
                  kbp=stats['clean_bytes_pct'], a=stats['asmc_count'],
                  ab=stats['asmc_bytes'])
    text = re.sub(r'[A-Z][a-z -]*? thousand [^\n]*?retail functions are verified '
                  r'byte-identical[^\n]*?(?:bytes \([0-9.]+%\)|C with inline asm)\.',
                  c_only, text, count=1)
    combined = ('Counting the {a:,} verified assembly ranges and deduplicating '
                'the {s} shared ranges, combined coverage is {cc:,} / {t:,} '
                '({cp:.4f}%) and {cb:,} / {tb:,} bytes ({bp:.4f}%).').format(
                    a=stats['asm_count'], s=stats['shared_count'],
                    cc=stats['combined_count'], t=stats['total_count'],
                    cp=stats['combined_count_pct'], cb=stats['combined_bytes'],
                    tb=stats['total_bytes'], bp=stats['combined_bytes_pct'])
    text = re.sub(r'Counting the [\d,]+ verified assembly ranges[^\n]*?bytes '
                  r'\([0-9.]+%\)\.', combined, text, count=1)
    paragraph = ('Coverage is {c:,} of {t:,} debug-derived ranges verified '
                 'byte-identical, with\nrecovered source for {c:,}, and {b:,} of '
                 '{tb:,} debug-derived code bytes\ncovered.').format(
                     c=stats['c_count'], t=stats['total_count'],
                     b=stats['c_bytes'], tb=stats['total_bytes'])
    text = re.sub(r'Coverage is [\d,]+ of [\d,]+ debug-derived ranges verified '
                  r'byte-identical, with\nrecovered source for [\d,]+, and [\d,]+ '
                  r'of [\d,]+ debug-derived code bytes\ncovered\.', paragraph, text)
    readme.write_text(text, encoding='utf-8')


def number_words(value):
    small = {0: 'zero', 1: 'one', 2: 'two', 3: 'three', 4: 'four', 5: 'five',
             6: 'six', 7: 'seven', 8: 'eight', 9: 'nine', 10: 'ten',
             11: 'eleven', 12: 'twelve', 13: 'thirteen', 14: 'fourteen',
             15: 'fifteen', 16: 'sixteen', 17: 'seventeen', 18: 'eighteen',
             19: 'nineteen'}
    tens = {2: 'twenty', 3: 'thirty', 4: 'forty', 5: 'fifty', 6: 'sixty',
            7: 'seventy', 8: 'eighty', 9: 'ninety'}
    if value in small:
        return small[value]
    if value < 100:
        return tens[value // 10] + ('-' + small[value % 10] if value % 10 else '')
    if value < 1000:
        rest = value % 100
        return (small[value // 100] + ' hundred' +
                (' and ' + number_words(rest) if rest else ''))
    if value < 1_000_000:
        rest = value % 1000
        return (number_words(value // 1000) + ' thousand' +
                (' ' + number_words(rest) if rest else ''))
    return '{:,}'.format(value)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--symbol')
    parser.add_argument('--size', type=lambda value: int(value, 0))
    parser.add_argument('--like', help='copy compiler/opt/flags/defsyms from this manifest address')
    parser.add_argument('--opt')
    parser.add_argument('--compiler', type=Path)
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--gp')
    parser.add_argument('--rodata')
    parser.add_argument('--sdata')
    parser.add_argument('--data')
    parser.add_argument('--note', default='')
    parser.add_argument('--ledger-anchor')
    parser.add_argument('--ledger-row')
    parser.add_argument('--jobs', type=int, default=16)
    parser.add_argument('--timeout', type=int, default=1800)
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--no-gate', action='store_true')
    parser.add_argument('--no-docs', action='store_true')
    parser.add_argument('--keep-guard', action='store_true',
                        help='do not add a recovered guard if the source has none')
    args = parser.parse_args(argv)

    function = wb.resolve(args.address, quiet=True)
    # Refuse an address that is already registered before anything is built
    # or installed: installing would overwrite the matched source in src/.
    # Moving a registered entry to new flags or a new source goes through
    # register_function.py --replace (or a cp over the registered source).
    registered = {str(entry.get('address', '')).lower() for entry in
                  wb.load_json(wb.MANIFEST, {'functions': []}).get('functions', [])}
    if wb.hexaddr(function['address']).lower() in registered and not args.dry_run:
        print('REFUSED: %s is already registered in %s; src/ was not touched. '
              'Use register_function.py --replace to change its build.' % (
                  wb.hexaddr(function['address']), wb.MANIFEST))
        return 4
    if args.size:
        function['size'] = args.size
    if args.symbol:
        function['symbol'] = args.symbol
    config = wb.default_config(args.like) if args.like else wb.default_config()
    if not args.like and function.get('entry'):
        stored = wb.entry_variant(function['address'])
        if stored:
            config = stored
            config.pop('source', None)
    config['opt'] = args.opt or config.get('opt', '-O3')
    if args.compiler:
        config['compiler'] = args.compiler
    if args.flag:
        config['flags'] = list(args.flag)
    if args.defsym:
        config['defsyms'] = list(dict.fromkeys(
            list(config.get('defsyms') or ()) + list(args.defsym)))
    config['gp'] = args.gp or config.get('gp')
    config['rodata'] = args.rodata or config.get('rodata')
    config['sdata'] = args.sdata or config.get('sdata')
    config['data'] = args.data or config.get('data')

    source = args.source.resolve()
    if not source.exists():
        raise SystemExit('source missing: %s' % source)
    import asm_check
    asm_count, _ = asm_check.scan_text(source.read_text(encoding='utf-8',
                                                        errors='replace'))
    if asm_count:
        print('REFUSED: %d inline asm statement(s) outside vu0.h (asm("nop") '
              'filler included). Only vu0.h helpers may use asm; see '
              'TOOLS.md, "Inline asm rule".' % asm_count)
        return 3
    result = wb.build_score(source, function, config,
                            work=wb.FINALIZE / ('%x_verify' % function['address']))
    print(wb.score_text(result))
    if result.get('error'):
        print(result['error'])
        return 2
    if not result.get('ok'):
        print('NOT BYTE-IDENTICAL: refusing to register')
        if result.get('diff', 0) <= 40:
            import diffclass
            summary = diffclass.compare_code(result['expected'], result['actual'],
                                             function['address'])
            print(diffclass.format_summary(summary))
        return 1

    # The compiled symbol is authoritative when the user did not pin one.
    candidate = wb.Elf(str(Path(result['work']) / 'candidate.elf'))
    defined = candidate.functions_at(function['address'])
    if args.symbol and args.symbol not in defined:
        print('symbol mismatch: expected %s, ELF defines %s' % (
            args.symbol, ', '.join(defined) or '(none)'))
        return 1
    if not args.symbol and defined:
        function['symbol'] = defined[0]

    # The code compare above ignores pinned data sections. A wrong switch jump
    # table or float constant there still scores 0 words (0x22afc0), so check
    # every pinned section word by word, as the gate's data_audit step does.
    if any(config.get(pin) for pin in ('rodata', 'data', 'sdata')):
        import data_audit
        diffs = data_audit.data_check(Path(result['work']) / 'candidate.elf', config)
        if diffs:
            print('PINNED DATA DIFFERS: refusing to register (%d word(s))' % len(diffs))
            for section, address, built, want in diffs[:12]:
                print('  %s 0x%x built %s retail %s' % (
                    section, address,
                    'unreadable' if built is None else '0x%08x' % built,
                    'unreadable' if want is None else '0x%08x' % want))
            return 5
        print('pinned data: identical')

    if args.dry_run:
        print('dry run: byte-identical; source would be installed at',
              wb.DECOMP / 'src' / wb.unit_for(function) / wb.source_name(function))
        return 0

    unit = wb.unit_for(function)
    directory = wb.DECOMP / 'src' / unit
    directory.mkdir(parents=True, exist_ok=True)
    destination = directory / wb.source_name(function)
    text = source.read_text(encoding='utf-8')
    if args.keep_guard:
        destination.write_text(text, encoding='utf-8')
    else:
        destination.write_text(canonical_source(function, text, args.note),
                               encoding='utf-8')
    relative = destination.relative_to(wb.DECOMP).as_posix()
    print('installed', destination)

    command = [sys.executable, 'decomp/tools/register_function.py',
               '--address', wb.hexaddr(function['address']),
               '--size', str(function['size']),
               '--symbol', function['symbol'],
               '--source', relative,
               '--opt=' + config.get('opt', '-O3'),
               '--compiler', Path(config['compiler']).parent.name]
    for flag in config.get('flags') or ():
        command.append('--flag=' + flag)
    for definition in config.get('defsyms') or ():
        command.append('--defsym=' + definition)
    if config.get('gp'):
        command.extend(['--gp', str(config['gp'])])
    if config.get('rodata'):
        command.extend(['--rodata', str(config['rodata'])])
    if config.get('sdata'):
        command.extend(['--sdata', str(config['sdata'])])
    if config.get('data'):
        command.extend(['--data', str(config['data'])])
    print('running:', ' '.join(command))
    register = subprocess.run(command, cwd=str(wb.PROJECT), text=True,
                              capture_output=True)
    print(register.stdout.strip())
    if register.returncode:
        print(register.stderr.strip()[-2000:])
        return register.returncode

    if args.no_gate:
        print('gate skipped (--no-gate)')
        return 0
    ok, _ = gate(jobs=args.jobs, timeout=args.timeout)
    if not ok:
        return 1
    stats = coverage()
    if not args.no_docs:
        update_docs(stats, args.ledger_anchor, args.ledger_row)
    print()
    print('Clean C     %d / %d functions (%.4f%%), %d / %d bytes (%.4f%%)' % (
        stats['clean_count'], stats['total_count'], stats['clean_count_pct'],
        stats['clean_bytes'], stats['total_bytes'], stats['clean_bytes_pct']))
    print('C+asm       %d functions / %d bytes (inline asm outside vu0.h)' % (
        stats['asmc_count'], stats['asmc_bytes']))
    print('C-only      %d / %d functions (%.4f%%), %d / %d bytes (%.4f%%)' % (
        stats['c_count'], stats['total_count'], stats['c_count_pct'],
        stats['c_bytes'], stats['total_bytes'], stats['c_bytes_pct']))
    print('Combined    %d / %d functions (%.4f%%), %d / %d bytes (%.4f%%)' % (
        stats['combined_count'], stats['total_count'],
        stats['combined_count_pct'], stats['combined_bytes'],
        stats['total_bytes'], stats['combined_bytes_pct']))
    print('Remaining   %d functions / %d bytes' % (
        stats['remaining_count'], stats['remaining_bytes']))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
