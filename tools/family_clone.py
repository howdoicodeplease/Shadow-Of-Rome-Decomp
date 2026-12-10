"""Clone a verified seed function onto a sibling retail function.

The seed source is aligned with the target instruction stream.  Aligned
instructions yield four kinds of substitutions:

* gp-relative loads/stores  -> global symbol/address changes
* lui/addiu address pairs   -> absolute data and call targets
* jal targets               -> callee symbol changes
* identical opcodes with different immediates -> frame/state constants

Those maps are applied to the seed source and its defsym list, the clone is
built, and the word diff is reported.  Nothing is registered; --apply writes
the candidate into decomp/src for the normal finalize step.

    python decomp/tools/family_clone.py --seed 0x391510 --target 0x391370
    python decomp/tools/family_clone.py --seed 0x3818f0 --target 0x3aed20 --apply
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import diffclass  # noqa: E402


def address_at(instructions, index):
    """Reconstruct a lui+addiu/ori address starting at this instruction."""
    if index >= len(instructions):
        return None
    pc, info = instructions[index]
    if info['op'] != 0x0f:
        return None
    for lookahead in range(1, min(4, len(instructions) - index)):
        nxt = instructions[index + lookahead][1]
        if nxt['op'] in (0x09, 0x18, 0x19, 0x0c, 0x0d, 0x0e) and nxt['rt'] == info['rt']:
            return ((info['imm'] << 16) + (
                nxt['simm'] if nxt['op'] in (0x09, 0x18, 0x19) else nxt['imm'])) & 0xffffffff
    return None


def access_address(info):
    if info['op'] in wb.MEMORY_OPS and info['rs'] == 28:  # gp
        return (wb.DEFAULT_GP + info['simm']) & 0xffffffff
    if info['op'] == 3:
        pc = info['pc']
        return ((pc + 4) & 0xf0000000) | (info['target'] << 2)
    return None


def annotated(function):
    rows = []
    instructions = wb.instructions(function['address'], function['size'])
    for index, (pc, info) in enumerate(instructions):
        info = dict(info)
        info['pc'] = pc
        info['address'] = address_at(instructions, index)
        info['access'] = access_address(info)
        info['shape'] = diffclass.shape(info)
        rows.append(info)
    return rows


def maps_from_alignment(seed_rows, target_rows):
    matcher = difflib.SequenceMatcher(
        None, [row['shape'] for row in seed_rows],
        [row['shape'] for row in target_rows], autojunk=False)
    address_map = {}
    constant_map = {}
    call_map = {}
    pairs = 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag not in ('equal', 'replace'):
            continue
        for offset in range(min(i2 - i1, j2 - j1)):
            left = seed_rows[i1 + offset]
            right = target_rows[j1 + offset]
            pairs += 1
            if left.get('address') and right.get('address'):
                if left['address'] != right['address']:
                    address_map[left['address']] = right['address']
            if left.get('access') and right.get('access'):
                if left['access'] != right['access']:
                    address_map[left['access']] = right['access']
            if left['op'] == 3 and right['op'] == 3:
                seed_call = ((left['pc'] + 4) & 0xf0000000) | (left['target'] << 2)
                target_call = ((right['pc'] + 4) & 0xf0000000) | (right['target'] << 2)
                if seed_call != target_call:
                    call_map[seed_call] = target_call
                    address_map[seed_call] = target_call
            if left['op'] == right['op']:
                if left['op'] in (0x08, 0x09, 0x0c, 0x0d, 0x0e, 0x18, 0x19):
                    if left['simm'] != right['simm'] and left.get('address') is None:
                        constant_map.setdefault(left['simm'], set()).add(right['simm'])
                elif left['op'] == 0 and left['fn'] in (0x00, 0x02, 0x03):
                    if left['sa'] != right['sa']:
                        constant_map.setdefault(left['sa'], set()).add(right['sa'])
    # A seed value with several possible targets is not safe to substitute.
    constants = {key: next(iter(values)) for key, values in constant_map.items()
                 if len(values) == 1 and key != next(iter(values))}
    values = collections_count(address_map.values())
    ambiguous = {key for key in address_map if values[address_map[key]] > 1}
    for key in ambiguous:
        address_map.pop(key, None)
    return address_map, constants, call_map, pairs


def collections_count(values):
    result = {}
    for value in values:
        result[value] = result.get(value, 0) + 1
    return result


def target_name(address, *, call=False):
    signature = wb.signature(address)
    if signature and signature.get('name') and re.fullmatch(r'[A-Za-z_]\w*',
                                                            signature['name']):
        return signature['name']
    if call:
        symbol = wb.symbol_at(address)
        if re.fullmatch(r'[A-Za-z_]\w*', symbol or ''):
            return symbol
        return 'FUN_%08x' % address
    return wb.variable_name(address)


def replace_identifier(source, old, new):
    if not old or old == new:
        return source
    return re.sub(r'(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])' % re.escape(old),
                  new, source)


def replace_number(source, old, new):
    if old == new:
        return source
    if old < 0:
        return source
    pattern = r'(?<![A-Za-z0-9_.])0[xX]%x(?![A-Za-z0-9_])' % old
    result = re.sub(pattern, '0x%x' % new, source)
    if old >= 2:
        pattern = r'(?<![A-Za-z0-9_.])%d(?![A-Za-z0-9_])' % old
        result = re.sub(pattern, '%d' % new, result)
    return result


def clone(seed, target, source_text, config, *, extra_replace=(), extra_defsyms=()):
    seed_rows = annotated(seed)
    target_rows = annotated(target)
    address_map, constant_map, call_map, pairs = maps_from_alignment(
        seed_rows, target_rows)
    text = source_text
    replacements = []
    for old, new in list(extra_replace):
        text = replace_identifier(text, old, new)
        replacements.append({'old': old, 'new': new, 'kind': 'explicit'})

    defsyms = []
    for item in config.get('defsyms') or ():
        if '=' not in item:
            continue
        name, value = item.split('=', 1)
        address = wb.parse_int(value)
        if address is None:
            defsyms.append(item)
            continue
        if address in address_map:
            new_address = address_map[address]
            new_name = target_name(new_address, call=address in call_map)
            # Source calls and declarations use the unmangled base name while
            # the defsym carries the linkage name; replace both.
            old_base = name.split('__', 1)[0]
            new_base = new_name.split('__', 1)[0]
            text = replace_identifier(text, name, new_name)
            text = replace_identifier(text, old_base, new_base)
            defsyms.append('%s=0x%x' % (new_name, new_address))
            replacements.append({'old': name, 'new': new_name,
                                 'kind': 'symbol',
                                 'old_address': wb.hexaddr(address),
                                 'new_address': wb.hexaddr(new_address)})
        else:
            defsyms.append('%s=0x%x' % (name, address))
    for definition in extra_defsyms:
        defsyms.append(definition)

    # Replace raw address literals before small constants.
    for old in sorted(address_map, key=lambda value: -value):
        new = address_map[old]
        text = replace_number(text, old, new)
        replacements.append({'old': wb.hexaddr(old), 'new': wb.hexaddr(new),
                             'kind': 'address'})
    for old in sorted(constant_map, key=lambda value: -abs(value)):
        new = constant_map[old]
        text = replace_number(text, old, new)
        replacements.append({'old': old, 'new': new, 'kind': 'constant'})

    config = dict(config)
    config['defsyms'] = list(dict.fromkeys(defsyms))
    return text, {
        'seed': wb.hexaddr(seed['address']),
        'target': wb.hexaddr(target['address']),
        'pairs': pairs,
        'address_map': {wb.hexaddr(key): wb.hexaddr(value)
                        for key, value in address_map.items()},
        'constant_map': {str(key): value for key, value in constant_map.items()},
        'call_map': {wb.hexaddr(key): wb.hexaddr(value)
                     for key, value in call_map.items()},
        'replacements': replacements,
        'defsyms': config['defsyms'],
    }


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--seed', required=True,
                        help='verified manifest address to clone from')
    parser.add_argument('--target', required=True,
                        help='retail address to clone onto')
    parser.add_argument('--replace', action='append', default=[],
                        help='explicit OLD=NEW identifier substitution')
    parser.add_argument('--defsym', action='append', default=[],
                        help='extra NAME=0xADDR definition')
    parser.add_argument('--out', type=Path)
    parser.add_argument('--apply', action='store_true',
                        help='write the candidate into decomp/src')
    parser.add_argument('--no-build', action='store_true')
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args(argv)

    seed = wb.resolve(args.seed, quiet=True)
    target = wb.resolve(args.target, quiet=True)
    seed_entry = wb.manifest_by_address().get(seed['address'])
    if not seed_entry:
        raise SystemExit('seed %s is not a verified manifest entry'
                         % wb.hexaddr(seed['address']))
    seed['symbol'] = seed_entry['symbol']
    variant = wb.entry_variant(seed['address'])
    if not variant or not variant.get('source'):
        raise SystemExit('seed has no stored variant/source')
    source_path = (wb.BUILD / variant['source']).resolve()
    if not source_path.exists():
        raise SystemExit('seed source missing: %s' % source_path)
    source_text = source_path.read_text(encoding='utf-8')
    config = wb.default_config(seed['address'])

    extra_replace = []
    for item in args.replace:
        if '=' not in item:
            raise SystemExit('bad --replace %r' % item)
        extra_replace.append(tuple(item.split('=', 1)))
    text, report = clone(seed, target, source_text, config,
                         extra_replace=extra_replace,
                         extra_defsyms=args.defsym)
    report['seed_source'] = str(source_path)

    out = args.out or (wb.CLONES / ('%x' % target['address']))
    out.mkdir(parents=True, exist_ok=True)
    candidate = out / 'clone.cpp'
    candidate.write_text(text, encoding='utf-8')

    build = None
    if not args.no_build:
        config['defsyms'] = list(report['defsyms'])
        base_targets = {}
        # Recover the target address of each renamed base from the address map
        # and the seed defsyms.
        for item in wb.entry_variant(seed['address']).get('defsyms') or ():
            if '=' not in item:
                continue
            old_name, old_value = item.split('=', 1)
            old_address = wb.parse_int(old_value)
            if old_address is None:
                continue
            new_address = None
            # report stores hex strings
            mapped = report['address_map'].get(wb.hexaddr(old_address))
            if mapped:
                new_address = wb.parse_int(mapped)
            if new_address is not None:
                base_targets[old_name.split('__', 1)[0]] = new_address
                signature = wb.signature(new_address)
                if signature and signature.get('name'):
                    base_targets[signature['name']] = new_address
        build = wb.build_score(candidate, target, config, work=out / 'build')
        repairs = []
        for _ in range(4):
            if not build.get('error'):
                break
            undefined = re.findall(r"undefined reference to [`']([^`']+)",
                                   build['error'])
            added = False
            for symbol in undefined:
                base = symbol.split('__', 1)[0]
                address = base_targets.get(base)
                definition = '%s=0x%x' % (symbol, address)
                if address is not None and definition not in config['defsyms']:
                    config['defsyms'].append(definition)
                    report['defsyms'].append(definition)
                    repairs.append(definition)
                    added = True
            if not added:
                break
            build = wb.build_score(candidate, target, config, work=out / 'build')
        report['symbol_repairs'] = repairs
        report['build'] = {key: value for key, value in build.items()
                           if key not in ('actual', 'expected')}
        if not build.get('error'):
            summary = diffclass.compare_code(build['expected'], build['actual'],
                                             target['address'], limit=40)
            report['classification'] = summary

    (out / 'report.json').write_text(json.dumps(report, indent=1) + '\n',
                                     encoding='utf-8')
    if args.json:
        print(json.dumps(report, indent=1))
    else:
        print('seed %s -> target %s' % (wb.hexaddr(seed['address']),
                                        wb.hexaddr(target['address'])))
        print('aligned pairs %d, address map %d, constants %d, calls %d' % (
            report['pairs'], len(report['address_map']),
            len(report['constant_map']), len(report['call_map'])))
        print('candidate:', candidate)
        if build:
            print(wb.score_text(build))
            if not build.get('error') and build['diff'] <= 40:
                summary = report['classification']
                print(diffclass.format_summary(summary, max_rows=16))
    if args.apply:
        unit = wb.unit_for(target)
        directory = wb.DECOMP / 'src' / unit
        directory.mkdir(parents=True, exist_ok=True)
        destination = directory / wb.source_name(target)
        header = ('// Cloned from %s (%s) with family_clone.py.\n'
                  '// Substitutions: %d aligned pairs, %d addresses, %d constants.\n\n'
                  % (seed['name'], wb.hexaddr(seed['address']),
                     report['pairs'], len(report['address_map']),
                     len(report['constant_map'])))
        destination.write_text(header + text, encoding='utf-8')
        print('wrote', destination)
    return 0 if build and build.get('ok') else 1


if __name__ == '__main__':
    raise SystemExit(main())
