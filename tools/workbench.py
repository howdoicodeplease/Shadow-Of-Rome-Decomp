"""Shared helpers for the recovery workbench tools.

This module is deliberately dependency-light: it wraps the existing ELF,
DWARF and build adapters so scaffold/mutate/family_clone/diffclass/finalize/
queue do not each re-implement manifest lookup, symbol resolution, type
spelling, disassembly or byte comparison.

Nothing here writes to the manifest or the retail executable.
"""

from __future__ import annotations

import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
PROJECT = DECOMP.parent
ELF_PATH = PROJECT / 'SLES_529.50'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'
BUILD = DECOMP / 'build'
SCAFFOLD = BUILD / 'scaffold'
CLONES = BUILD / 'clones'
MUTATE = BUILD / 'mutate'
FINALIZE = BUILD / 'finalize'
WORKBENCH_CACHE = BUILD / 'workbench-inventory.json'
RETAIL_GP = BUILD / 'retail-gp.json'
ABSOLUTE_REFS = BUILD / 'retail-absolute-references.json'
RETAIL_SYMBOLS = BUILD / 'retail-symbols.json'
CLASS_LAYOUTS = BUILD / 'class-layouts.json'
FAMILY_REPORT = BUILD / 'family-report.json'
METRICS = BUILD / 'retail-metrics.json'
OBJDUMP = (BUILD / 'toolchains' / 'ps2dev' / 'ee' / 'bin' /
           'mips64r5900el-ps2-elf-objdump.exe')
LINKER = (BUILD / 'toolchains' / 'ps2dev' / 'ee' / 'bin' /
          'mips64r5900el-ps2-elf-ld.bfd.exe')
DEFAULT_GP = 0x4b8a70
SHARED_ASM_RANGES = ('guard_se_call_main', 'set_effect', 'emfa_init',
                     '_exit', 'func_100218')
DEFAULT_FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full')

sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

from build_function import build  # noqa: E402
from decode import decode_word  # noqa: E402
from match import Elf  # noqa: E402

_ELF = None
_INVENTORY = None
_MANIFEST = None
_LAYOUTS = None
_RETAIL_GP = None
_ABSOLUTE = None
_SYMBOLS = None


# ---------------------------------------------------------------------------
# basic io


def load_json(path, default=None):
    path = Path(path)
    if not path.exists():
        return default
    return json.loads(path.read_text(encoding='utf-8'))


def write_json(path, payload):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_name(path.name + '.tmp')
    temp.write_text(json.dumps(payload, indent=1) + '\n', encoding='utf-8')
    os.replace(temp, path)


def parse_int(value, default=None):
    if value is None:
        return default
    if isinstance(value, int):
        return value
    text = str(value).strip()
    try:
        return int(text, 0)
    except ValueError:
        return default


def hexaddr(value):
    return '0x%x' % int(value)


def sha256_bytes(data):
    return hashlib.sha256(data).hexdigest()


def sha256_text(text):
    return hashlib.sha256(text.encode('utf-8')).hexdigest()


# ---------------------------------------------------------------------------
# retail data


def elf():
    global _ELF
    if _ELF is None:
        _ELF = Elf(str(ELF_PATH))
    return _ELF


def retail_code(address, size):
    return elf().code(int(address), int(size))


def manifest():
    global _MANIFEST
    if _MANIFEST is None:
        _MANIFEST = load_json(MANIFEST, {'functions': []})
    return _MANIFEST


def manifest_entries():
    return manifest().get('functions', [])


def manifest_by_address():
    result = {}
    for entry in manifest_entries():
        result[int(entry['address'], 16)] = entry
    return result


def asm_entries():
    payload = load_json(ASM_MANIFEST, {'functions': []})
    return payload.get('functions', [])


def inventory(refresh=False):
    """Return the DWARF inventory, cached on disk keyed by the ELF hash."""
    global _INVENTORY
    if _INVENTORY is not None and not refresh:
        return _INVENTORY
    digest = elf().sha256
    if not refresh:
        cached = load_json(WORKBENCH_CACHE)
        if cached and cached.get('sha256') == digest and cached.get('functions'):
            _INVENTORY = cached
            return cached
    from dwarf1 import inventory as read_inventory
    payload = read_inventory(elf())
    write_json(WORKBENCH_CACHE, payload)
    _INVENTORY = payload
    return payload


def inventory_index():
    return {int(item['address'], 16): item
            for item in inventory().get('functions', [])}


def _match_token(token, item):
    text = str(token).strip()
    address = parse_int(text)
    if address is not None:
        return int(item['address'], 16) == address
    lowered = text.lower()
    if lowered in {name.lower() for name in item.get('names', [])}:
        return True
    return any(lowered in name.lower() for name in item.get('names', []))


def resolve(token, *, quiet=False):
    """Resolve an address or name fragment to a retail function record."""
    address = parse_int(token)
    index = inventory_index()
    if address is not None:
        item = index.get(address)
        if item is None:
            raise SystemExit('no DWARF function at %s' % hexaddr(address))
        return describe(item)
    text = str(token).lower()
    matches = [item for item in index.values()
               if any(text in name.lower() for name in item.get('names', []))]
    if not matches:
        raise SystemExit('no function name matching %r' % token)
    if len(matches) > 1:
        exact = [item for item in matches
                 if any(text == name.lower() for name in item.get('names', []))]
        if exact:
            matches = exact
        else:
            # Prefer the smallest address-stable match and report the rest.
            matches.sort(key=lambda item: int(item['address'], 16))
            if not quiet:
                print('warning: %d functions match %r; using %s' % (
                    len(matches), token, matches[0]['names'][0]),
                    file=sys.stderr)
    return describe(matches[0])


def describe(item):
    address = int(item['address'], 16)
    names = list(item.get('names') or [])
    entry = manifest_by_address().get(address)
    symbol = entry.get('symbol') if entry else None
    return {
        'address': address,
        'size': int(item['size']),
        'names': names,
        'name': names[0] if names else 'func_%x' % address,
        'symbol': symbol or names[0] if names else symbol,
        'entry': entry,
        'inventory': item,
        'units': [unit.get('source') for unit in item.get('compilation_units', [])],
    }


def signature(address, *, include_locals=False):
    """Read the DWARF subprogram for a function, if it has one."""
    item = inventory_index().get(int(address))
    if not item or not item.get('subprogram_offsets'):
        return None
    from dwarf1 import subprogram
    debug = elf().sections[elf().names.index('.debug')]
    data = elf().section_data(debug)
    try:
        return subprogram(data, int(item['subprogram_offsets'][0], 16),
                          codewarrior=True, include_locals=include_locals)
    except Exception:  # noqa: BLE001 - malformed legacy records are common
        return None


def symbol_at(address):
    """Best available name for a retail address."""
    address = int(address)
    entry = manifest_by_address().get(address)
    if entry:
        return entry['symbol']
    item = inventory_index().get(address)
    if item and item.get('names'):
        return item['names'][0]
    symbols = retail_symbols()
    by_address = symbols.get('by_address') or {}
    value = by_address.get(hexaddr(address)) or by_address.get('%08x' % address)
    if isinstance(value, list):
        return value[0]
    if value:
        return value
    return 'FUN_%08x' % address


def retail_symbols():
    global _SYMBOLS
    if _SYMBOLS is None:
        _SYMBOLS = load_json(RETAIL_SYMBOLS, {})
    return _SYMBOLS


def class_members(type_name):
    """Flattened {offset: member} for a DWARF class name, or None."""
    global _LAYOUTS
    if _LAYOUTS is None:
        from class_layouts import Layouts
        _LAYOUTS = Layouts(CLASS_LAYOUTS)
    return _LAYOUTS.flatten(type_name)


def gp_references(address):
    global _RETAIL_GP
    if _RETAIL_GP is None:
        _RETAIL_GP = load_json(RETAIL_GP, {'references': []})
    target = int(address)
    rows = []
    for ref in _RETAIL_GP.get('references', []):
        if int(ref.get('function_address', '0x0'), 16) != target:
            continue
        target_address = parse_int(ref.get('target_if_declared_gp'))
        if target_address is None:
            continue
        rows.append({
            'site': parse_int(ref.get('site')),
            'target': target_address,
            'instruction': ref.get('instruction'),
            'offset': ref.get('offset'),
        })
    return rows


def absolute_references(address):
    global _ABSOLUTE
    if _ABSOLUTE is None:
        _ABSOLUTE = load_json(ABSOLUTE_REFS, {'references': []})
    target = int(address)
    rows = []
    for ref in _ABSOLUTE.get('references', []):
        if int(ref.get('function_address', '0x0'), 16) != target:
            continue
        value = parse_int(ref.get('address'))
        if value is None:
            continue
        rows.append({
            'site': parse_int(ref.get('site')),
            'lui_site': parse_int(ref.get('lui_site')),
            'target': value,
            'instruction': ref.get('instruction'),
            'variables': ref.get('variable_names') or [],
        })
    return rows


def variable_name(address, preferred=''):
    """Pick a usable identifier for a data address."""
    if preferred and re.fullmatch(r'[A-Za-z_]\w*', preferred):
        return preferred
    candidates = []
    for source in (gp_references(address), absolute_references(address)):
        for ref in source:
            candidates.extend(ref.get('variables') or [])
    for name in candidates:
        if name and re.fullmatch(r'[A-Za-z_]\w*', name):
            return name
    return 'DAT_%08x' % int(address)


def variable_type(address):
    for ref in gp_references(address):
        pass
    return None


# ---------------------------------------------------------------------------
# DWARF type spelling


FUNDAMENTAL_NAMES = {
    'void': 'void', 'signed char': 'signed char', 'unsigned char': 'unsigned char',
    'signed short': 'short', 'unsigned short': 'unsigned short',
    'signed integer': 'int', 'unsigned integer': 'unsigned int',
    'signed int': 'int', 'unsigned int': 'unsigned int',
    'float': 'float', 'double': 'double', 'long': 'long',
    'unsigned long': 'unsigned long', 'bool': 'bool',
}


def type_name(type_info):
    if not type_info:
        return 'void'
    reference = type_info.get('type_reference') or {}
    name = reference.get('name')
    if not name:
        name = type_info.get('fundamental_type')
    if not name:
        tag = reference.get('tag')
        if tag == '0x1':
            return 'void'
        return 'void'
    name = FUNDAMENTAL_NAMES.get(name, name)
    modifiers = type_info.get('modifiers') or []
    if 'reference' in modifiers:
        name += ' &'
    if 'pointer' in modifiers:
        name = name + ' *'
    return name


def identifier(name, fallback):
    if name and re.fullmatch(r'[A-Za-z_]\w*', name):
        return name
    return fallback


def signature_text(sp, *, name=None):
    if not sp:
        return None
    result = type_name(sp.get('return_type'))
    call = name or sp.get('linkage_name') or sp.get('name') or 'func'
    params = []
    for index, param in enumerate(sp.get('formal_parameters') or []):
        spelling = type_name(param.get('type'))
        params.append('%s %s' % (spelling, identifier(param.get('name'),
                                                       'arg%d' % index)))
    return '%s %s(%s)' % (result, call, ', '.join(params) if params else 'void')


# ---------------------------------------------------------------------------
# instruction helpers


LOAD_STORE = {
    0x20: 1, 0x24: 1, 0x28: 1, 0x30: 1, 0x34: 1, 0x38: 1,  # lb/lbu/lh/lhu/lw/lwu
    0x1b: 8, 0x1f: 8, 0x3f: 8, 0x37: 8, 0x23: 4, 0x2b: 4,  # ld/sd/lwu/sw
    0x26: 2, 0x2a: 2, 0x22: 2,  # lwl/lwr/swl
    0x1e: 16, 0x1a: 16,  # lq/sq
}
MEMORY_OPS = {
    0x20: 'lb', 0x24: 'lbu', 0x21: 'lh', 0x25: 'lhu', 0x23: 'lw', 0x27: 'lwu',
    0x1b: 'ld', 0x28: 'sb', 0x29: 'sh', 0x2b: 'sw', 0x3f: 'sd', 0x1e: 'lq',
    0x1a: 'sq', 0x26: 'lwl', 0x2a: 'lwl', 0x22: 'lwl',
}
BRANCH_OPS = {
    0x04: 'beq', 0x05: 'bne', 0x06: 'blez', 0x07: 'bgtz',
    0x01: 'regimm', 0x14: 'beql', 0x15: 'bnel', 0x16: 'blezl', 0x17: 'bgtzl',
}
COP_OPS = {0x10: 'cop0', 0x11: 'cop1', 0x12: 'cop2', 0x13: 'cop3'}


def word_fields(word):
    word = int(word)
    return {
        'word': word,
        'op': (word >> 26) & 0x3f,
        'rs': (word >> 21) & 0x1f,
        'rt': (word >> 16) & 0x1f,
        'rd': (word >> 11) & 0x1f,
        'sa': (word >> 6) & 0x1f,
        'fn': word & 0x3f,
        'imm': word & 0xffff,
        'simm': ((word & 0xffff) - 0x10000
                 if word & 0x8000 else word & 0xffff),
        'target': word & 0x3ffffff,
        'text': decode_word(word),
    }


def instruction_text(word):
    return decode_word(int(word))


def words(address, size):
    data = retail_code(address, size)
    return [int.from_bytes(data[i:i + 4], 'little')
            for i in range(0, len(data) - 3, 4)]


def instructions(address, size):
    return [(int(address) + index * 4, word_fields(word))
            for index, word in enumerate(words(address, size))]


def listing(address, size):
    lines = []
    for pc, info in instructions(address, size):
        lines.append('%08x  %08x  %s' % (pc, info['word'], info['text']))
    return lines


def direct_calls(address, size):
    calls = []
    for pc, info in instructions(address, size):
        if info['op'] != 3:
            continue
        target = ((pc + 4) & 0xf0000000) | (info['target'] << 2)
        if address <= target < address + size:
            continue
        calls.append({'site': pc, 'target': target})
    return calls


def branch_target(info, pc):
    if info['op'] == 2:
        return ((pc + 4) & 0xf0000000) | (info['target'] << 2)
    if info['op'] == 3:
        return ((pc + 4) & 0xf0000000) | (info['target'] << 2)
    if info['op'] in BRANCH_OPS or info['op'] == 0x01:
        return pc + 4 + (info['simm'] << 2)
    return None


def executable_available(image, address):
    ends = [vaddr + file_size for kind, off, vaddr, mem, file_size, _, flags, _
            in image.segments if kind == 1 and flags & 1 and vaddr <= address]
    return max(ends) - address if ends else 0


# ---------------------------------------------------------------------------
# manifest variant parsing


def parse_command(command):
    """Parse a manifest variant command into build parameters."""
    compiler = None
    opt = '-O3'
    flags = []
    defsyms = []
    gp = rodata = sdata = data = None
    index = 0
    while index < len(command):
        item = command[index]
        if item.endswith('mwccps2.exe'):
            compiler = item
        elif item.startswith('--opt='):
            opt = item.split('=', 1)[1]
        elif item == '--opt' and index + 1 < len(command):
            opt = command[index + 1]
            index += 1
        elif item.startswith('--flag='):
            flags.append(item.split('=', 1)[1])
        elif item == '--flag' and index + 1 < len(command):
            flags.append(command[index + 1])
            index += 1
        elif item.startswith('--defsym='):
            defsyms.append(item.split('=', 1)[1])
        elif item == '--defsym' and index + 1 < len(command):
            defsyms.append(command[index + 1])
            index += 1
        elif item.startswith('--gp='):
            gp = item.split('=', 1)[1]
        elif item == '--gp' and index + 1 < len(command):
            gp = command[index + 1]
            index += 1
        elif item.startswith('--rodata='):
            rodata = item.split('=', 1)[1]
        elif item == '--rodata' and index + 1 < len(command):
            rodata = command[index + 1]
            index += 1
        elif item.startswith('--sdata='):
            sdata = item.split('=', 1)[1]
        elif item == '--sdata' and index + 1 < len(command):
            sdata = command[index + 1]
            index += 1
        elif item.startswith('--data='):
            data = item.split('=', 1)[1]
        elif item == '--data' and index + 1 < len(command):
            data = command[index + 1]
            index += 1
        index += 1
    if compiler:
        compiler_path = (BUILD / compiler).resolve()
    else:
        compiler_path = (BUILD / 'toolchains' / '3.0b38-030307' /
                         'mwccps2.exe').resolve()
    return {
        'compiler': compiler_path,
        'opt': opt,
        'flags': flags,
        'defsyms': defsyms,
        'gp': gp,
        'rodata': rodata,
        'sdata': sdata,
        'data': data,
    }


def entry_variant(address):
    value = parse_int(address)
    entry = manifest_by_address().get(value) if value is not None else None
    if not entry:
        return None
    variants = entry.get('variants') or []
    if not variants:
        return None
    parsed = parse_command(variants[0].get('command') or [])
    parsed['source'] = variants[0].get('source')
    return parsed


def default_config(address=None):
    config = {
        'compiler': BUILD / 'toolchains' / 'mwcps2-3.0b50-030527' / 'mwccps2.exe',
        'opt': '-O3',
        'flags': list(DEFAULT_FLAGS),
        'defsyms': [],
        'gp': None,
        'rodata': None,
        'sdata': None,
        'data': None,
    }
    if address is not None:
        stored = entry_variant(address)
        if stored:
            config.update(stored)
            config.pop('source', None)
    return config


# ---------------------------------------------------------------------------
# build and compare


def _defsym_strings(defsyms):
    result = []
    for item in defsyms or ():
        if isinstance(item, str):
            result.append(item)
        elif isinstance(item, (tuple, list)) and len(item) == 2:
            result.append('%s=0x%x' % (item[0], int(item[1])))
        else:
            raise ValueError('bad defsym %r' % (item,))
    return result


def build_score(source, function, config, *, work=None, timeout=120,
                diagnostics=subprocess.PIPE):
    """Build one source and compare it with the retail function.

    Returns a dict with size, diff (words, including size delta), actual and
    expected code, and a per-word mismatch list.
    """
    address = int(function['address'])
    size = int(function['size'])
    symbol = function['symbol']
    if work is None:
        work = Path(tempfile.mkdtemp(prefix='workbench-', dir=str(MUTATE)))
    work = Path(work)
    work.mkdir(parents=True, exist_ok=True)
    output = work / 'candidate.elf'
    compiler = Path(config['compiler'])
    flags = tuple(config.get('flags') or ())
    defsyms = _defsym_strings(config.get('defsyms'))
    result = {
        'address': address, 'size': size, 'symbol': symbol,
        'source': str(source), 'ok': False, 'diff': 10 ** 9,
    }
    try:
        build(compiler, LINKER, Path(source), output, hex(address), symbol,
              config.get('opt', '-O3'), extra_flags=flags, defsyms=defsyms,
              gp=config.get('gp'), rodata=config.get('rodata'),
              sdata=config.get('sdata'), data=config.get('data'),
              diagnostics=diagnostics)
        image = Elf(str(output))
        try:
            got, got_size = image.function(symbol)
        except Exception:
            names = image.functions_at(address)
            if not names:
                raise ValueError('candidate defines no function at %s' % hexaddr(address))
            got, got_size = image.function(names[0])
        available = min(got_size, size, executable_available(image, got)) & ~3
        if available <= 0:
            raise ValueError('candidate has no executable bytes')
        actual = image.code(got, available)
        expected = retail_code(address, available)
    except Exception as exc:  # noqa: BLE001
        detail = ''
        for stream in ('stderr', 'stdout'):
            value = getattr(exc, stream, None)
            if value:
                if isinstance(value, bytes):
                    value = value.decode('utf-8', 'replace')
                detail = value.strip().splitlines()
                if detail:
                    detail = ' | '.join(line.strip() for line in detail[-4:])
                    break
        result['error'] = (detail or str(exc))[:800]
        return result

    mismatches = []
    for offset in range(0, available, 4):
        left = expected[offset:offset + 4]
        right = actual[offset:offset + 4]
        if left != right:
            mismatches.append({
                'address': address + offset,
                'expected': int.from_bytes(left, 'little'),
                'actual': int.from_bytes(right, 'little'),
            })
    diff = abs(got_size - size) // 4 + len(mismatches)
    result.update({
        'ok': got_size == size and not mismatches,
        'diff': diff,
        'candidate_size': got_size,
        'expected_size': size,
        'available': available,
        'actual': actual,
        'expected': expected,
        'mismatches': mismatches,
        'work': str(work),
    })
    return result


def score_text(result):
    if result.get('error'):
        return 'BUILD FAIL %s' % result['error'].splitlines()[-1][:160]
    return 'size %d (retail %d) diff %d words' % (
        result['candidate_size'], result['expected_size'], result['diff'])


# ---------------------------------------------------------------------------
# symbol/address helpers


def defsym_map(config):
    result = {}
    for item in _defsym_strings(config.get('defsyms')):
        if '=' not in item:
            continue
        name, value = item.split('=', 1)
        address = parse_int(value)
        if address is not None:
            result[name] = address
    return result


def safe_name(name, prefix='obj'):
    cleaned = re.sub(r'[^A-Za-z0-9_]', '_', str(name))
    if not cleaned or cleaned[0].isdigit():
        cleaned = prefix + '_' + cleaned
    return cleaned


def unit_for(function):
    units = function.get('units') or []
    for unit in units:
        if unit:
            return Path(unit).stem
    return 'recovered'


def source_name(function):
    return '%x_%s.cpp' % (function['address'],
                          safe_name(function['name'], 'func'))


# ---------------------------------------------------------------------------
# formatting


def table(headers, rows):
    widths = [len(str(header)) for header in headers]
    for row in rows:
        for index, cell in enumerate(row):
            widths[index] = max(widths[index], len(str(cell)))
    lines = ['  '.join(str(header).ljust(widths[index])
                       for index, header in enumerate(headers))]
    lines.append('  '.join('-' * width for width in widths))
    for row in rows:
        lines.append('  '.join(str(cell).ljust(widths[index])
                               for index, cell in enumerate(row)))
    return '\n'.join(lines)
