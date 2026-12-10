#!/usr/bin/env python3
"""Sibling finder: start an unmatched function from the C of a matched twin.

Matches come in families (camera move_type*, chop inits, area progs, emfa/em
move functions, Torch_SE_Controler_*, efc base/_event/_area triples ...).
This tool compares the retail instruction shape of every function that is not
yet in C with every C-matched function and, for a target, writes a starting
draft cloned from the closest one.

Similarity is computed on register-free opcode keys (op, funct, fmt, MMI
funct), so a sibling with other registers, offsets, constants and callees
still scores high:

    shape   difflib ratio of the two opcode-key sequences
    name    1.0 when the names agree after digits are masked
            (move_type19 ~ move_type20, em2e_camera_ctrl ~ em22_camera_ctrl)
    score   0.8 * shape + 0.2 * name, times a size-ratio penalty

Commands:

    python -B tools/siblings.py scan [--min 0.8] [--limit 60] [--group group2]
        rank unmatched functions by their best matched sibling; writes
        build/siblings/report.md and report.json

    python -B tools/siblings.py find 0x2619e0 [--top 8]
        the closest matched functions for one target

    python -B tools/siblings.py emit 0x2619e0 [--seed 0x261800] [--top 3]
        clone the best seed(s) onto the target with family_clone's alignment
        (callee, gp/absolute address and immediate substitution), rename the
        function, build every candidate and keep the best as
        build/siblings/<addr>/<name>.cpp with a scaffold-style build.py,
        so `python build/siblings/<addr>/build.py` and
        `tools/shuffle.py run build/siblings/<addr>` work on it directly.

    python -B tools/siblings.py batch --min 0.9 [--limit 40] [--group group3]
        emit for every target above a score; writes build/siblings/batch.md

Nothing under src/ or config/ is written.  An exact clone is registered the
normal way (finalize.py with the CONFIG printed in build.py).
"""

from __future__ import annotations

import argparse
import copy
import difflib
import json
import re
import struct
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'siblings'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import family_clone  # noqa: E402

CACHE = OUT / 'shapes.json'


# ---------------------------------------------------------------------------
# features


def opkey(word):
    op = word >> 26
    if op == 0:
        return word & 0x3f
    if op == 1:
        return 0x40 + ((word >> 16) & 0x1f)
    if op in (0x10, 0x11, 0x12):
        fmt = (word >> 21) & 0x1f
        return 0x100 * op + 0x40 * (fmt & 3) + (word & 0x3f) + (fmt << 12)
    if op == 0x1c:
        return 0x1c00 + (word & 0x7ff)
    return 0x80 + op


def shapes(refresh=False):
    """address -> opcode-key list for every retail function (cached)."""
    if CACHE.exists() and not refresh:
        data = json.loads(CACHE.read_text(encoding='utf-8'))
        return {int(key): value for key, value in data.items()}
    result = {}
    image = wb.elf()
    for item in wb.inventory()['functions']:
        address = int(item['address'], 16)
        size = int(item['size'])
        if size < 8:
            continue
        try:
            code = image.code(address, size)
        except Exception:  # noqa: BLE001
            continue
        result[address] = [opkey(int.from_bytes(code[i:i + 4], 'little'))
                           for i in range(0, len(code) - 3, 4)]
    OUT.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps({str(key): value for key, value in result.items()}),
                     encoding='utf-8')
    return result


def name_key(name):
    base = (name or '').split('::')[-1].split('__')[0]
    tokens = []
    for token in base.split('_'):
        tokens.append('#' if re.search(r'\d', token) else token.lower())
    key = '_'.join(tokens)
    return key if key.strip('#_') else ''


def functions():
    """(matched seeds, unmatched targets) as dicts with address/size/name."""
    inventory = {int(item['address'], 16): item for item in wb.inventory()['functions']}
    manifest = wb.manifest_by_address()
    seeds, targets = {}, {}
    for address, item in inventory.items():
        name = item['names'][0] if item.get('names') else 'FUN_%x' % address
        row = {'address': address, 'size': int(item['size']), 'name': name,
               'unit': (item.get('compilation_units') or [{}])[0].get('source', '')}
        entry = manifest.get(address)
        if entry:
            variant = (entry.get('variants') or [{}])[0]
            source = variant.get('source') or ''
            if not source.endswith(('.cpp', '.c')):
                continue
            row['source'] = source
            row['symbol'] = entry.get('symbol')
            seeds[address] = row
        else:
            targets[address] = row
    return seeds, targets


def parallel_groups():
    path = DECOMP / 'config' / 'parallel-groups.json'
    if not path.exists():
        return {}
    data = json.loads(path.read_text(encoding='utf-8'))
    result = {}
    groups = data.get('groups', data)
    if isinstance(groups, dict):
        for group, value in groups.items():
            units = value.get('units', value) if isinstance(value, dict) else value
            for unit in units or ():
                if isinstance(unit, str):
                    result[unit] = group
    return result


class Index:
    def __init__(self, refresh=False):
        self.shape = shapes(refresh)
        self.seeds, self.targets = functions()
        self.by_name = {}
        for seed in self.seeds.values():
            key = name_key(seed['name'])
            if key:
                self.by_name.setdefault(key, []).append(seed)
        self.grams = {}
        for address in list(self.seeds) + list(self.targets):
            seq = self.shape.get(address)
            if seq:
                self.grams[address] = set(zip(seq, seq[1:], seq[2:]))
        self.seed_list = [seed for seed in self.seeds.values() if seed['address'] in self.grams]

    def similar(self, target, top=5, prefilter=15):
        address = target['address']
        seq = self.shape.get(address)
        grams = self.grams.get(address)
        if not seq or not grams or len(seq) < 4:
            return []
        size = target['size']
        key = name_key(target['name'])
        named = {seed['address'] for seed in self.by_name.get(key, ())}
        rough = []
        for seed in self.seed_list:
            ratio = seed['size'] / size
            if seed['address'] not in named and not 0.6 <= ratio <= 1.67:
                continue
            other = self.grams[seed['address']]
            union = len(grams | other)
            jac = len(grams & other) / union if union else 0.0
            if seed['address'] in named:
                jac += 1.0
            rough.append((jac, seed))
        rough.sort(key=lambda item: -item[0])
        result = []
        for _, seed in rough[:prefilter]:
            other = self.shape[seed['address']]
            matcher = difflib.SequenceMatcher(None, seq, other, autojunk=False)
            if matcher.real_quick_ratio() < 0.5:
                continue
            shape_score = matcher.ratio()
            name_score = 1.0 if seed['address'] in named else 0.0
            small, large = sorted((len(seq), len(other)))
            penalty = 1.0 if small / large >= 0.85 else 0.6 + 0.4 * small / large / 0.85
            score = (0.8 * shape_score + 0.2 * name_score) * penalty
            result.append({'seed': seed, 'score': round(score, 4),
                           'shape': round(shape_score, 4), 'name': name_score})
        result.sort(key=lambda item: -item['score'])
        return result[:top]


    def pair_score(self, target, seed):
        """Similarity of one (target, seed) pair, same formula as similar()."""
        seq = self.shape.get(target['address'])
        other = self.shape.get(seed['address'])
        if not seq or not other or len(seq) < 4:
            return 0.0
        named = name_key(target['name']) and name_key(target['name']) == name_key(seed['name'])
        small, large = sorted((len(seq), len(other)))
        if not named and small / large < 0.6:
            return 0.0
        grams, other_grams = self.grams[target['address']], self.grams[seed['address']]
        union = len(grams | other_grams)
        if not named and (not union or len(grams & other_grams) / union < 0.25):
            return 0.0
        matcher = difflib.SequenceMatcher(None, seq, other, autojunk=False)
        if matcher.real_quick_ratio() < 0.5:
            return 0.0
        penalty = 1.0 if small / large >= 0.85 else 0.6 + 0.4 * small / large / 0.85
        return round((0.8 * matcher.ratio() + 0.2 * (1.0 if named else 0.0)) * penalty, 4)


# ---------------------------------------------------------------------------
# emit


BUILD_PY = '''#!/usr/bin/env python3
"""Build and compare the sibling clone for {name} (seed {seed_name} {seed})."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "tools"))
import workbench as wb

SOURCE = HERE / {source!r}
CONFIG = {{
    "compiler": str(DECOMP / {compiler!r}),
    "opt": {opt!r},
    "flags": {flags!r},
    "defsyms": {defsyms!r},
    "gp": {gp!r},
    "rodata": {rodata!r},
    "sdata": {sdata!r},
    "data": {data!r},
}}

function = wb.resolve({address!r})
result = wb.build_score(SOURCE, function, CONFIG,
                        work=HERE / "build")
print(wb.score_text(result))
if result.get("error"):
    raise SystemExit(2)
for row in result["mismatches"][:40]:
    print("  %08x retail %08x %-32s build %08x %s" % (
        row["address"], row["expected"],
        wb.instruction_text(row["expected"]), row["actual"],
        wb.instruction_text(row["actual"])))
raise SystemExit(0 if result["ok"] else 1)
'''


def rel_compiler(path):
    path = Path(path).resolve()
    try:
        return path.relative_to(DECOMP).as_posix()
    except ValueError:
        return str(path)


def clone_one(target_fn, seed_row, out):
    """Clone one seed onto the target. Returns a result dict (never raises)."""
    seed_fn = wb.resolve(hex(seed_row['address']), quiet=True)
    seed_fn['symbol'] = seed_row.get('symbol') or seed_fn['symbol']
    if seed_row.get('source_path'):  # an exact draft not yet registered (tools/propagate.py reseed)
        source_path = Path(seed_row['source_path'])
        config = copy.deepcopy(seed_row['config'])
    else:
        variant = wb.entry_variant(seed_row['address'])
        source_path = (BUILD / variant['source']).resolve()
        config = None
    if not source_path.exists():
        return {'seed': hex(seed_row['address']), 'error': 'seed source missing'}
    text = source_path.read_text(encoding='utf-8')
    if config is None:
        config = wb.default_config(seed_row['address'])
    try:
        text, report = family_clone.clone(seed_fn, target_fn, text, config)
    except Exception as exc:  # noqa: BLE001
        return {'seed': hex(seed_row['address']), 'error': 'clone failed: %s' % exc}
    # rename the function itself (base name and the seed's mangled symbol)
    seed_symbol = seed_fn.get('symbol') or ''
    seed_base = seed_symbol.split('__')[0] if '__' in seed_symbol else seed_fn['name'].split('::')[-1]
    target_linkage = (wb.signature(target_fn['address']) or {}).get('linkage_name') or ''
    target_base = target_fn['name'].split('::')[-1]
    text = family_clone.replace_identifier(text, seed_base, target_base)
    if '__' in seed_symbol:
        text = family_clone.replace_identifier(
            text, seed_symbol, seed_symbol.replace(seed_base, target_base, 1))
    text, renamed_class = class_rename(text, seed_symbol, target_linkage)
    config['defsyms'] = list(report['defsyms'])
    if renamed_class:
        old_cls, new_cls = renamed_class
        config['defsyms'] = [item.replace('%d%s' % (len(old_cls), old_cls),
                                          '%d%s' % (len(new_cls), new_cls))
                             for item in config['defsyms']]
    header = ('// Sibling clone of %s (%s) onto %s (%s) by tools/siblings.py.\n'
              '// Calls, globals and immediates were mapped from the aligned retail code;\n'
              '// check the substitutions (README.md) before trusting names.\n\n'
              % (seed_fn['name'], hex(seed_fn['address']), target_fn['name'],
                 hex(target_fn['address'])))
    text = header + text
    work = out / ('seed_%x' % seed_row['address'])
    work.mkdir(parents=True, exist_ok=True)
    name = wb.safe_name(target_base, 'func') + source_path.suffix
    candidate = work / name
    candidate.write_text(text, encoding='utf-8')
    result = wb.build_score(candidate, target_fn, config, work=work / 'build')
    # undefined callee symbols: retry with defsyms resolved through the address map
    for _ in range(3):
        if not result.get('error'):
            break
        missing = re.findall(r"undefined reference to [`']([^`']+)", result['error'])
        added = False
        for symbol in missing:
            base = symbol.split('__', 1)[0]
            for old, new in report['address_map'].items():
                new_address = wb.parse_int(new)
                signature = wb.signature(new_address) or {}
                if signature.get('name') == base or wb.symbol_at(new_address) == symbol:
                    definition = '%s=%s' % (symbol, new)
                    if definition not in config['defsyms']:
                        config['defsyms'].append(definition)
                        added = True
                    break
        if not added:
            break
        result = wb.build_score(candidate, target_fn, config, work=work / 'build')
    fixes = []
    if not result.get('error') and result['diff'] > 0:
        text, result, table_fixes = fix_tables(text, candidate, target_fn, config, work, result)
        fixes += table_fixes
    if not result.get('error') and result['diff'] > 0:
        result, pin_fixes = fix_pins(candidate, target_fn, config, work, result)
        fixes += pin_fixes
    if not result.get('error') and 0 < result['diff'] <= 60 and \
            result['candidate_size'] == result['expected_size']:
        text, result, literal_fixes = fix_constants(text, candidate, target_fn, config, work, result)
        fixes += literal_fixes
    data_bad = []
    if not result.get('error'):
        text, result, table_fixes = fix_data(candidate, text, target_fn, config, work, result)
        fixes += table_fixes
        if not result.get('error'):
            data_bad = data_check(Path(result['work']) / 'candidate.elf', config)
    if renamed_class:
        fixes.insert(0, 'class %s -> %s' % renamed_class)
    return {
        'data_mismatch': ['%s 0x%x built %s retail %s' % (
            name, address, hex(left) if left is not None else '?',
            hex(right) if right is not None else '?') for name, address, left, right in data_bad],
        'seed': hex(seed_row['address']), 'seed_name': seed_fn['name'],
        'constant_fixes': fixes,
        'seed_source': str(source_path), 'candidate': candidate, 'text': text,
        'config': config, 'report': report,
        'diff': result.get('diff', 10 ** 9) if not result.get('error') else 10 ** 9,
        'error': result.get('error'), 'size': result.get('candidate_size'),
    }


FLOAT_LITERAL = re.compile(r'(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)[fF]?(?![\w.])')
INT_LITERAL = re.compile(r'(?<![\w.])(-?)(0[xX][0-9a-fA-F]+|\d+)([uUlL]*)(?![\w.])')


def f32(bits):
    return struct.unpack('<f', struct.pack('<I', bits & 0xffffffff))[0]


def float_text(value):
    for digits in range(1, 10):
        text = '%.*g' % (digits, value)
        if struct.unpack('<f', struct.pack('<f', float(text)))[0] == \
                struct.unpack('<f', struct.pack('<f', value))[0]:
            break
    if 'e' not in text and '.' not in text:
        text += '.0'
    return text + 'f'


def zero_load(word):
    """Destination register of `daddu/addu/or rd,zero,zero` (a literal 0), else None."""
    if word >> 26 == 0 and (word & 0x3f) in (0x2d, 0x21, 0x25) and (word >> 16) & 0x3ff == 0:
        return (word >> 11) & 0x1f
    return None


def small_load(word):
    """(register, value) of `addiu rt,zero,K`, else None."""
    if word >> 26 == 0x09 and (word >> 21) & 0x1f == 0:
        return (word >> 16) & 0x1f, ((word & 0xffff) ^ 0x8000) - 0x8000
    return None


def constant_pairs(result):
    """(kind, built value, retail value) for immediates that differ in place."""
    pairs = []
    expected, actual = result['expected'], result['actual']
    mismatched = {row['address'] - result['address'] for row in result['mismatches']}
    for offset in sorted(mismatched):
        want = int.from_bytes(expected[offset:offset + 4], 'little')
        got = int.from_bytes(actual[offset:offset + 4], 'little')
        # a literal 0 is `daddu rd,zero,zero`, any other small one `addiu rt,zero,K`
        zero_w, zero_g = zero_load(want), zero_load(got)
        li_w, li_g = small_load(want), small_load(got)
        if zero_g is not None and li_w is not None and zero_g == li_w[0]:
            pairs.append(('int', 0, li_w[1]))
            continue
        if zero_w is not None and li_g is not None and zero_w == li_g[0]:
            pairs.append(('int', li_g[1], 0))
            continue
        if want >> 16 != got >> 16:
            continue                       # opcode or registers differ: not a constant
        op = want >> 26
        if op == 0x0f:                     # lui: float constant (lui + ori/next)
            low_want = low_got = 0
            nxt = offset + 4
            if nxt + 4 <= len(expected):
                w2 = int.from_bytes(expected[nxt:nxt + 4], 'little')
                g2 = int.from_bytes(actual[nxt:nxt + 4], 'little')
                if w2 >> 26 == 0x0d and (w2 >> 16) & 0x1f == (want >> 16) & 0x1f:
                    low_want, low_got = w2 & 0xffff, g2 & 0xffff
            pairs.append(('float', f32((got & 0xffff) << 16 | low_got),
                          f32((want & 0xffff) << 16 | low_want)))
            pairs.append(('int', (got & 0xffff) << 16 | low_got, (want & 0xffff) << 16 | low_want))
        elif op in (0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x18, 0x19):
            signed = op in (0x08, 0x09, 0x0a, 0x18, 0x19)
            g, w = got & 0xffff, want & 0xffff
            if signed:
                g, w = (g ^ 0x8000) - 0x8000, (w ^ 0x8000) - 0x8000
            pairs.append(('int', g, w))
    unique = []
    for item in pairs:
        if item not in unique:
            unique.append(item)
    return unique


def literal_edits(text, kind, got, want):
    edits = []
    if kind == 'float':
        for match in FLOAT_LITERAL.finditer(text):
            try:
                value = float(match.group(1))
            except ValueError:
                continue
            if struct.pack('<f', value) == struct.pack('<f', got):
                edits.append((match.start(), match.end(), float_text(want)))
        return edits
    if got in (1, -1):
        # an increment that became a step: x++ -> x += N
        op = '++' if got == 1 else '--'
        for match in re.finditer(r'([A-Za-z_][\w.\->\[\]]*)%s' % re.escape(op), text):
            edits.append((match.start(), match.end(), '%s += %d' % (match.group(1), want)))
    for match in INT_LITERAL.finditer(text):
        sign, digits = match.group(1), match.group(2)
        try:
            value = int(digits, 0)
        except ValueError:          # 082: not a C integer literal the way int() reads it
            continue
        if got == 0 and value == 0 and text[:match.start()].rstrip()[-1:] not in (',', '('):
            continue                # a literal 0 that became K: only call arguments
        value = -value if sign else value
        # the compiler can emit N for a source literal N-1 or N+1 (x > 5 -> slti 6)
        for delta in (0, -1, 1):
            if value == got + delta:
                new_value = want + delta
                body = ('0x%x' % abs(new_value)) if digits.lower().startswith('0x') else str(abs(new_value))
                edits.append((match.start(), match.end(),
                              ('-' if new_value < 0 else '') + body + match.group(3)))
                break
    return edits


def data_check(elf_path, config):
    """Compare pinned .data/.rodata/.sdata contents of a build with retail.

    build_score (and the gate) only compare code bytes, so a cloned
    function-pointer or jump table can name the seed's functions and still
    "match".  Returns a list of (section, address, built word, retail word).
    """
    from match import Elf
    pinned = {'.data': config.get('data'), '.rodata': config.get('rodata'),
              '.sdata': config.get('sdata')}
    image = Elf(str(elf_path))
    retail = wb.elf()
    bad = []
    for name, section in zip(image.names, image.sections):
        if name not in pinned or not pinned[name] or section[5] == 0:
            continue
        address, size = section[3], section[5]
        built = image.section_data(section)
        try:
            original = retail.code(address, size)
        except Exception:  # noqa: BLE001
            bad.append((name, address, None, None))
            continue
        for offset in range(0, size - 3, 4):
            left = int.from_bytes(built[offset:offset + 4], 'little')
            right = int.from_bytes(original[offset:offset + 4], 'little')
            if left != right:
                bad.append((name, address + offset, left, right))
    return bad


def fix_data(candidate, text, target_fn, config, work, result):
    """Point defsyms named in a cloned table at the retail table's entries."""
    fixes = []
    for _ in range(3):
        bad = data_check(Path(result['work']) / 'candidate.elf', config)
        if not bad:
            break
        by_address = {}
        for item in config['defsyms']:
            name, _, value = item.partition('=')
            by_address.setdefault(wb.parse_int(value), []).append(name)
        changed = False
        for _, _, built, want in bad:
            if built is None or not want or built not in by_address:
                continue
            retail_symbol = wb.symbol_at(want) or ''
            dwarf_name = (wb.signature(want) or {}).get('name') or ''
            for old_name in by_address[built]:
                old_def = '%s=0x%x' % (old_name, built)
                if old_def not in config['defsyms']:
                    continue
                config['defsyms'].remove(old_def)
                if '__' in retail_symbol:
                    new_name = retail_symbol
                elif re.fullmatch(r'[A-Za-z_]\w*', dwarf_name or retail_symbol):
                    base = dwarf_name or retail_symbol
                    new_name = base + ('__' + old_name.split('__', 1)[1] if '__' in old_name else '')
                else:
                    new_name = None
                if new_name and not new_name.startswith('FUN_') and new_name != old_name:
                    # rename the source identifier (base name) and the defsym
                    old_base, new_base = old_name.split('__')[0], new_name.split('__')[0]
                    text = family_clone.replace_identifier(text, old_base, new_base)
                    config['defsyms'].append('%s=0x%x' % (new_name, want))
                else:
                    config['defsyms'].append('%s=0x%x' % (old_name, want))
                fixes.append('table %s -> %s' % (old_name, new_name or hex(want)))
                changed = True
        if not changed:
            break
        candidate.write_text(text, encoding='utf-8')
        result = wb.build_score(candidate, target_fn, config, work=work / 'build')
        if result.get('error'):
            break
    return text, result, fixes


_DATA_REFS = None


def data_refs():
    """Every data address a lui/addiu (or ori) pair forms anywhere in retail .text.

    Used to find where one retail table ends: the next address some code
    refers to.  Cached in build/siblings/data_refs.json.
    """
    global _DATA_REFS
    if _DATA_REFS is not None:
        return _DATA_REFS
    cache = OUT / 'data_refs.json'
    if cache.exists():
        _DATA_REFS = sorted(json.loads(cache.read_text()))
        return _DATA_REFS
    # the retail ELF has unnamed sections, so take .text from the inventory
    inventory = wb.inventory_index()
    text_lo = min(inventory)
    last = max(inventory)
    text_hi = last + int(inventory[last].get('size') or 0)
    text_hi += (-text_hi) % 4
    refs = set(hi_lo_addresses(wb.retail_code(text_lo, text_hi - text_lo)).values())
    _DATA_REFS = sorted(a for a in refs if not text_lo <= a < text_hi)
    OUT.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps(_DATA_REFS))
    return _DATA_REFS


TABLE_RE = re.compile(r'\b(\w+)\s*\[\s*(\d*)\s*\]\s*=\s*\{([^{}]*)\}')


def _table_words(address, limit=64):
    """Retail words of the table at address, up to the next referenced address."""
    import bisect
    refs = data_refs()
    index = bisect.bisect_right(refs, address)
    end = refs[index] if index < len(refs) else address + 4 * limit
    count = max(1, min(limit, (end - address) // 4))
    return list(wb.words(address, count * 4))


def fix_tables(text, candidate, target_fn, config, work, result):
    """Re-read cloned function-pointer tables from the target's own retail data.

    A clone keeps the seed's initializer (its entries and its length).  For each
    initializer made only of function names and zeros, find the built table the
    clone's code addresses, take the retail address at the same code offset,
    read the target's table there (length = up to the next address any retail
    code refers to, trailing zeros kept) and rewrite the initializer, its
    length, the defsyms and the .data pin.  Kept only if the diff drops.
    """
    from match import Elf
    fixes = []
    try:
        image = Elf(str(Path(result['work']) / 'candidate.elf'))
    except Exception:  # noqa: BLE001
        return text, result, fixes
    want = hi_lo_addresses(result['expected'])
    got = hi_lo_addresses(result['actual'])
    by_name = {}
    for item in config['defsyms']:
        name, _, value = item.partition('=')
        by_name[name] = wb.parse_int(value)
        by_name.setdefault(name.split('__')[0], wb.parse_int(value))
    original_text, original_config = text, copy.deepcopy(config)
    changed = False
    for match in list(TABLE_RE.finditer(text)):
        entries = [e.strip() for e in match.group(3).split(',') if e.strip()]
        if not entries or not all(re.fullmatch(r'[A-Za-z_]\w*|0|NULL', e) for e in entries):
            continue
        values = [0 if e in ('0', 'NULL') else by_name.get(e) for e in entries]
        if None in values or not any(values):
            continue
        built_at = None
        for offset, address in got.items():
            try:
                data = image.loaded_bytes(address, 4 * len(values))
            except Exception:  # noqa: BLE001
                continue
            if data and [int.from_bytes(data[i:i + 4], 'little')
                         for i in range(0, len(data), 4)] == values:
                built_at = (offset, address)
                break
        if not built_at or built_at[0] not in want:
            continue
        retail_at = want[built_at[0]]
        try:
            words = _table_words(retail_at)
        except Exception:  # noqa: BLE001
            continue
        if not words or words == values:
            continue
        work_text, work_config = text, copy.deepcopy(config)
        new_entries = []
        for word in words:
            if word == 0:
                new_entries.append('0')
                continue
            known = [n for n, v in by_name.items() if v == word and '__' not in n]
            if known:
                new_entries.append(known[0])
                continue
            symbol = wb.symbol_at(word) or ''
            base = (wb.signature(word) or {}).get('name') or symbol.split('__')[0]
            if not re.fullmatch(r'[A-Za-z_]\w*', base or '') or base.startswith('FUN_'):
                new_entries = None
                break
            # declare it like an existing entry and pin it
            model = next((e for e in entries if e not in ('0', 'NULL')), None)
            decl = re.search(r'^[^\n;{}]*\b%s\s*\([^;{}]*\)\s*;' % re.escape(model), work_text, re.M)
            if not re.search(r'\b%s\b' % re.escape(base), work_text):
                if not decl:
                    new_entries = None
                    break
                work_text = work_text.replace(decl.group(0), decl.group(0) + '\n' + re.sub(
                    r'\b%s\b' % re.escape(model), base, decl.group(0)), 1)
            model_sym = next((n for n in by_name if n.split('__')[0] == model and '__' in n), None)
            mangled = symbol if '__' in symbol else (
                base + '__' + model_sym.split('__', 1)[1] if model_sym else base)
            work_config['defsyms'].append('%s=0x%x' % (mangled, word))
            by_name[base] = word
            new_entries.append(base)
        if new_entries is None:
            continue
        # move the .data pin with the table
        for key in ('data', 'rodata', 'sdata'):
            pin = work_config.get(key)
            if pin and wb.parse_int(pin) <= built_at[1] < wb.parse_int(pin) + 0x10000:
                work_config[key] = hex(retail_at - (built_at[1] - wb.parse_int(pin)))
                break
        # trailing zeros may be alignment padding or a NULL terminator: try both
        variants = [new_entries]
        stripped = list(new_entries)
        while len(stripped) > 1 and stripped[-1] == '0':
            stripped.pop()
        if stripped != new_entries:
            variants.insert(0, stripped)
        for variant in variants:
            size = match.group(2) and str(len(variant))
            new = '%s[%s] = {\n        %s,\n    }' % (match.group(1), size or '', ', '.join(variant))
            trial_text = work_text.replace(match.group(0), new, 1)
            candidate.write_text(trial_text, encoding='utf-8')
            trial = wb.build_score(candidate, target_fn, work_config, work=work / 'build')
            if not trial.get('error') and trial['diff'] < result['diff']:
                text, result = trial_text, trial
                config.clear()
                config.update(copy.deepcopy(work_config))
                fixes.append('table %s: %d entries from retail 0x%x' % (
                    match.group(1), len(variant), retail_at))
                changed = True
                break
    candidate.write_text(text, encoding='utf-8')
    if not changed:
        return original_text, result, []
    # leave the work dir built from the kept text
    result = wb.build_score(candidate, target_fn, config, work=work / 'build')
    return text, result, fixes


def class_rename(text, seed_symbol, target_linkage):
    """classA::f -> classB::g when the mangled names say the classes differ."""
    def owner(symbol):
        match = re.search(r'__(\d+)([A-Za-z_]\w*)F', symbol or '')
        if match and len(match.group(2)) >= int(match.group(1)):
            return match.group(2)[:int(match.group(1))]
        return None
    old, new = owner(seed_symbol), owner(target_linkage)
    if old and new and old != new and not re.search(r'\b%s\b' % re.escape(new), text):
        text = family_clone.replace_identifier(text, old, new)
        text = text.replace('%d%s' % (len(old), old), '%d%s' % (len(new), new))
        return text, (old, new)
    return text, None


def hi_lo_addresses(code):
    """offset of lui -> 32-bit address for each lui/addiu (or ori) pair."""
    words = [int.from_bytes(code[i:i + 4], 'little') for i in range(0, len(code) - 3, 4)]
    result = {}
    for index, word in enumerate(words):
        if word >> 26 != 0x0f:
            continue
        reg = (word >> 16) & 0x1f
        for look in range(index + 1, min(index + 8, len(words))):
            nxt = words[look]
            op = nxt >> 26
            if op in (0x09, 0x0d) and (nxt >> 21) & 0x1f == reg:
                low = nxt & 0xffff
                if op == 0x09:
                    low = (low ^ 0x8000) - 0x8000
                result[index * 4] = ((word & 0xffff) << 16) + low & 0xffffffff
                break
    return result


def fix_pins(candidate, target_fn, config, work, result):
    """Shift pinned .data/.rodata/.sdata by the address delta the clone shows."""
    pinned = [key for key in ('data', 'rodata', 'sdata') if config.get(key)]
    if not pinned:
        return result, []
    want = hi_lo_addresses(result['expected'])
    got = hi_lo_addresses(result['actual'])
    deltas = {}
    for offset, address in got.items():
        if offset in want and want[offset] != address:
            delta = want[offset] - address
            deltas[delta] = deltas.get(delta, 0) + 1
    # gp-relative (.sdata) accesses: same opcode and rt, base $gp, other offset
    for index in range(0, min(len(result['expected']), len(result['actual'])) - 3, 4):
        left = int.from_bytes(result['expected'][index:index + 4], 'little')
        right = int.from_bytes(result['actual'][index:index + 4], 'little')
        if left != right and left >> 16 == right >> 16 and (left >> 21) & 0x1f == 28 \
                and left >> 26 not in (0x09, 0x0d, 0x0f):
            delta = ((left & 0xffff) ^ 0x8000) - ((right & 0xffff) ^ 0x8000)
            deltas[delta] = deltas.get(delta, 0) + 1
    fixes = []
    for delta, _ in sorted(deltas.items(), key=lambda item: -item[1])[:3]:
        for key in pinned:
            trial = dict(config)
            trial[key] = hex(wb.parse_int(config[key]) + delta)
            score = wb.build_score(candidate, target_fn, trial, work=work / 'build')
            if not score.get('error') and score['diff'] < result['diff']:
                fixes.append('%s %s -> %s' % (key, config[key], trial[key]))
                config[key] = trial[key]
                result = score
    return result, fixes


def fix_constants(text, candidate, target_fn, config, work, result, rounds=6):
    """Greedy literal repair: try each literal that produced a wrong immediate."""
    fixes = []
    for _ in range(rounds):
        if result['diff'] == 0:
            break
        best = None
        tried = 0
        for kind, got, want in constant_pairs(result):
            for start, end, new in literal_edits(text, kind, got, want)[:12 if got else 40]:
                if tried >= 60:
                    break
                tried += 1
                trial = text[:start] + new + text[end:]
                candidate.write_text(trial, encoding='utf-8')
                score = wb.build_score(candidate, target_fn, config, work=work / 'build')
                if score.get('error') or score['diff'] >= result['diff']:
                    continue
                if best is None or score['diff'] < best[1]['diff']:
                    best = (trial, score, '%s -> %s' % (text[start:end], new))
        if best is None:
            break
        text, result = best[0], best[1]
        fixes.append(best[2])
    candidate.write_text(text, encoding='utf-8')
    return text, result, fixes


def emit(index, target_address, seeds=None, top=3, quiet=False):
    target_fn = wb.resolve(hex(target_address), quiet=True)
    target_row = index.targets.get(target_address) or {
        'address': target_address, 'size': target_fn['size'], 'name': target_fn['name']}
    if seeds:
        candidates = [{'seed': index.seeds[wb.parse_int(seed)], 'score': None}
                      for seed in seeds if wb.parse_int(seed) in index.seeds]
    else:
        candidates = index.similar(target_row, top=top)
    if not candidates:
        return None
    out = OUT / ('%x' % target_address)
    out.mkdir(parents=True, exist_ok=True)
    results = []
    for item in candidates:
        result = clone_one(target_fn, item['seed'], out)
        result['score'] = item.get('score')
        results.append(result)
        if not quiet:
            print('  seed %s %-34s sim %s -> %s' % (
                result['seed'], item['seed']['name'][:34], item.get('score'),
                'build error: %s' % (result['error'] or '')[:100] if result.get('error')
                else '%d words' % result['diff']))
    good = [item for item in results if 'text' in item]
    previous = out / 'result.json'
    if good and previous.exists():
        try:
            old = json.loads(previous.read_text(encoding='utf-8'))
        except ValueError:
            old = {}
        new_best = min(item['diff'] for item in good)
        if old.get('diff') is not None and not old.get('error') and old['diff'] <= new_best:
            if not quiet:
                print('  kept the earlier draft (%s words from seed %s)' % (old['diff'], old.get('seed')))
            old['kept'] = True
            return old
    if not good:
        return {'target': hex(target_address), 'name': target_fn['name'], 'results': results}
    best = min(good, key=lambda item: (item['diff'], len(item.get('data_mismatch') or [])))
    name = best['candidate'].name
    (out / name).write_text(best['text'], encoding='utf-8')
    config = best['config']
    (out / 'build.py').write_text(BUILD_PY.format(
        name=target_fn['name'], seed_name=best['seed_name'], seed=best['seed'],
        source=name, compiler=rel_compiler(config['compiler']), opt=config.get('opt', '-O3'),
        flags=list(config.get('flags') or []), defsyms=list(config.get('defsyms') or []),
        gp=config.get('gp'), rodata=config.get('rodata'), sdata=config.get('sdata'),
        data=config.get('data'), address=hex(target_address)), encoding='utf-8')
    report = best['report']
    readme = [
        '# %s (%s, %d bytes): sibling clone' % (target_fn['name'], hex(target_address),
                                                  target_fn['size']),
        '',
        '- seed: %s %s (%s)' % (best['seed'], best['seed_name'], best['seed_source']),
        '- fixes applied: %s' % ('; '.join(best.get('constant_fixes') or []) or 'none'),
        '- pinned data/rodata check: %s' % (
            'ok' if not best.get('data_mismatch') else
            'DIFFERS (code may match but a table does not): ' + '; '.join(best['data_mismatch'][:6])),
        '- result: %s' % ('%d words' % best['diff'] if not best.get('error')
                          else 'build error: %s' % best['error']),
        '- build: `python %s`' % (out / 'build.py').relative_to(DECOMP).as_posix(),
        '- next: fix what is left from disassembly (scaffold.py %s gives DWARF locals), '
        'then `python -B tools/shuffle.py run %s` for register/order diffs'
        % (hex(target_address), out.relative_to(DECOMP).as_posix()),
        '',
        '## Candidates', '',
    ]
    for item in results:
        readme.append('- %s %s sim %s: %s' % (
            item['seed'], item.get('seed_name', ''), item.get('score'),
            ('error ' + (item.get('error') or '')[:160]) if item.get('error')
            else '%s words' % item.get('diff')))
    readme += ['', '## Substitutions from the aligned code (check them)', '']
    for row in report.get('replacements', [])[:80]:
        readme.append('- %s: `%s` -> `%s`' % (row['kind'], row['old'], row['new']))
    (out / 'README.md').write_text('\n'.join(readme) + '\n', encoding='utf-8')
    summary = {'target': hex(target_address), 'name': target_fn['name'],
               'size': target_fn['size'], 'seed': best['seed'], 'seed_name': best['seed_name'],
               'score': best.get('score'), 'diff': best['diff'], 'error': best.get('error'),
               'data_ok': not best.get('data_mismatch'),
               'dir': str(out)}
    (out / 'result.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    if not quiet:
        print('best: seed %s -> %s%s; draft %s' % (
            best['seed'], '%d words' % best['diff'] if not best.get('error') else 'build error',
            '' if not best.get('data_mismatch') else ' (DATA TABLE DIFFERS: %d words)'
            % len(best['data_mismatch']), out / name))
    return summary


# ---------------------------------------------------------------------------
# commands


def select_targets(index, args):
    groups = parallel_groups() if getattr(args, 'group', None) else {}
    rows = []
    for target in index.targets.values():
        if target['size'] < args.min_size:
            continue
        if args.group and groups.get(target['unit']) != args.group:
            continue
        rows.append(target)
    return rows


def cmd_scan(args):
    started = time.time()
    index = Index(args.refresh)
    rows = []
    targets = select_targets(index, args)
    for number, target in enumerate(sorted(targets, key=lambda item: -item['size'])):
        best = index.similar(target, top=1)
        if best and best[0]['score'] >= args.min:
            rows.append({'target': hex(target['address']), 'name': target['name'],
                         'size': target['size'], 'unit': target['unit'],
                         'seed': hex(best[0]['seed']['address']),
                         'seed_name': best[0]['seed']['name'],
                         'score': best[0]['score'], 'shape': best[0]['shape'],
                         'name_match': best[0]['name']})
        if number and number % 250 == 0:
            print('  %d/%d targets, %d hits, %.0fs' % (number, len(targets), len(rows),
                                                       time.time() - started), flush=True)
    rows.sort(key=lambda item: (-item['score'], -item['size']))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'report.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    lines = ['# Unmatched functions with a matched sibling', '',
             'tools/siblings.py scan (min score %.2f). `python -B tools/siblings.py emit <target>` '
             'writes a draft cloned from the seed.' % args.min, '',
             '| target | name | bytes | unit | seed | seed name | score | shape | name |',
             '|---|---|---:|---|---|---|---:|---:|---:|']
    for row in rows:
        lines.append('| %s | %s | %d | %s | %s | %s | %.3f | %.3f | %d |' % (
            row['target'], row['name'], row['size'], row['unit'], row['seed'],
            row['seed_name'], row['score'], row['shape'], row['name_match']))
    (OUT / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    total = sum(row['size'] for row in rows)
    print('%d targets with a sibling >= %.2f (%d bytes); build/siblings/report.md'
          % (len(rows), args.min, total))
    for row in rows[:args.limit]:
        print('%s %-34s %5d  <- %s %-30s %.3f' % (row['target'], row['name'][:34], row['size'],
                                                   row['seed'], row['seed_name'][:30], row['score']))
    return 0


def cmd_find(args):
    index = Index(args.refresh)
    address = int(wb.resolve(args.target, quiet=True)['address'])
    target = index.targets.get(address)
    if target is None:
        target = dict(index.seeds.get(address) or {})
        print('note: %s is already matched in C' % hex(address))
    for item in index.similar(target, top=args.top):
        seed = item['seed']
        print('%s %-36s %5d B  score %.3f shape %.3f name %d  %s' % (
            hex(seed['address']), seed['name'][:36], seed['size'], item['score'],
            item['shape'], item['name'], seed.get('source', '')))
    return 0


def cmd_emit(args):
    index = Index(args.refresh)
    address = int(wb.resolve(args.target, quiet=True)['address'])
    summary = emit(index, address, seeds=args.seed, top=args.top)
    if summary is None:
        print('no sibling found')
        return 1
    return 0 if summary.get('diff') == 0 else 1


def cmd_batch(args):
    index = Index(args.refresh)
    report = OUT / 'report.json'
    if not report.exists() or args.rescan:
        cmd_scan(argparse.Namespace(refresh=False, min=args.min, limit=0, group=args.group,
                                    min_size=args.min_size))
    rows = [row for row in json.loads(report.read_text(encoding='utf-8'))
            if row['score'] >= args.min]
    if args.group:
        groups = parallel_groups()
        rows = [row for row in rows if groups.get(row['unit']) == args.group]
    rows = [row for row in rows if wb.parse_int(row['target']) in index.targets]
    if args.limit:
        rows = rows[:args.limit]
    results = []
    for row in rows:
        print('### %s %s <- %s %s (%.3f)' % (row['target'], row['name'], row['seed'],
                                             row['seed_name'], row['score']), flush=True)
        summary = emit(index, wb.parse_int(row['target']), top=args.top)
        if summary:
            results.append(summary)
    results.sort(key=lambda item: (item.get('diff', 10 ** 9), item['target']))
    lines = ['# Sibling clone batch', '',
             'Drafts in build/siblings/<addr>/ (run its build.py). 0 words = exact.', '',
             '| target | name | bytes | seed | seed name | sim | words |',
             '|---|---|---:|---|---|---:|---:|']
    for item in results:
        lines.append('| %s | %s | %s | %s | %s | %s | %s |' % (
            item['target'], item['name'], item.get('size'), item.get('seed'),
            item.get('seed_name'), item.get('score'),
            item['diff'] if not item.get('error') else 'error'))
    (OUT / 'batch.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    exact = [item for item in results if item.get('diff') == 0]
    print('%d drafts, %d exact; build/siblings/batch.md' % (len(results), len(exact)))
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--refresh', action='store_true', help='recompute the shape cache')
    sub = parser.add_subparsers(dest='command', required=True)
    scan = sub.add_parser('scan')
    scan.add_argument('--min', type=float, default=0.8)
    scan.add_argument('--limit', type=int, default=40)
    scan.add_argument('--group', help='only units of this parallel group')
    scan.add_argument('--min-size', type=int, default=24)
    find = sub.add_parser('find')
    find.add_argument('target')
    find.add_argument('--top', type=int, default=8)
    emit_parser = sub.add_parser('emit')
    emit_parser.add_argument('target')
    emit_parser.add_argument('--seed', action='append')
    emit_parser.add_argument('--top', type=int, default=3)
    batch = sub.add_parser('batch')
    batch.add_argument('--min', type=float, default=0.9)
    batch.add_argument('--limit', type=int, default=40)
    batch.add_argument('--group')
    batch.add_argument('--min-size', type=int, default=24)
    batch.add_argument('--top', type=int, default=2)
    batch.add_argument('--rescan', action='store_true')
    args = parser.parse_args(argv)
    return {'scan': cmd_scan, 'find': cmd_find, 'emit': cmd_emit, 'batch': cmd_batch}[
        args.command](args)


if __name__ == '__main__':
    raise SystemExit(main())
