"""Reconcile recovered_types.h method declarations with the recovered sources.

`decomp/src/**/*.cpp` is the ground truth for the member-function prototypes a
class must declare: each source defines exactly one `classX::name(args)` body
against the shared header. This tool scans those definitions, replaces any
stale or mismatched declaration in `decomp/config/recovered-methods.json` by
name, merges `hand-methods.json`, and regenerates the header with the same
`emit_types.py` command that `derive_stores.py` uses.

Run it after adding a hand source that defines a method the configured method
list does not yet declare:

    python decomp/tools/reconcile_methods.py
"""

import json
import re
import subprocess
import sys
from pathlib import Path

HEAD_RE = re.compile(
    r'^[ \t]*(?:extern\s+)?(?:inline\s+)?'
    r'(?P<ret>[A-Za-z_][\w:<>,\*&\s]*?)\s+'
    r'(?P<cls>class[A-Za-z_]\w*)::(?P<name>\w+)\s*\(',
    re.MULTILINE,
)


def balanced_args(text, open_index):
    depth = 0
    i = open_index
    while i < len(text):
        ch = text[i]
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0:
                return text[open_index + 1:i]
        i += 1
    return None


methods = json.loads(Path('decomp/config/recovered-methods.json').read_text(encoding='utf-8'))
hand = json.loads(Path('decomp/config/hand-methods.json').read_text(encoding='utf-8'))

seen = {}
for path in Path('decomp/src').rglob('*.cpp'):
    if 'include' in path.parts:
        continue
    text = path.read_text(encoding='utf-8', errors='replace')
    for match in HEAD_RE.finditer(text):
        args = balanced_args(text, match.end() - 1)
        if args is None:
            continue
        cls = match.group('cls')
        name = match.group('name')
        ret = ' '.join(match.group('ret').split())
        args = ' '.join(args.split())
        signature = f'{ret} {name}({args})'
        seen.setdefault(cls, {})[name] = signature

changed = []
for cls, entries in seen.items():
    bucket = methods.setdefault(cls, [])
    for name, signature in entries.items():
        before = list(bucket)
        bucket[:] = [item for item in bucket
                     if not re.match(rf'^[^(]*\b{re.escape(name)}\s*\(', item)]
        if signature not in bucket:
            bucket.append(signature)
        if bucket != before:
            changed.append((cls, name, signature))

for cls, signatures in hand.items():
    bucket = methods.setdefault(cls, [])
    for signature in signatures:
        if signature not in bucket:
            bucket.append(signature)

Path('decomp/config/recovered-methods.json').write_text(
    json.dumps(methods, indent=2, sort_keys=True) + '\n', encoding='utf-8')

print('updated declarations:', len(changed))
for item in changed:
    print(' ', item)

roots = json.loads(Path('decomp/config/recovered-roots.json').read_text(encoding='utf-8'))
command = [sys.executable, '-B', 'decomp/tools/emit_types.py', 'SLES_529.50']
for class_name in sorted(roots):
    command += ['--name', class_name]
command += [
    '--out', 'decomp/src/include/recovered_types.h',
    '--report', 'decomp/src/include/recovered_types.json',
    '--methods', 'decomp/config/recovered-methods.json',
]
completed = subprocess.run(command, capture_output=True, text=True, errors='replace')
print('emit_types returncode', completed.returncode)
if completed.returncode:
    print(completed.stdout[-3000:])
    print(completed.stderr[-3000:])
    raise SystemExit(completed.returncode)
