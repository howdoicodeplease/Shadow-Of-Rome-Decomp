"""Find and build C/C++ clones from verified, structurally similar functions.

    python decomp/tools/family_batch.py --limit 30 --jobs 8
    python decomp/tools/family_batch.py --copy-only --max-size 512

Candidates are ordered smallest first. The report is advisory and includes
only exact results that survive a second build and full byte comparison.
"""

import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from difflib import SequenceMatcher
import json
from pathlib import Path
import re
import struct

from family_clone import clone
import workbench as wb


def signature(symbol):
    """Read ordinary Metrowerks free/member names and their argument encodings."""
    name, marker, encoded = symbol.rpartition('__')
    if not marker or not re.fullmatch(r'[A-Za-z_]\w*', name):
        return None
    owner = ''
    length = re.match(r'\d+', encoded)
    if length:
        start = length.end()
        end = start + int(length[0])
        owner, encoded = encoded[start:end], encoded[end:]
        if not re.fullmatch(r'[A-Za-z_]\w*', owner):
            return None
    if not encoded.startswith('F'):
        return None
    return name, owner, encoded


def shape(code):
    """Ignore address and data constants, retaining registers and branch layout."""
    result = []
    for word, in struct.iter_unpack('<I', code):
        op = word >> 26
        if op in (2, 3):
            word &= 0xfc000000
        elif op in (*range(8, 16), 24, 25, *range(26, 28), *range(30, 64)):
            word &= 0xffff0000
        result.append(word)
    return tuple(result)


def branch_shape(code):
    """Compare opcode and branch layout while allowing different registers."""
    words = []
    for word, in struct.iter_unpack('<I', code):
        op = word >> 26
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            word &= 0xfc1fffff if op == 1 else 0xfc00ffff
        elif op in (0, 16, 17, 18, 28):
            word &= 0xfc00003f
        else:
            word &= 0xfc000000
        words.append(word)
    return tuple(words)


def strict_build(source, function, config, work, expected):
    result = wb.build_score(source, function, config, work=work)
    if result.get('error'):
        return {'error': result['error']}
    try:
        elf = wb.Elf(work / 'candidate.elf')
        address, size = elf.function(function['symbol'])
        if address != function['address']:
            return {'error': f'unexpected function address {address:#x}'}
        actual = elf.loaded_bytes(address, size)
    except (ValueError, OSError) as error:
        return {'error': str(error)}
    common = min(len(expected), len(actual))
    words = abs(len(expected) - len(actual)) // 4
    words += sum(expected[i:i + 4] != actual[i:i + 4] for i in range(0, common, 4))
    return {'words': words, 'actual_size': size, 'exact': actual == expected}


def dispatch_recipe(target, code, reference):
    """Recover a local three-quadword handler-table copy and dispatch."""
    name, owner, args = target['signature']
    if owner or args != 'FP13classEMNPC_EX' or len(code) != len(reference):
        return None
    words = struct.unpack('<20I', code)
    template = struct.unpack('<20I', reference)
    variable = {1, 3, 11}  # table address and selector displacement
    if any((x ^ y) & (0xffff0000 if i in variable else 0xffffffff)
           for i, (x, y) in enumerate(zip(words, template))):
        return None
    low = words[3] & 0xffff
    selector = words[11] & 0xffff
    if selector >= 0x8000:
        return None
    table = ((words[1] & 0xffff) << 16) + (low if low < 0x8000 else low - 0x10000)
    text = f'''class classEMNPC_EX;
typedef void (*Handler)(classEMNPC_EX*);

struct DispatchTable {{
    __int128 storage[3];
}};

extern "C" const DispatchTable retail_dispatch_table;

void {name}(classEMNPC_EX* enemy)
{{
    DispatchTable local = retail_dispatch_table;
    const unsigned int index = reinterpret_cast<unsigned char*>(enemy)[{selector}];
    reinterpret_cast<Handler*>(&local)[index](enemy);
}}
'''
    return text, [f'retail_dispatch_table={table:#x}']


def try_family(target, seeds, output, retail):
    address, size = target['address'], target['size']
    expected = retail.loaded_bytes(address, size)
    name, owner, _ = target['signature']
    attempts = []
    if target.get('recipe'):
        text, defsyms = target['recipe']
        work = output / hex(address) / 'dispatch-recipe'
        work.mkdir(parents=True, exist_ok=True)
        source = work / 'candidate.cpp'
        source.write_text(text, encoding='utf-8')
        config = wb.default_config()
        config['defsyms'] = defsyms
        result = strict_build(source, target, config, work / 'build', expected)
        result.update(recipe='three-quadword dispatch table', source=str(source), options=config)
        if result.get('exact'):
            result['verified'] = strict_build(source, target, config, work / 'verify',
                                              expected).get('exact', False)
        attempts.append(result)
        if result.get('verified'):
            return {'address': hex(address), 'size': size, 'symbol': target['symbol'],
                    'attempts': attempts, 'status': 'exact'}
    for seed in seeds:
        seed_name, seed_owner, _ = seed['signature']
        config = wb.default_config(seed['address'])
        variant = wb.entry_variant(seed['address'])
        path = (wb.BUILD / variant['source']).resolve()
        work = output / hex(address) / hex(seed['address'])
        work.mkdir(parents=True, exist_ok=True)
        rename = [(seed_name, name)]
        if seed_owner and seed_owner != owner:
            rename.append((seed_owner, owner))
        source = work / 'candidate.cpp'
        text, details = clone(seed, target, path.read_text(encoding='utf-8-sig'), config,
                              extra_replace=rename)
        source.write_text(text, encoding='utf-8')
        config['flags'] = [*config['flags'], f'-I{path.parent}']
        config['defsyms'] = details['defsyms']
        result = strict_build(source, target, config, work / 'build', expected)
        result.update(seed=hex(seed['address']), source=str(source),
                      changes=details['replacements'], options=config)
        if result.get('exact'):
            verified = strict_build(source, target, config, work / 'verify', expected)
            result['verified'] = verified.get('exact', False)
        attempts.append(result)
        if result.get('verified'):
            break
    return {'address': hex(address), 'size': size, 'symbol': target['symbol'],
            'attempts': attempts}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--limit', type=int, default=30, help='targets to build, 0 for all')
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--max-size', type=int, default=1024)
    parser.add_argument('--seeds', type=int, default=3, help='maximum seed builds per target')
    parser.add_argument('--max-shape-differences', type=int, default=8,
                        help='maximum opcode or branch-layout differences in a seed')
    parser.add_argument('--max-size-gap', type=int, default=32,
                        help='maximum byte-length difference between target and seed')
    parser.add_argument('--copy-only', action='store_true', help='require lq and sq')
    parser.add_argument('--output', type=Path, default=wb.BUILD / 'family-batch')
    args = parser.parse_args()
    if min(args.limit, args.max_shape_differences, args.max_size_gap) < 0 or min(
            args.jobs, args.max_size, args.seeds) < 1:
        parser.error('limit must be nonnegative and other bounds must be positive')

    retail = wb.Elf(wb.ELF_PATH)
    metrics = json.loads(wb.METRICS.read_text(encoding='utf-8'))
    if metrics['executable']['sha256'] != retail.sha256:
        parser.error('metrics describe a different retail ELF')
    exact = {row['id'] for row in metrics['functions'] if row['status'] == 'verified'}
    manifest = wb.manifest_by_address()
    symbols = json.loads((wb.BUILD / 'retail-symbols.json').read_text(encoding='utf-8'))
    inventory = json.loads((wb.BUILD / 'retail-functions.json').read_text(encoding='utf-8'))
    dispatch_reference = retail.loaded_bytes(0x375fb0, 80)
    entries = []
    seeds = defaultdict(list)
    for row in inventory['functions']:
        address, size = int(row['address'], 16), row['size']
        if size > args.max_size:
            continue
        symbol = symbols['by_address'].get(hex(address), {}).get('linkage') or row['names'][0]
        verified = f'{address:#x}:{size}' in exact and address in manifest
        if verified:
            symbol = manifest[address]['symbol']
        parsed = signature(symbol)
        if not parsed:
            continue
        code = retail.loaded_bytes(address, size)
        key = shape(code)
        if args.copy_only and not {30, 31} <= {word >> 26 for word in key}:
            continue
        unit = (row.get('compilation_units') or [{}])[0].get('source', '')
        entry = dict(address=address, size=size, symbol=symbol, signature=parsed,
                     unit=unit, register_shape=key, branch_shape=branch_shape(code))
        group = (bool(parsed[1]), parsed[2])
        if verified:
            if Path(manifest[address]['variants'][0]['source']).suffix in {'.c', '.cpp'}:
                seeds[group].append(entry)
        else:
            entry['recipe'] = dispatch_recipe(entry, code, dispatch_reference)
            entries.append((group, entry))
    targets = []
    for key, row in entries:
        ranked = []
        for seed in seeds[key]:
            gap = abs(seed['size'] - row['size'])
            if gap > args.max_size_gap:
                continue
            left, right = row['branch_shape'], seed['branch_shape']
            alignment = SequenceMatcher(None, left, right, autojunk=False)
            if alignment.quick_ratio() < 0.7:
                continue
            common = sum(block.size for block in alignment.get_matching_blocks())
            distance = max(len(left), len(right)) - common
            if distance <= args.max_shape_differences:
                rank = (distance, gap, seed['register_shape'] != row['register_shape'],
                        seed['unit'] != row['unit'], seed['signature'][1] != row['signature'][1],
                        abs(seed['address'] - row['address']))
                ranked.append((rank, seed))
        if ranked or row['recipe']:
            ranked.sort(key=lambda item: item[0])
            targets.append((row, [seed for _, seed in ranked[:args.seeds]]))
    targets.sort(key=lambda item: (item[0]['size'], item[0]['address']))
    selected = targets[:args.limit] if args.limit else targets
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        rows = list(pool.map(lambda pair: try_family(*pair, output, retail), selected))
    verified = [row for row in rows if any(x.get('verified') for x in row['attempts'])]
    for row in rows:
        row['status'] = ('exact' if any(x.get('verified') for x in row['attempts']) else 'candidate'
                         if any('words' in x for x in row['attempts']) else 'build_error')
    report = dict(eligible=len(targets), searched=len(rows),
                  exact_bytes=sum(row['size'] for row in verified),
                  status_counts=dict(Counter(row['status'] for row in rows)), functions=rows)
    path = output / 'report.json'
    path.write_text(json.dumps(report, indent=2, default=str) + '\n', encoding='utf-8')
    print(f'{len(targets)} candidates with C/C++ seeds or recipes, {len(rows)} searched: '
          f'{report["status_counts"]}')
    print(f'{report["exact_bytes"]} verified bytes; {path}')


if __name__ == '__main__':
    main()
