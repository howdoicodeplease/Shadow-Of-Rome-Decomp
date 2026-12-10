"""Auto-drafter: a compilable first draft for every unmatched function.

Every other tool (blame, shuffle, helper_scan, regalloc, flywheel) needs a
draft that builds. Most unmatched functions have none. This tool makes one
from Ghidra's decompiler output, with the same translation call_draft.py uses
(DWARF signature, extern declarations with retail addresses for every call),
then builds it with the project's pinned compiler and repairs the common
compile errors automatically.

Stages (each one is resumable; state in build/autodraft/state.json):

    python -B tools/autodraft.py status
    python -B tools/autodraft.py decompile [--chunk 80] [--limit N]
        run Ghidra headless (BatchDecompile.java) on unmatched functions that
        no dump covers yet -> build/autodraft/ghidra/chunk-NNN/decompiled.txt
    python -B tools/autodraft.py draft [--jobs 8] [--limit N] [--redo]
        translate every dumped unmatched function, write
        build/autodraft/<addr>/<name>.cpp + build.py (scaffold-style CONFIG:
        3.0b38, -O3 -opt full, defsyms, gp), build, repair, record the result
    python -B tools/autodraft.py report         -> build/autodraft/REPORT.md
    python -B tools/autodraft.py polish [--max-aligned 20] [--minutes 2]
        shuffle (every rewrite, plus helper_scan's helper / copy_swap) the
        closest drafts -> build/autodraft/polish/<addr>/

Dumps are reused from build/draft-all/**/decompiled.txt (an earlier bulk
run) and build/call-pipeline/drafts.txt, so Ghidra only runs on the rest.

Repairs (applied in rounds until the draft builds or nothing changes):
  * runtime helpers (fptodp, dpadd, ...) get their retail address, not 0
  * `undefined identifier 'X'`: DAT_/PTR_/s_ globals become `extern int X;`
    with a defsym from the name's address; other names `extern int X;`
  * C++ conversion errors on `void*`: the draft is retried as C (`-lang c`)
    the way call_draft's fallback does
A draft that still fails keeps its last error in its README so a person (or
a later repair rule) can finish it.

The drafts are a starting point, not a match: run `blame.py DIR` to see the
wrong lines, `helper_scan.py try DIR`, `shuffle.py run DIR`. The flywheel's
draft sweep picks build/autodraft/*/build.py up automatically. Nothing here
writes to src/ or config/.
"""

from __future__ import annotations

import argparse
import glob
import json
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'autodraft'
STATE = OUT / 'state.json'
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

import workbench as wb  # noqa: E402

DUMP_GLOBS = ['build/draft-all/*/*/decompiled.txt', 'build/draft-all/*/decompiled.txt',
              'build/call-pipeline/drafts.txt', 'build/autodraft/ghidra/*/decompiled.txt']

BUILD_PY = '''#!/usr/bin/env python3
"""Auto-drafted from Ghidra by tools/autodraft.py: {name} at {address}."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "tools"))
import workbench as wb

SOURCE = HERE / {source!r}
CONFIG = {{
    "compiler": str(DECOMP / 'build/toolchains/3.0b38-030307/mwccps2.exe'),
    "opt": '-O3',
    "flags": {flags!r},
    "defsyms": {defsyms!r},
    "gp": '0x4b8a70',
    "rodata": None,
    "sdata": None,
    "data": None,
}}

function = wb.resolve({address!r})
result = wb.build_score(SOURCE, function, CONFIG, work=HERE / "build")
print(wb.score_text(result))
if result.get("error"):
    raise SystemExit(2)
for row in result["mismatches"][:40]:
    print("  %08x retail %08x build %08x" % (row["address"], row["expected"], row["actual"]))
'''

CPP_FLAGS = ['-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full']


def load_state():
    try:
        return json.loads(STATE.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        return {'functions': {}}


def save_state(state):
    OUT.mkdir(parents=True, exist_ok=True)
    tmp = STATE.with_suffix('.tmp')
    tmp.write_text(json.dumps(state, indent=1) + '\n', encoding='utf-8')
    tmp.replace(STATE)


def unmatched():
    import siblings
    _, targets = siblings.functions()
    return targets


def dump_records():
    import ghidra_pipeline as g
    records = {}
    for pattern in DUMP_GLOBS:
        for path in sorted(glob.glob(str(DECOMP / pattern))):
            for address, record in g.parse_drafts(Path(path)).items():
                if record.get('c'):
                    records[int(address, 16)] = record
    return records


# ---------------------------------------------------------------------------
# decompile


def cmd_decompile(args):
    import draft_all
    targets = unmatched()
    have = dump_records()
    todo = sorted((t for a, t in targets.items() if a not in have and t['size'] >= args.min_size),
                  key=lambda t: t['size'])
    if args.limit:
        todo = todo[:args.limit]
    print('%d unmatched functions, %d already dumped, %d to decompile' % (
        len(targets), len(set(targets) & set(have)), len(todo)))
    existing = sorted((OUT / 'ghidra').glob('chunk-*'))
    number = len(existing)
    for start in range(0, len(todo), args.chunk):
        rows = [{'address': '0x%x' % t['address']} for t in todo[start:start + args.chunk]]
        number += 1
        folder = OUT / 'ghidra' / ('chunk-%03d' % number)
        folder.mkdir(parents=True, exist_ok=True)
        dump, seconds = draft_all.decompile(folder, rows, args.timeout)
        count = len(re.findall(r'^@@ADDR', dump.read_text(encoding='utf-8', errors='replace'),
                               re.M)) if dump else 0
        print('chunk %03d: %d/%d decompiled in %.0f s' % (number, count, len(rows), seconds),
              flush=True)


# ---------------------------------------------------------------------------
# draft + repair


class Translator:
    def __init__(self):
        import call_draft as cd
        import ghidra_pipeline as g
        import match_lab as lab
        self.cd = cd
        # The leaf pipeline refused anything Ghidra writes with its own
        # pseudo-ops or a switch. Those compile once the macros below are
        # defined (GHIDRA_MACROS), so only keep refusing what cannot.
        g.HARD_MARKERS = ('__int128',)
        self.reference, self.functions, _ = g.load_tables()
        elf = lab.Elf(str(g.ELF_PATH))
        self.data = elf.section_data(elf.sections[elf.names.index('.debug')])
        self.symbols = cd.load_symbols()

    def translate(self, address, record):
        entry = self.functions.get(address)
        if entry is None:
            return None, 'not-in-dwarf'
        # Ghidra names the function itself FUN_<addr> when it has no DWARF
        # signature; call_draft would then rewrite its own header as a call.
        own = 'FUN_%08x' % address
        placeholder = 'autodraft_%x' % address
        record = dict(record)
        record['c'] = [line.replace(own, placeholder).replace(own.upper(), placeholder)
                       for line in record.get('c', [])]
        try:
            translated, reason = self.cd.translate(record, entry, self.data, self.functions,
                                                   self.symbols)
        except Exception as exc:  # noqa: BLE001
            return None, 'exception: %s' % str(exc)[:100]
        if translated:
            translated['source'] = ghidra_types(translated['source'])
        if translated and placeholder in translated['source']:
            # a plain C-linkage name: build_score finds it by address
            translated['source'] = re.sub(
                r'^(?!extern)([^\n;]*\b%s\s*\()' % placeholder, r'extern "C" \1',
                translated['source'], count=1, flags=re.M)
        return translated, reason


GHIDRA_TYPES = [
    ('sbyte', 'signed char'), ('byte', 'unsigned char'), ('ushort', 'unsigned short'),
    ('uint', 'unsigned int'), ('ulong', 'unsigned long'), ('longlong', 'long long'),
    ('ulonglong', 'unsigned long long'), ('undefined', 'unsigned char'),
    ('undefined1', 'unsigned char'), ('undefined2', 'unsigned short'),
    ('undefined4', 'unsigned int'), ('undefined8', 'unsigned long long'),
    ('uchar', 'unsigned char'),
]


GHIDRA_MACROS = [
    ('CONCAT44', '#define CONCAT44(a, b) (((unsigned long long)(unsigned int)(a) << 32) | '
                 '(unsigned int)(b))'),
    ('CONCAT22', '#define CONCAT22(a, b) ((int)(((unsigned int)(unsigned short)(a) << 16) | '
                 '(unsigned short)(b)))'),
    ('CONCAT11', '#define CONCAT11(a, b) ((short)(((unsigned int)(unsigned char)(a) << 8) | '
                 '(unsigned char)(b)))'),
    ('ZEXT48', '#define ZEXT48(x) ((unsigned long long)(unsigned int)(x))'),
    ('ZEXT24', '#define ZEXT24(x) ((unsigned int)(unsigned short)(x))'),
    ('ZEXT14', '#define ZEXT14(x) ((unsigned int)(unsigned char)(x))'),
    ('SEXT48', '#define SEXT48(x) ((long long)(int)(x))'),
    ('SEXT24', '#define SEXT24(x) ((int)(short)(x))'),
    ('SEXT14', '#define SEXT14(x) ((int)(signed char)(x))'),
    ('SEXT12', '#define SEXT12(x) ((short)(signed char)(x))'),
    ('SUB84', '#define SUB84(x, n) ((unsigned int)((unsigned long long)(x) >> ((n) * 8)))'),
    ('SUB42', '#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))'),
    ('SUB41', '#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))'),
    ('SYNC(', '#define SYNC(x) asm volatile("sync")'),
    ('EI()', '#define EI() asm volatile("ei")'),
    ('DI()', '#define DI() asm volatile("di")'),
]


def ghidra_types(source):
    """typedefs and macros for the Ghidra names the draft uses and does not define."""
    needed = [macro for marker, macro in GHIDRA_MACROS
              if marker in source and macro.split('(')[0] not in source]
    for name, spelling in GHIDRA_TYPES:
        if re.search(r'\b%s\b' % name, source) and \
                not re.search(r'typedef[^;]*\b%s\s*;' % name, source):
            needed.append('typedef %s %s;' % (spelling, name))
    if not needed:
        return source
    lines = source.split('\n')
    index = 0
    while index < len(lines) and lines[index].startswith('#'):
        index += 1
    return '\n'.join(lines[:index] + needed + lines[index:])


def runtime_defsyms():
    import call_draft as cd
    result = []
    for name in tuple(cd.RUNTIME_HELPERS) + ('_d_utod', '_d_dtou', '_dpfne', '_dpfeq', '_dpflt',
                                              '_dpfle', '_dpfgt', '_dpfge', '_f_ftoul'):
        try:
            item = wb.resolve(name, quiet=True)
            result.append('%s=0x%x' % (name, int(item['address'])))
        except BaseException:  # noqa: BLE001
            result.append('%s=0x0' % name)
    return list(dict.fromkeys(result))


UNDEFINED = re.compile(r"undefined identifier '([A-Za-z_]\w*)'")
HEX_NAME = re.compile(r'^(?:DAT|PTR|s|u|f|d|PTR_DAT|UNK|LAB)_([0-9a-fA-F]{6,8})\b')


def repair(text, defsyms, error):
    """Return (text, defsyms, label) after one repair for `error`, or None."""
    names = list(dict.fromkeys(UNDEFINED.findall(error)))
    if names:
        decls = []
        for name in names:
            if re.search(r'^extern[^\n]*\b%s\b' % re.escape(name), text, re.M):
                continue
            decls.append('extern int %s;' % name)
            match = HEX_NAME.match(name)
            if match:
                defsyms = defsyms + ['%s=0x%x' % (name, int(match.group(1), 16))]
        if decls:
            lines = text.split('\n')
            index = 0
            while index < len(lines) and lines[index].startswith('#'):
                index += 1
            text = '\n'.join(lines[:index] + decls + lines[index:])
            return text, defsyms, 'declare %s' % ', '.join(names[:4])
    return None


def diagnose(source, flags):
    """The compiler's full diagnostics for a failing draft (build_score keeps
    only the last lines, which are usually 'Errors caused tool to abort.')."""
    import subprocess
    import tempfile
    compiler = BUILD / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe'
    with tempfile.TemporaryDirectory(prefix='autodraft-') as folder:
        command = [str(compiler), '-c', '-O3', '-cwd', 'include',
                   '-I%s' % source.parent, '-I%s' % source.parent.parent,
                   '-I%s' % (DECOMP / 'src'), *flags, '-o', str(Path(folder) / 'x.o'),
                   str(source)]
        try:
            done = subprocess.run(command, capture_output=True, text=True, timeout=120)
        except Exception as exc:  # noqa: BLE001
            return str(exc)
    text = (done.stdout or '') + (done.stderr or '')
    lines = [line for line in text.splitlines()
             if 'MWCIncludes' not in line and 'Usage Warning' not in line]
    return '\n'.join(lines)


ERROR_AT = re.compile(r'#\s+(\d+):\s?(.*)\n#\s+Error:\s*(\s*)\^\s*\n((?:#\s{3}.*\n?)+)')
VOID_CONV = re.compile(r"illegal implicit conversion from\s+'[^']+'\s+to\s+'([^']+)'")


def repair_casts(text, defsyms, error):
    """`return EXPR;` / `x = EXPR;` with a void* -> T* error: add the cast."""
    lines = text.split('\n')
    changed = []
    for match in ERROR_AT.finditer(error + '\n'):
        number = int(match.group(1))
        message = ' '.join(part.lstrip('#').strip() for part in match.group(4).splitlines())
        conv = VOID_CONV.search(message)
        if not conv or not 0 < number <= len(lines):
            continue
        target_type = conv.group(1)
        line = lines[number - 1]
        new = re.sub(r'^(\s*return\s+)(.+?);(\s*)$', r'\1(%s)(\2);\3' % target_type.replace('\\', ''),
                     line)
        if new == line:
            new = re.sub(r'^(\s*[^=;]+?[^=!<>+\-*/|&^%]=)(?!=)\s*(.+?);(\s*)$',
                         lambda m: '%s (%s)(%s);%s' % (m.group(1), target_type, m.group(2),
                                                        m.group(3)), line)
        if new != line:
            lines[number - 1] = new
            changed.append(number)
    if changed:
        return '\n'.join(lines), defsyms, 'cast void* on line %s' % ', '.join(map(str, changed[:5]))
    return None


INDIRECT = re.compile(r'\((\*+)\(void (\*+)\)')


def repair_indirect(text, defsyms, error):
    """Ghidra's indirect calls `(*(void *)E)(args)` / `(**(void **)p)(args)`:
    cast to a function pointer instead of void* on the reported lines."""
    lines = text.split('\n')
    changed = []
    for match in ERROR_AT.finditer(error + '\n'):
        message = ' '.join(part.lstrip('#').strip() for part in match.group(4).splitlines())
        number = int(match.group(1))
        if 'call of non-function' not in message or not 0 < number <= len(lines):
            continue
        line = lines[number - 1]
        new = INDIRECT.sub(lambda m: '(%s(int (%s)(...))' % (m.group(1), m.group(2)), line)
        if new != line:
            lines[number - 1] = new
            changed.append(number)
    if changed:
        return '\n'.join(lines), defsyms, 'function-pointer cast on line %s' % ', '.join(
            map(str, changed[:5]))
    return None


def name_of(entry_name):
    base = entry_name.split('::')[-1]
    return re.sub(r'[^A-Za-z0-9_]', '_', base)[:60] or 'func'


def write_draft(folder, name, address, text, defsyms, flags):
    folder.mkdir(parents=True, exist_ok=True)
    source = folder / ('%s.cpp' % name)
    source.write_text(text, encoding='utf-8')
    (folder / 'build.py').write_text(BUILD_PY.format(
        name=name, address=hex(address), source=source.name, flags=flags,
        defsyms=sorted(set(defsyms))), encoding='utf-8')
    return source


def config_for(flags, defsyms):
    return {'compiler': str(BUILD / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe'),
            'opt': '-O3', 'flags': flags, 'defsyms': sorted(set(defsyms)), 'gp': '0x4b8a70',
            'rodata': None, 'sdata': None, 'data': None}


def build_one(translator, runtime, address, record, target, rounds=6):
    translated, reason = translator.translate(address, record)
    if translated is None:
        return {'status': 'skipped', 'reason': reason}
    function = wb.resolve(hex(address), quiet=True)
    name = name_of(target['name'])
    folder = OUT / ('%x' % address)
    text = translated['source']
    defsyms = list(translated['defsyms']) + runtime
    flags = list(CPP_FLAGS)
    history = []
    result = None
    for attempt in range(rounds):
        source = write_draft(folder, name, address, text, defsyms, flags)
        result = wb.build_score(source, function, config_for(flags, defsyms),
                                work=folder / 'build')
        if not result.get('error'):
            break
        error = diagnose(source, flags) or result['error']
        result['error'] = error
        fixed = (repair(text, defsyms, error) or repair_casts(text, defsyms, error) or
                 repair_indirect(text, defsyms, error))
        if fixed:
            text, defsyms, label = fixed
            history.append(label)
            continue
        if '-lang' not in flags and re.search(r'illegal implicit conversion|cannot convert|'
                                              r'illegal conversion', error):
            fallback = translator.cd.c_fallback_source(source, folder / 'build')
            if fallback is not None:
                _, path = fallback
                text = Path(path).read_text(encoding='utf-8')
                flags = flags + ['-lang', 'c']
                history.append('retry as C')
                continue
        break
    state = {'name': target['name'], 'size': target['size'], 'dir': str(folder.relative_to(DECOMP)),
             'repairs': history}
    if result is None or result.get('error'):
        state.update({'status': 'build_error',
                      'error': (result or {}).get('error', '')[-300:]})
        (folder / 'README.md').write_text(
            '# %s %s (auto-draft, does not build yet)\n\nLast error:\n\n```\n%s\n```\n\n'
            'Repairs applied: %s\n' % (hex(address), target['name'], state['error'],
                                        ', '.join(history) or 'none'), encoding='utf-8')
    else:
        aligned = result['diff']
        try:
            import shuffle
            aligned = shuffle.aligned_score(result, function)
        except Exception:  # noqa: BLE001
            pass
        import asm_check
        has_asm = asm_check.scan_text(text)[0] > 0
        state.update({'status': ('exact-asm' if has_asm else 'exact') if result['ok'] else 'builds', 'diff': result['diff'],
                      'aligned': aligned, 'candidate_size': result['candidate_size'],
                      'expected_size': result['expected_size']})
        (folder / 'README.md').write_text(
            '# %s %s (auto-draft)\n\nBuilds: %d bytes (retail %d), %d words positional, '
            '%d aligned. Repairs: %s.\n\nNext: `python -B tools/blame.py %s`, '
            '`python -B tools/helper_scan.py try %s`, `python -B tools/shuffle.py run %s`.\n' % (
                hex(address), target['name'], result['candidate_size'], result['expected_size'],
                result['diff'], aligned, ', '.join(history) or 'none',
                state['dir'], state['dir'], state['dir']), encoding='utf-8')
    return state


def has_real_draft(address):
    """A group/sibling draft already exists for this address (not ours)."""
    name = '%x' % address
    for path in glob.glob(str(BUILD / '*' / (name + '*') / 'build.py')):
        parts = Path(path).parts
        if parts[-3] not in ('autodraft', 'shuffle', 'helper_scan', 'blame', 'flywheel',
                             'asm_probe', 'regalloc', 'flag_sweep', 'unregistered', 'scaffold'):
            return True
    return False


def cmd_draft(args):
    state = load_state()
    targets = unmatched()
    records = dump_records()
    todo = []
    for address, target in sorted(targets.items(), key=lambda kv: kv[1]['size']):
        if address not in records:
            continue
        key = hex(address)
        previous = state['functions'].get(key)
        if previous and not args.redo and not (
                args.retry_failed and previous.get('status') not in ('builds', 'exact')):
            continue
        if not args.all and has_real_draft(address):
            continue
        todo.append((address, target))
    if args.limit:
        todo = todo[:args.limit]
    print('%d unmatched, %d with a Ghidra dump, %d to draft' % (
        len(targets), len(set(targets) & set(records)), len(todo)), flush=True)
    translator = Translator()
    runtime = runtime_defsyms()
    done = 0
    started = time.time()

    def task(item):
        address, target = item
        try:
            return address, build_one(translator, runtime, address, records[address], target)
        except Exception as exc:  # noqa: BLE001
            return address, {'status': 'crash', 'reason': str(exc)[:200]}

    with ThreadPoolExecutor(args.jobs) as pool:
        for address, row in pool.map(task, todo):
            state['functions'][hex(address)] = row
            done += 1
            if row.get('status') in ('builds', 'exact'):
                print('  %s %-36s %5d B  %s %s words (aligned %s)' % (
                    hex(address), row['name'][:36], row['size'], row['status'], row['diff'],
                    row['aligned']), flush=True)
            if done % 20 == 0:
                save_state(state)
                print('[%d/%d, %.0f s]' % (done, len(todo), time.time() - started), flush=True)
    save_state(state)
    cmd_report(args)


def cmd_report(args):
    state = load_state()
    rows = state['functions']
    from collections import Counter
    counts = Counter(row.get('status') for row in rows.values())
    built = sorted(((row.get('aligned', 1e9), key, row) for key, row in rows.items()
                    if row.get('status') in ('builds', 'exact')), key=lambda item: item[0])
    errors = Counter(re.sub(r"'[^']*'", "'X'", (row.get('error') or '').split('|')[-1].strip())[:90]
                     for row in rows.values() if row.get('status') == 'build_error')
    reasons = Counter(row.get('reason', '')[:60] for row in rows.values()
                      if row.get('status') in ('skipped', 'crash'))
    lines = ['# Auto-drafts', '', 'Status: %s' % dict(counts), '',
             'Bytes in drafts that build: %d' % sum(row['size'] for _, _, row in built), '',
             '## Drafts that build (closest first)', '',
             '| address | name | size | aligned | positional | dir |',
             '|---|---|---:|---:|---:|---|']
    for aligned, key, row in built:
        lines.append('| %s | %s | %d | %s | %s | %s |' % (
            key, row['name'][:40], row['size'], aligned, row.get('diff'), row['dir']))
    lines += ['', '## Most common build errors', '']
    lines += ['- %d x `%s`' % (n, e) for e, n in errors.most_common(20)]
    lines += ['', '## Skipped (translation refused)', '']
    lines += ['- %d x %s' % (n, r) for r, n in reasons.most_common(15)]
    (OUT / 'REPORT.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('status: %s' % dict(counts))
    print('report: %s' % (OUT / 'REPORT.md'))


def cmd_polish(args):
    """Shuffle (all rewrites + helpers + copy swaps) the closest drafts."""
    import argparse as ap
    import helper_scan  # registers the helper / copy_swap rewrites
    import shuffle
    state = load_state()
    rows = sorted(((row.get('aligned', 1e9), key, row) for key, row in state['functions'].items()
                   if row.get('status') in ('builds', 'exact')), key=lambda item: item[0])
    rows = [item for item in rows if item[0] <= args.max_aligned]
    print('%d drafts at <= %d aligned words' % (len(rows), args.max_aligned), flush=True)
    summary = []
    for aligned, key, row in rows:
        build_py = DECOMP / row['dir'] / 'build.py'
        try:
            source, config, address = shuffle.load_build_py(build_py)
            target = shuffle.Target(source, config, address)
            ns = ap.Namespace(jobs=args.jobs, minutes=args.minutes, max_builds=0, seed=None,
                              neighbourhood=600, perm_limit=5040, skip=None, only=None,
                              no_inlines=False, aligned='auto')
            result = shuffle.run_target(target, ns, out=OUT / 'polish' / key[2:])
        except BaseException as exc:  # noqa: BLE001
            result = {'address': key, 'error': str(exc)[:200]}
        summary.append(result)
        if result.get('best_words') is not None:
            row['polished'] = result['best_words']
            if result.get('matched'):
                import asm_check
                text = Path(result['best']).read_text(encoding='utf-8', errors='replace')
                # inline asm outside vu0.h is refused at registration
                row['status'] = 'exact' if asm_check.scan_text(text)[0] == 0 else 'exact-asm'
                row['polished_source'] = result['best']
        (OUT / 'polish.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
        save_state(state)
    for item in summary:
        print('%s %s -> %s %s' % (item.get('address'), item.get('base_words'),
                                  item.get('best_words'), 'MATCH' if item.get('matched') else ''))


def cmd_status(args):
    targets = unmatched()
    records = dump_records()
    state = load_state()
    covered = set(targets) & set(records)
    print('unmatched %d (%d bytes); Ghidra dumps cover %d (%d bytes); drafted %d' % (
        len(targets), sum(t['size'] for t in targets.values()), len(covered),
        sum(targets[a]['size'] for a in covered), len(state['functions'])))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    sub.add_parser('status')
    p = sub.add_parser('decompile')
    p.add_argument('--chunk', type=int, default=80)
    p.add_argument('--limit', type=int, default=0)
    p.add_argument('--min-size', type=int, default=16)
    p.add_argument('--timeout', type=int, default=1800)
    p = sub.add_parser('draft')
    p.add_argument('--jobs', type=int, default=8)
    p.add_argument('--limit', type=int, default=0)
    p.add_argument('--redo', action='store_true')
    p.add_argument('--retry-failed', action='store_true',
                   help='draft again the ones that were skipped or did not build')
    p.add_argument('--all', action='store_true',
                   help='also draft functions that already have a group/sibling draft')
    sub.add_parser('report')
    p = sub.add_parser('polish')
    p.add_argument('--max-aligned', type=int, default=20)
    p.add_argument('--minutes', type=float, default=2.0)
    p.add_argument('--jobs', type=int, default=8)
    args = parser.parse_args(argv)
    {'status': cmd_status, 'decompile': cmd_decompile, 'draft': cmd_draft,
     'report': cmd_report, 'polish': cmd_polish}[args.command](args)


if __name__ == '__main__':
    main()
