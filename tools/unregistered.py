"""Find finished matches that never got registered.

Two kinds of evidence:

  ledger   a line in any build/group*/ text ledger (`*.txt`, `*.md`) that
           starts with (or names first) an address and says MATCHED / matched /
           exact / 0 words, for an address the manifest does not have
  draft    with --build: an unregistered draft dir (`build/*/*/build.py`)
           whose build is exact right now (size and every word)

    python -B tools/unregistered.py                 # ledgers only (seconds)
    python -B tools/unregistered.py --build         # also build every draft (minutes)

Each hit gets a `finalize.py --dry-run` check when it has a build.py, and the
command to register it; the report is build/unregistered/report.md. The tool
never registers anything: hand the list to whoever runs the gate (group1),
or register with the printed command plus `--no-gate --no-docs`.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'unregistered'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402
import helper_scan  # noqa: E402

ADDRESS = re.compile(r'^\W*(?:0x)?([0-9a-fA-F]{6})(?![0-9a-fA-F])')
DONE = re.compile(r'\bMATCHED\b|\bmatched\b|\bexact match\b|\bEXACT\b|(?<![\d/])\b0 words?\b|'
                  r'\bdiff 0\b')
NOT_DONE = re.compile(r'\bnot matched\b|\bunmatched\b|\bnear[- ]miss\b|\bnot exact\b|'
                      r'\bnot drafted\b', re.I)
SOURCE = re.compile(r'([\w./\\-]+\.(?:cpp|c))\b')


def ledger_hits(registered):
    hits = {}
    for path in sorted(BUILD.glob('group*/*.txt')) + sorted(BUILD.glob('group*/*.md')):
        try:
            lines = path.read_text(encoding='utf-8', errors='replace').splitlines()
        except OSError:
            continue
        for number, line in enumerate(lines, 1):
            match = ADDRESS.match(line)
            if not match or not DONE.search(line) or NOT_DONE.search(line):
                continue
            value = int(match.group(1), 16)
            if value in registered or not 0x100000 <= value < 0x500000:
                continue
            source = SOURCE.search(line)
            hits.setdefault(value, []).append({
                'ledger': str(path.relative_to(DECOMP)), 'line': number,
                'text': line.strip()[:160],
                'source': source.group(1) if source else None,
            })
    return hits


def named_sources(ledger_rows):
    found = []
    for row in ledger_rows:
        if not row['source']:
            continue
        name = row['source'].replace(chr(92), '/')
        if name.startswith('decomp/'):
            name = name[len('decomp/'):]
        for base in (DECOMP / row['ledger']).parent, DECOMP, BUILD:
            candidate = (base / name).resolve()
            if candidate.exists() and candidate not in found:
                found.append(candidate)
    return found


def command_for(address, source, config):
    import flywheel
    symbol = (wb.signature(address) or {}).get('linkage_name') or         wb.resolve(hex(address), quiet=True)['symbol']
    args = ['--address', hex(address), '--source', str(source), '--symbol', symbol]
    args += ['--flag=%s' % flag for flag in config.get('flags') or []
             if not flag.startswith('-I')]
    args += ['--defsym=%s' % item for item in config.get('defsyms') or []]
    for key in ('gp', 'data', 'rodata', 'sdata'):
        if config.get(key):
            args += ['--%s' % key, str(config[key])]
    command = [sys.executable, '-B', str(TOOLS / 'finalize.py')] + args + ['--dry-run']
    result = flywheel.subprocess.run(command, capture_output=True, text=True,
                                     cwd=str(DECOMP.parent))
    ok = 'byte-identical' in (result.stdout + result.stderr)
    text = 'python -B tools/finalize.py ' + ' '.join(
        '"%s"' % item if ' ' in item else item for item in args)
    return ok, text


def candidates(value, ledger_rows, drafts):
    """[(label, source, config)] to try: the draft's build.py, then each source
    the ledger names, with the default flags (with and without gp)."""
    found = []
    if value in drafts:
        try:
            source, config, _ = shuffle.load_build_py(drafts[value])
            found.append(('draft %s' % drafts[value].parent.relative_to(DECOMP), source, config))
        except BaseException:  # noqa: BLE001
            pass
    for source in named_sources(ledger_rows):
        build_py = source.parent / 'build.py'
        if build_py.exists():
            try:
                src, config, _ = shuffle.load_build_py(build_py)
                found.append(('draft %s' % source.parent.relative_to(DECOMP), source, config))
            except BaseException:  # noqa: BLE001
                pass
        for gp in (None, '0x4b8a70'):
            config = shuffle.config_from_defs(hex(value), None, gp)
            found.append(('%s (default flags%s)' % (source.relative_to(DECOMP),
                                                    ', gp' if gp else ''), source, config))
    return found


def check(value, ledger_rows, drafts):
    """Best (diff, label, dry-run ok, command) over the candidate builds."""
    best = (None, None, False, None)
    for label, source, config in candidates(value, ledger_rows, drafts):
        try:
            target = shuffle.Target(source, config, hex(value))
            work = OUT / 'work' / ('%x' % value)
            result = wb.build_score(target.source, target.function, target.config, work=work)
        except BaseException:  # noqa: BLE001
            continue
        if result.get('error'):
            continue
        diff = result['diff']
        if best[0] is None or diff < best[0]:
            best = (diff, label, False, None)
        if diff == 0:
            ok, command = command_for(value, source, target.config)
            return diff, label, ok, command
    return best


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--build', action='store_true',
                        help='also build every unregistered draft and report exact ones')
    args = parser.parse_args(argv)
    registered = wb.manifest_by_address()
    drafts = helper_scan.draft_dirs()
    hits = ledger_hits(registered)
    rows = []
    for value, ledger_rows in sorted(hits.items()):
        diff, label, ok, command = check(value, ledger_rows, drafts)
        rows.append({'address': hex(value), 'why': 'ledger', 'evidence': ledger_rows,
                     'build': label, 'diff': diff, 'dry_run_ok': ok, 'command': command})
    if args.build:
        for value in sorted(drafts):
            if value in hits:
                continue
            diff, label, ok, command = check(value, [], drafts)
            if diff == 0:
                rows.append({'address': hex(value), 'why': 'exact draft', 'evidence': [],
                             'build': label, 'diff': 0, 'dry_run_ok': ok,
                             'command': command})
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'report.json').write_text(json.dumps(rows, indent=1, default=str) + '\n',
                                     encoding='utf-8')
    lines = ['# Finished but not registered', '',
             '%d addresses. "diff" is the draft built now (None: no build.py found or it '
             'does not build).' % len(rows), '']
    for row in rows:
        lines.append('## %s (%s) diff %s%s' % (row['address'], row['why'], row['diff'],
                                               ', dry-run OK' if row['dry_run_ok'] else ''))
        for item in row['evidence'][:3]:
            lines.append('- %s:%d `%s`' % (item['ledger'], item['line'], item['text']))
        if row['build']:
            lines.append('- built from: `%s`' % row['build'])
        if row['command'] and row['dry_run_ok']:
            lines += ['', '```', row['command'], '```']
        lines.append('')
    (OUT / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    for row in rows:
        print('%s %-12s diff %-5s %s %s' % (row['address'], row['why'], row['diff'],
                                           'dry-run OK' if row['dry_run_ok'] else '',
                                           (row['evidence'][0]['text'][:70]
                                            if row['evidence'] else row['build'])))
    print('%d unregistered; report: %s' % (len(rows), OUT / 'report.md'))


if __name__ == '__main__':
    main()
