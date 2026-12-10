"""Generate ui/mock.json from the live build data for browser preview."""

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DECOMP = ROOT / 'decomp'
BUILD = DECOMP / 'build'
OUT = Path(__file__).resolve().parent / 'mock.json'


def read(path):
    return json.loads(path.read_text(encoding='utf-8'))


def addr(value):
    if isinstance(value, str):
        return int(value, 16)
    return int(value)


def normalize(raw):
    if not raw:
        return ''
    path = Path(raw)
    if path.is_absolute() and path.exists():
        return str(path)
    text = raw.replace('\\', '/')
    if '/decomp/' in text:
        return str(ROOT / 'decomp' / text.split('/decomp/', 1)[1])
    if 'decomp/' in text:
        return str(ROOT / text[text.index('decomp/'):])
    return str(DECOMP / 'config' / raw)


ranges = {}
for row in read(BUILD / 'retail-functions.json')['functions']:
    unit = (row.get('compilation_units') or [{}])[0].get('source') or '(unknown)'
    ranges[addr(row['address'])] = dict(
        size=row['size'], name=row['names'][0], unit=unit)

verified = {}
for row in read(DECOMP / 'config' / 'retail-functions.json')['functions']:
    variants = row.get('variants') or [{}]
    verified[addr(row['address'])] = dict(source=normalize(variants[0].get('source', '')))

asm = {}
for row in read(DECOMP / 'config' / 'asm-functions.json')['functions']:
    asm[addr(row['address'])] = row['size']

covered = {}
for key, value in read(BUILD / 'build-coverage.json')['functions'].items():
    if value.get('kind') == 'missing':
        continue
    covered[addr(key)] = dict(kind=value['kind'], words=value.get('words'),
                              source=normalize(value.get('source') or ''))

units = {}
for address, info in ranges.items():
    unit = units.setdefault(info['unit'], dict(
        name=info['unit'], total=0, exact=0, build=0, asm=0, missing=0,
        bytes=0, exactBytes=0, functions=[]))
    unit['total'] += 1
    unit['bytes'] += info['size']
    row = dict(address=address, size=info['size'], name=info['name'],
               kind='missing', words=None, source='')
    if address in verified:
        row['kind'] = 'exact'
        row['source'] = verified[address]['source']
        unit['exact'] += 1
        unit['exactBytes'] += info['size']
    elif address in covered:
        row['kind'] = 'build'
        row['words'] = covered[address]['words']
        row['source'] = covered[address]['source']
        unit['build'] += 1
    elif address in asm:
        row['kind'] = 'asm'
        unit['asm'] += 1
    else:
        unit['missing'] += 1
    unit['functions'].append(row)

unit_rows = [units[key] for key in sorted(units)]
for row in unit_rows:
    row['bytesLeft'] = row['bytes'] - row['exactBytes']
unit_rows = sorted(unit_rows, key=lambda u: u['name'])

union = set(verified) | set(asm)
combined_bytes = sum(ranges[a]['size'] if a in ranges else asm.get(a, 0) for a in union)

worker = dict(pid=None, state='idle', address=None, symbol=None, phase=None,
              pass_=None, attempt=None, queue=None, queueTotal=None,
              updated=None, log='', model='qwen3-coder:30b')
current = BUILD / 'local-decomp-sweep' / 'current.json'
if current.is_file():
    state = read(current)
    worker.update(state=state.get('phase') or 'idle',
                  address=addr(state['address']) if state.get('address') else None,
                  symbol=state.get('symbol'), phase=state.get('phase'),
                  **{'pass_': state.get('pass')}, attempt=state.get('attempt'),
                  updated=state.get('updated'))
    queue = state.get('queue') or {}
    worker['queue'] = queue.get('position') if isinstance(queue, dict) else queue
    worker['queueTotal'] = queue.get('total') if isinstance(queue, dict) else None
    if worker.get('pass') is None and isinstance(queue, dict):
        worker['pass'] = queue.get('pass_number')
log = BUILD / 'local-decomp-sweep' / 'worker.out.log'
if log.is_file():
    worker['log'] = log.read_text(encoding='utf-8', errors='replace')[-6000:]

snapshot = dict(
    stamp='mock',
    totals=dict(functions=len(ranges), bytes=sum(r['size'] for r in ranges.values()),
                verified=len([a for a in verified if a in ranges]),
                verifiedBytes=sum(ranges[a]['size'] for a in verified if a in ranges),
                builds=len([a for a in covered if a in ranges and a not in verified]),
                missing=len([a for a in ranges if a not in verified and a not in covered and a not in asm]),
                combined=len(union), combinedBytes=combined_bytes,
                units=len(unit_rows),
                unitsExact=len([u for u in unit_rows if u['exact'] == u['total']])),
    units=unit_rows,
    worker=worker,
    updated=0,
)
OUT.write_text(json.dumps(snapshot, separators=(',', ':')) + '\n', encoding='utf-8')
print('wrote', OUT, OUT.stat().st_size, 'bytes')
