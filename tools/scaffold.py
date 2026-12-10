"""Generate a compilable starting scaffold for one retail function.

The scaffold is built from three sources of truth and is never registered:

* DWARF: exact parameter/local list, linkage name, class names, line table.
* The retail instruction stream: which member offsets are touched, which
  globals are addressed through gp or %hi/%lo, which functions are called.
* The recovered class layout table: real member names/declarations where the
  debug info records them, byte-accurate padding where it does not.

It writes <dir>/<name>.cpp, a build/compare driver, a disassembly listing and a
register command.  The body contains the direct calls in instruction order with
a TODO marker; control flow, stores and branches still have to be recovered.

    python decomp/tools/scaffold.py 0x381b80
    python decomp/tools/scaffold.py emf2_normal_stand_up --out decomp/build/scaffold/standup
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

SAFE_BASE = re.compile(
    r'^(?:(?:unsigned|signed)\s+)?(?:char|short|int|long|float|double|bool|void)\s*\*?$')
FUNDAMENTALS = {'char', 'signed char', 'unsigned char', 'short', 'unsigned short',
                'int', 'unsigned int', 'long', 'unsigned long', 'float',
                'double', 'bool', 'void'}
KEYWORDS = {'if', 'for', 'while', 'switch', 'return', 'case', 'default',
            'class', 'struct', 'union', 'enum', 'void', 'int', 'char', 'short',
            'float', 'double', 'long', 'unsigned', 'signed', 'bool'}


# Sony libvu0, linked without DWARF; names follow src/include/vu0.h, which
# declares them. A call to one of these gets a defsym and no prototype.
VU0_LIBRARY = {
    0x103000: 'sceVu0ApplyMatrix', 0x103030: 'sceVu0MulMatrix',
    0x103078: 'sceVu0OuterProduct', 0x103098: 'sceVu0InnerProduct',
    0x1030c0: 'sceVu0Normalize', 0x103100: 'sceVu0TransposeMatrix',
    0x103148: 'sceVu0InversMatrix', 0x1031b8: 'sceVu0DivVector',
    0x1031f8: 'sceVu0InterVector', 0x103220: 'sceVu0AddVector',
    0x103238: 'sceVu0SubVector', 0x103250: 'sceVu0MulVector',
    0x103268: 'sceVu0ScaleVector', 0x103280: 'sceVu0TransMatrix',
    0x1032f8: 'sceVu0FTOI0Vector', 0x103328: 'sceVu0UnitMatrix',
    0x1033c8: 'sceVu0RotMatrixZ', 0x103470: 'sceVu0RotMatrixX',
    0x103518: 'sceVu0RotMatrixY', 0x103638: 'sceVu0RotMatrix',
    0x103b00: 'sceVu0RotTransPers', 0x103b48: 'sceVu0CopyVectorXYZ',
    0x103b68: 'sceVu0InterVectorXYZ', 0x103b98: 'sceVu0ScaleVectorXYZ',
}
VU0_TYPES = {('float', (4,)): 'sceVu0FVECTOR', ('int', (4,)): 'sceVu0IVECTOR',
             ('float', (4, 4)): 'sceVu0FMATRIX'}


def vu0_prototypes():
    """{name: (return, [parameter spellings])} parsed from src/include/vu0.h."""
    header = TOOLS.parent / 'src' / 'include' / 'vu0.h'
    result = {}
    pattern = re.compile(r'^(\w[\w\s\*]*?)\s*\b(sceVu0\w+)\((.*)\);\s*$')
    for line in header.read_text(encoding='utf-8').splitlines():
        match = pattern.match(line.strip())
        if not match:
            continue
        params = []
        for part in match.group(3).split(','):
            part = part.strip()
            if not part or part == 'void':
                continue
            if '(*' in part:  # float (*m0)[4]
                params.append('float (*)[4]')
            else:
                params.append(part.rsplit(' ', 1)[0].replace('* ', '*').strip())
        result[match.group(2)] = (match.group(1).strip(), params)
    return result


def _debug_data():
    elf = wb.elf()
    return elf.section_data(elf.sections[elf.names.index('.debug')])


def array_shape(type_info):
    """Return (element spelling, dims, element is function pointer) or None."""
    from dwarf1 import record
    from type_layout import array_details
    reference = (type_info or {}).get('type_reference') or {}
    if reference.get('tag') != '0x1':
        return None
    data = _debug_data()
    dims = []
    element = type_info
    while ((element or {}).get('type_reference') or {}).get('tag') == '0x1' \
            and not (element.get('modifiers')):
        try:
            _, _, values = record(data, int(element['type_reference']['offset'], 16))
        except (ValueError, KeyError):
            return None
        details = array_details(data, values)
        if not details.get('dimensions'):
            return None
        dims += [d.get('element_count') or 1 for d in details['dimensions']]
        element = details.get('element_type')
    inner = (element or {}).get('type_reference') or {}
    if inner.get('tag') == '0x15' and 'pointer' in ((element or {}).get('modifiers') or []):
        return 'void', tuple(dims), True
    return wb.type_name(element), tuple(dims), False


def local_declaration(local, uses):
    """C declaration for a DWARF local, or None when its type is unknown."""
    name = wb.identifier(local.get('name'), None)
    if not name:
        return None
    type_info = local.get('type')
    shape = array_shape(type_info)
    if shape:
        element, dims, function_pointer = shape
        if function_pointer:
            return 'void (*%s%s)(void);' % (name, ''.join('[%d]' % d for d in dims))
        vu0 = VU0_TYPES.get((element.strip(), dims))
        if vu0:
            uses.add('vu0')
            return '%s %s;' % (vu0, name)
        if element.strip() == 'void':
            return None
        return '%s %s%s;' % (element, name, ''.join('[%d]' % d for d in dims))
    spelling = param_type(type_info)
    if spelling.strip() in ('void', 'void *') and not type_info:
        return None
    return '%s %s;' % (spelling, name)


def initializer_hints(function):
    """Addresses of .data aggregates copied into the stack with lq/sq.

    CodeWarrior emits a local aggregate initializer as lui/addiu of a .data
    address followed by quadword loads from it; the draft then needs
    `--data <first address>` so the rebuilt .data lands at the retail spot.
    """
    found = []
    instructions = wb.instructions(function['address'], function['size'])
    for index, (pc, info) in enumerate(instructions):
        if info['op'] != 0x0f:
            continue
        register, address = info['rt'], None
        for _, nxt in instructions[index + 1:index + 4]:
            if nxt['op'] == 0x09 and nxt['rt'] == register and nxt['rs'] == register:
                imm = nxt['imm'] - 0x10000 if nxt['imm'] & 0x8000 else nxt['imm']
                address = ((info['imm'] << 16) + imm) & 0xffffffff
                break
        if address is None or not (0x400000 <= address < 0x600000):
            continue
        for _, nxt in instructions[index + 1:index + 12]:
            if nxt['op'] == 0x1e and nxt['rs'] == register:  # lq from it
                found.append(address)
                break
    return sorted(set(found))


def uses_vu0_code(function):
    for _, info in wb.instructions(function['address'], function['size']):
        if info['op'] in (0x1e, 0x1f, 0x12, 0x36, 0x3e):  # lq sq COP2 lqc2 sqc2
            return True
    return False


def param_type(type_info):
    spelling = wb.type_name(type_info)
    return "void *" if spelling.strip() == "void" else spelling


def class_of(type_info):
    if not type_info:
        return None
    reference = type_info.get('type_reference') or {}
    name = reference.get('name')
    if not name:
        return None
    name = re.sub(r'\s+', '', name)
    if name.startswith(('class', 'struct', 'union')):
        return name
    if wb.class_members(name) is not None:
        return name
    return None


def method_class(sp):
    linkage = (sp or {}).get('linkage_name') or ''
    if '__' not in linkage:
        return None
    tail = linkage.split('__', 1)[1]
    match = re.match(r'(\d+)', tail)
    if not match:
        return None
    length = int(match.group(1))
    name = tail[len(match.group(1)):][:length]
    return name if re.fullmatch(r'(?:class|struct|union)[A-Za-z_]\w*', name) else None


def safe_member(member, width):
    if not member:
        return None
    declaration = (member.get('declaration') or '').strip()
    name = member.get('name') or ('m%x' % member['offset'])
    size = member.get('size') or width
    if not re.fullmatch(r'[A-Za-z_]\w*', name):
        return None
    # array declarations are easy: keep the size from the layout
    array = re.search(r'\[(\d+)\]', declaration)
    if array:
        count = int(array.group(1))
        base = declaration.split('[')[0].strip().rsplit(' ', 1)[0]
        if base in FUNDAMENTALS or base.endswith('*') or base.startswith(('class', 'struct', 'union')):
            return '%s %s[%d]' % (base, name, count), max(size, count * (
                4 if base.endswith('*') else 1))
    spelling = declaration.rsplit(' ', 1)[0].strip() if ' ' in declaration else declaration
    spelling = spelling.replace(' *', '*')
    pointer = '*' in spelling
    base = spelling.replace('*', '').strip()
    if pointer:
        return '%s *%s' % (base, name), 4
    if base in FUNDAMENTALS:
        return '%s %s' % (base, name), max(size or width, width)
    if base in ('void',):
        return 'void *%s' % name, 4
    return None


def member_expression(base, offset, width, class_name):
    members = wb.class_members(class_name) if class_name else None
    if members and offset in members:
        name = members[offset].get('name')
        if name and re.fullmatch(r'[A-Za-z_]\w*', name):
            return '%s->%s' % (base, name)
    spelling = {1: 'unsigned char', 2: 'unsigned short', 4: 'unsigned int',
                8: 'unsigned long long'}.get(width, 'unsigned int')
    return '*(%s *)((char *)%s + 0x%x)' % (spelling, base, offset)


def gather_views(function, sp):
    """Return {class: {offset: max access width}} for pointer arguments."""
    params = (sp or {}).get('formal_parameters') or []
    this_class = method_class(sp)
    base_map = {}
    if this_class:
        base_map[4] = ('this', this_class)
    for index, param in enumerate(params):
        class_name = class_of(param.get('type'))
        if class_name:
            base_map[4 + index] = ('param', index, class_name)
    views = defaultdict(dict)

    def note(register, offset, width):
        info = base_map.get(register)
        if not info:
            return
        class_name = info[-1]
        views[class_name][offset] = max(views[class_name].get(offset, 0), width)

    for pc, info in wb.instructions(function['address'], function['size']):
        op, fn = info['op'], info['fn']
        # move sN, aN / move sN, sM
        if op == 0 and fn in (0x21, 0x25, 0x2c, 0x2d):
            rs, rt, rd = info['rs'], info['rt'], info['rd']
            source = None
            if rs == 0 and rt in base_map:
                source = rt
            elif rt == 0 and rs in base_map:
                source = rs
            if source is not None:
                base_map[rd] = base_map[source]
                continue
        if op in (0x09, 0x19) and info['rt'] == info['rs'] and info['simm'] == 0:
            if info['rs'] in base_map:
                base_map[info['rt']] = base_map[info['rs']]
                continue
        if op in wb.MEMORY_OPS:
            if op in (0x28, 0x29, 0x2b, 0x3f, 0x1a):  # stores
                note(info['rs'], info['simm'], wb.LOAD_STORE.get(op, 4))
            else:
                if info['rs'] in base_map:
                    note(info['rs'], info['simm'], wb.LOAD_STORE.get(op, 4))
                # a load writes rt; it is no longer an argument base
                base_map.pop(info['rt'], None)
            continue
        # any other destination register clobbers a tracked base
        if op == 0:
            if fn not in (0x08, 0x0c, 0x0d, 0x10, 0x11, 0x12, 0x13, 0x18,
                          0x19, 0x1a, 0x1b, 0x2a, 0x2b, 0x2c, 0x2d):
                base_map.pop(info['rd'], None)
        elif op in (0x0f, 0x08, 0x09, 0x18, 0x19, 0x0c, 0x0d, 0x0e, 0x0a, 0x0b,
                    0x20, 0x21, 0x24, 0x25, 0x23, 0x27, 0x1b):
            base_map.pop(info['rt'], None)
        if op == 3:
            for register in (4, 5, 6, 7):
                base_map.pop(register, None)
    return views, this_class


def global_declarations(function, sp, forward):
    """Return (declarations, defsyms, name_by_address) for data references."""
    names = {}
    declarations = []
    defsyms = []
    for ref in wb.gp_references(function['address']):
        address = ref['target']
        name = wb.variable_name(address, (ref.get('variables') or [''])[0])
        name = wb.safe_name(name, 'DAT')
        if name in names.values():
            continue
        names[address] = name
        declarations.append(
            'extern int %s __attribute__((section(".sdata")));' % name)
        defsyms.append('%s=0x%x' % (name, address))
    for ref in wb.absolute_references(function['address']):
        address = ref['target']
        if address in names:
            continue
        name = wb.variable_name(address, (ref.get('variables') or [''])[0])
        name = wb.safe_name(name, 'DAT')
        if name in names.values():
            continue
        names[address] = name
        declarations.append(
            'extern int %s __attribute__((section(".data")));' % name)
        defsyms.append('%s=0x%x' % (name, address))
    # Address constants (lui + addiu/ori), including a pair split by a jal
    # delay slot, are usually the remaining string/table arguments.
    code_addresses = set(wb.inventory_index())
    instructions = wb.instructions(function['address'], function['size'])
    for index, (pc, info) in enumerate(instructions[:-1]):
        if info['op'] != 0x0f:
            continue
        for lookahead in range(1, min(4, len(instructions) - index)):
            nxt = instructions[index + lookahead][1]
            if nxt['op'] in (0x09, 0x18, 0x19, 0x0c, 0x0d, 0x0e) and nxt['rt'] == info['rt']:
                if nxt['op'] in (0x09, 0x18, 0x19):  # addiu/daddi/daddiu: signed low half
                    address = ((info['imm'] << 16) + nxt['simm']) & 0xffffffff
                else:  # andi/ori/xori: unsigned
                    address = ((info['imm'] << 16) | nxt['imm']) & 0xffffffff
                if not (0x400000 <= address < 0x600000):
                    break
                if address in code_addresses or address in names:
                    break
                name = wb.safe_name(wb.variable_name(address), 'DAT')
                if name in names.values():
                    break
                names[address] = name
                section = '.sdata' if abs(address - wb.DEFAULT_GP) <= 0x7fff else '.data'
                declarations.append(
                    'extern int %s __attribute__((section("%s")));' % (name, section))
                defsyms.append('%s=0x%x' % (name, address))
                break
    return declarations, defsyms, names


def call_inventory(function, forward, reserved):
    calls = []
    declared = {}
    defsyms = []
    for call in wb.direct_calls(function['address'], function['size']):
        target = call['target']
        if target in declared:
            row = dict(declared[target])
            row['site'] = call['site']
            calls.append(row)
            continue
        if target in VU0_LIBRARY:
            name = VU0_LIBRARY[target]
            ret, params = vu0_prototypes().get(name, ('void', []))
            row = {'site': call['site'], 'target': target, 'linkage': name,
                   'identifier': name, 'prototype': None, 'params': params,
                   'return': ret, 'signature': 'include/vu0.h', 'vu0': True}
            declared[target] = row
            calls.append(dict(row))
            defsyms.append('%s=0x%x' % (name, target))
            continue
        sp = wb.signature(target)
        linkage = (sp or {}).get('linkage_name') or wb.symbol_at(target)
        short = (sp or {}).get('name') or linkage
        identifier = wb.safe_name(short, 'FUN')
        if identifier in KEYWORDS or identifier in reserved:
            identifier = 'FUN_%08x' % target
        if identifier in reserved:
            identifier += '_%x' % target
        reserved.add(identifier)
        params = []
        for param in (sp or {}).get('formal_parameters') or []:
            spelling = param_type(param.get('type'))
            params.append(spelling)
            for match in re.finditer(r'((?:class|struct|union)[A-Za-z_]\w*)', spelling):
                forward.add(match.group(1))
        ret = wb.type_name((sp or {}).get('return_type')) if sp else 'void'
        if ret.strip() == '':
            ret = 'void'
        for match in re.finditer(r'((?:class|struct|union)[A-Za-z_]\w*)', ret):
            forward.add(match.group(1))
        proto = 'extern "C" %s %s(%s);' % (
            ret, identifier, ', '.join(params) if params else 'void')
        row = {
            'site': call['site'], 'target': target, 'linkage': linkage,
            'identifier': identifier, 'prototype': proto,
            'params': params, 'return': ret, 'signature': wb.signature_text(sp),
        }
        declared[target] = row
        calls.append(dict(row))
        defsyms.append('%s=0x%x' % (identifier, target))
    return calls, defsyms


def _numeric(expression):
    if expression is None:
        return None
    if re.fullmatch(r'-?(?:0x[0-9a-fA-F]+|\d+)', expression.strip()):
        return int(expression, 0)
    return None


def _combine(left, imm, operator):
    value = _numeric(left)
    if value is not None:
        return '0x%x' % ((value + imm) & 0xffffffff if operator == '+'
                         else (value | imm) & 0xffffffff)
    if operator == '+':
        return left if imm == 0 else '(%s + %d)' % (left, imm)
    return '(%s | 0x%x)' % (left, imm)


REGISTER_WORD = re.compile(
    r'\b(?:sp|fp|gp|ra|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01])\b')


def stack_expression(expression, frame, locals_by_offset):
    """Turn an sp-relative expression into a local, else hide raw registers."""
    if 'sp' in expression and re.fullmatch(r'[\s()+\-\dxa-fA-Fsp]*', expression):
        total = sum(int(number, 0) for number in
                    re.findall(r'-?\s*(?:0x[0-9a-fA-F]+|\d+)', expression.replace(' ', '')))
        displacement = total - frame
        local = locals_by_offset.get(displacement)
        if local:
            name, is_array = local
            return name if is_array else '&' + name
        return '0 /* sp+0x%x: no DWARF local */' % displacement
    if REGISTER_WORD.search(expression):
        return '0 /* %s */' % expression.replace('*/', '* /')
    return expression


def stack_frame(function):
    for _, info in wb.instructions(function['address'], min(function['size'], 64)):
        if info['op'] == 0x09 and info['rs'] == 29 and info['rt'] == 29:
            return info['simm']
    return 0


def trace_calls(function, calls, param_names, param_classes, this_class, global_names=None,
                locals_by_offset=None):
    """Attach a best-effort argument list to each direct call.

    The environment is snapshotted before every instruction, so a jal reads the
    state after its delay slot (the instruction that actually supplies a0-a3 in
    the retail code).  This is a scaffold aid, not a data-flow proof.
    """
    global_names = dict(global_names or {})
    locals_by_offset = locals_by_offset or {}
    frame = stack_frame(function)
    by_site = {call['site']: call for call in calls}
    expr_class = {}
    if this_class:
        expr_class['this'] = this_class
        env = {'a0': 'this'}
        for index, name in enumerate(param_names[:3]):
            env['a%d' % (index + 1)] = name
    else:
        env = {}
        for index, name in enumerate(param_names[:4]):
            env['a%d' % index] = name
    for index in range(4):
        env.setdefault('a%d' % index, '0')
    for index, (name, class_name) in enumerate(zip(param_names, param_classes)):
        if class_name:
            expr_class[name] = class_name
    reg_names = {4: 'a0', 5: 'a1', 6: 'a2', 7: 'a3'}
    snapshots = []
    clear_args_at = None
    instructions = wb.instructions(function['address'], function['size'])
    for pc, info in instructions:
        snapshots.append(dict(env))
        if clear_args_at == pc:
            for name in ('a0', 'a1', 'a2', 'a3'):
                env[name] = '0'
            clear_args_at = None
        op, fn = info['op'], info['fn']
        rt_name = wb_decode_reg(info['rt'])
        rs_name = wb_decode_reg(info['rs'])
        if rt_name == 'zero':
            rt_name = 'zero_dest'
        if rs_name == 'zero':
            rs_name = '0'
        if op == 0x0f:
            env[rt_name] = '0x%x' % (info['imm'] << 16)
            continue
        if op in (0x09, 0x18, 0x19):
            source = env.get(rs_name, rs_name)
            if info['rs'] == 0:
                env[rt_name] = '0x%x' % (info['imm'] << 16) if op == 0x18 else str(info['simm'])
            elif info['rt'] == info['rs']:
                env[rt_name] = _combine(source, info['simm'], '+')
            else:
                env[rt_name] = _combine(source, info['simm'], '+')
            continue
        if op in (0x0c, 0x0d, 0x0e):
            source = env.get(rs_name, rs_name)
            if info['rs'] == 0:
                env[rt_name] = '0x%x' % info['imm']
            else:
                env[rt_name] = _combine(source, info['imm'], '|')
            continue
        rd_name = wb_decode_reg(info['rd'])
        if op == 0 and fn in (0x21, 0x25, 0x2c, 0x2d):
            if info['rs'] == 0:
                env[rd_name] = env.get(rt_name, '0')
            elif info['rt'] == 0:
                env[rd_name] = env.get(rs_name, '0')
            else:
                left = env.get(rs_name, rs_name)
                right = env.get(rt_name, rt_name)
                env[rd_name] = ('(%s + %s)' % (left, right)
                                if right not in ('0', 'zero') else left)
            continue
        if op == 0 and fn == 0x00:
            # sll rd, rt, 0 is a move
            if info['sa'] == 0:
                env[rd_name] = env.get(rt_name, rt_name)
            continue
        if op in wb.MEMORY_OPS and op not in (0x28, 0x29, 0x2b, 0x3f, 0x1a):
            width = wb.LOAD_STORE.get(op, 4)
            if rs_name == 'gp':
                target = wb.DEFAULT_GP + info['simm']
                name = global_names.get(target)
                if name:
                    env[rt_name] = name
                else:
                    env[rt_name] = '*(unsigned int *)0x%x' % (target & 0xffffffff)
            else:
                base = env.get(rs_name, rs_name)
                if base in global_names.values():
                    spelling = {1: 'unsigned char', 2: 'unsigned short',
                                4: 'unsigned int',
                                8: 'unsigned long long'}.get(width, 'unsigned int')
                    env[rt_name] = '*(%s *)((char *)&%s + 0x%x)' % (
                        spelling, base, info['simm'])
                else:
                    member = member_expression(base, info['simm'], width,
                                               expr_class.get(base))
                    env[rt_name] = member
            continue
        if op == 3 or (op == 0 and fn == 9):
            # The delay slot still runs before the callee, so postpone the
            # argument-register clear until after it.
            for name in ('v0', 'v1', 't0', 't1', 't2', 't3', 't4', 't5',
                         't6', 't7', 't8', 't9', 'ra'):
                env[name] = '0'
            clear_args_at = pc + 8
            continue
    traced = {}
    for index, (pc, info) in enumerate(instructions):
        if pc not in by_site:
            continue
        call = by_site[pc]
        state = snapshots[index + 2] if index + 2 < len(snapshots) else snapshots[-1]
        args = []
        gpr = 0
        for spelling in call['params']:
            # EE EABI: float arguments go in $f12.., not in a0-a3.
            if spelling.strip() in ('float', 'double'):
                args.append('0.0f /* float arg */')
                continue
            if gpr >= 4:
                args.append('0 /* stack arg */')
                continue
            expression = state.get(reg_names[4 + gpr], '0')
            gpr += 1
            expression = stack_expression(expression, frame, locals_by_offset)
            # byte offsets from a typed pointer: keep them byte offsets
            expression = re.sub(r'^\((\w+) \+ (-?\d+)\)$', r'((char *)\1 + \2)', expression)
            value = _numeric(expression)
            if expression in global_names.values():
                expression = '&' + expression
            elif value is not None and value in global_names:
                expression = '&' + global_names[value]
            if expression.startswith('0 /*') or expression == '0':
                args.append(expression)
            elif '*' in spelling or spelling.strip() in ('short', 'unsigned short',
                                                         'char', 'unsigned char',
                                                         'signed char'):
                args.append('(%s)(%s)' % (spelling.replace(' *', '*').strip(), expression))
            else:
                args.append(expression)
        traced[pc] = args
    return traced


def wb_decode_reg(number):
    from diffclass import reg
    return reg(number)


def render_views(views, this_class, method_name, method_ret, method_params):
    forward = set()
    bodies = []
    for class_name in sorted(views):
        members = wb.class_members(class_name) or {}
        lines = []
        prefix = 'class' if class_name.startswith('class') else (
            'struct' if class_name.startswith('struct') else 'struct')
        lines.append('%s %s {' % (prefix, class_name))
        lines.append('public:')
        cursor = 0
        for offset in sorted(views[class_name]):
            width = views[class_name][offset]
            if offset > cursor:
                lines.append('    unsigned char _pad_%x[%d];' % (cursor, offset - cursor))
            rendered = safe_member(members.get(offset), width)
            if rendered:
                declaration, size = rendered
                for match in re.finditer(r'((?:class|struct|union)[A-Za-z_]\w*)\s*\*', declaration):
                    forward.add(match.group(1))
            else:
                declaration, size = 'unsigned char m%x[%d]' % (offset, max(width, 1)), max(width, 1)
            lines.append('    %s; // +0x%x' % (declaration, offset))
            cursor = max(cursor, offset + size)
        if class_name == this_class and method_name:
            params = ', '.join(method_params) if method_params else 'void'
            lines.append('    %s %s(%s);' % (method_ret, method_name, params))
        lines.append('};')
        bodies.append('\n'.join(lines))
    return forward, bodies


def register_command(function, source_rel, config):
    parts = ['python decomp/tools/register_function.py',
             '--address', wb.hexaddr(function['address']),
             '--size', str(function['size']),
             '--symbol', function['symbol'],
             '--source', source_rel,
             '--opt', config.get('opt', '-O3')]
    compiler = Path(config.get('compiler', ''))
    if compiler.name:
        parts += ['--compiler', compiler.parent.name]
    for flag in config.get('flags') or ():
        parts.append('--flag=' + flag)
    for definition in config.get('defsyms') or ():
        parts.append('--defsym ' + definition)
    if config.get('gp'):
        parts += ['--gp', str(config['gp'])]
    if config.get('rodata'):
        parts += ['--rodata', str(config['rodata'])]
    if config.get('sdata'):
        parts += ['--sdata', str(config['sdata'])]
    if config.get('data'):
        parts += ['--data', str(config['data'])]
    return ' '.join(parts)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('function', help='retail address or DWARF name fragment')
    parser.add_argument('--out', type=Path, default=None,
                        help='output directory (default decomp/build/scaffold/<addr>_<name>)')
    parser.add_argument('--like', help='copy build config from this manifest address')
    parser.add_argument('--defsym', action='append', default=[],
                        help='extra NAME=0xADDR definition')
    parser.add_argument('--no-build-script', action='store_true')
    args = parser.parse_args(argv)

    function = wb.resolve(args.function)
    address = function['address']
    sp = wb.signature(address, include_locals=True)
    views, this_class = gather_views(function, sp)
    method = method_class(sp)
    method_name = (sp or {}).get('name') if method else None
    params = (sp or {}).get('formal_parameters') or []
    if method and params and (params[0].get('name') == 'this'
                              or class_of(params[0].get('type')) == method):
        params = params[1:]
    param_names = [wb.identifier(param.get('name'), 'arg%d' % index)
                   for index, param in enumerate(params)]
    param_types = [param_type(param.get('type')) for param in params]

    reserved = set(param_names) | {function['name'], function['symbol'],
                                   method_name or ''}
    forward = set()
    call_rows, call_defsyms = call_inventory(function, forward, reserved)
    data_decls, data_defsyms, data_names = global_declarations(function, sp, forward)
    param_classes = [class_of(param.get('type')) for param in params]
    gpr_params = [(name, cls) for name, cls, spelling in
                  zip(param_names, param_classes, param_types)
                  if spelling.strip() not in ('float', 'double')]
    locals_by_offset = {}
    for local in (sp or {}).get('local_variables') or []:
        location = local.get('location') or {}
        name = wb.identifier(local.get('name'), None)
        if name and location.get('kind') == 'register-relative'                 and location.get('register') == 29:
            locals_by_offset[location.get('displacement', 0)] = (
                name, array_shape(local.get('type')) is not None)
    traced = trace_calls(function, call_rows, [n for n, _ in gpr_params],
                         [c for _, c in gpr_params], this_class, data_names,
                         locals_by_offset)

    config = wb.default_config(args.like) if args.like else wb.default_config()
    config['defsyms'] = list(data_defsyms) + list(call_defsyms) + list(args.defsym)
    if config.get('gp') is None and data_defsyms:
        config['gp'] = wb.hexaddr(wb.DEFAULT_GP)
    initializers = initializer_hints(function)
    if initializers and not config.get('data'):
        # Several local initializers are laid out one after another in
        # .data, so pinning the first places the rest.
        config['data'] = wb.hexaddr(initializers[0])
    uses = set()
    if uses_vu0_code(function) or any(call.get('vu0') for call in call_rows):
        uses.add('vu0')
    local_lines = []
    for local in (sp or {}).get('local_variables') or []:
        declaration = local_declaration(local, uses)
        location = local.get('location') or {}
        where = ''
        if location.get('kind') == 'register-relative' and location.get('register') == 29:
            where = ' // sp+0x%x' % location.get('displacement', 0)
        elif location.get('kind'):
            where = ' // %s %s' % (location['kind'], location.get('register', ''))
        if declaration:
            local_lines.append('    ' + declaration + where.rstrip())
        else:
            local_lines.append('    // %s: type not recovered%s' % (
                local.get('name') or '?', where))

    # class names used in the signature/prototypes get forward declarations
    for spelling in param_types:
        for match in re.finditer(r'((?:class|struct|union)[A-Za-z_]\w*)', spelling):
            forward.add(match.group(1))
    if method:
        forward.add(method)
        # Define the class even when no member is touched, so the
        # out-of-line member definition compiles.
        views.setdefault(method, {})
    forward = {name for name in forward
               if name not in views and re.fullmatch(r'(?:class|struct|union)[A-Za-z_]\w*', name)}

    ret = wb.type_name((sp or {}).get('return_type')) if sp else 'void'
    if not ret.strip():
        ret = 'void'
    signature_params = ', '.join('%s %s' % (spelling, name)
                                 for spelling, name in zip(param_types, param_names))
    if not signature_params:
        signature_params = 'void'
    definition_name = (method + '::' + method_name) if method else (
        (sp or {}).get('name') or function['name'])

    method_ret, method_params = ret, []
    if method:
        method_params = ['%s %s' % (spelling, name)
                         for spelling, name in zip(param_types, param_names)]
        method_ret = ret

    extra_forward, class_bodies = render_views(
        views, method, method_name, method_ret, method_params)

    lines = []
    lines.append('// Scaffold for %s at %s, %d bytes.' % (
        function['name'], wb.hexaddr(address), function['size']))
    lines.append('// Generated by decomp/tools/scaffold.py from DWARF and retail code.')
    lines.append('// The body is a starting point, not a verified decompilation.')
    lines.append('')
    lines.append('#ifndef RECOVERED_%s_CPP' % wb.safe_name(function['name']).upper())
    lines.append('#define RECOVERED_%s_CPP' % wb.safe_name(function['name']).upper())
    lines.append('')
    if 'vu0' in uses:
        lines.append('#include "include/vu0.h"')
        lines.append('')
    for name in sorted(forward | extra_forward):
        lines.append('%s %s;' % ('class' if name.startswith('class') else 'struct', name))
    if forward or extra_forward:
        lines.append('')
    lines.extend(class_bodies)
    if class_bodies:
        lines.append('')
    if data_decls:
        lines.extend(data_decls)
        lines.append('')
    emitted_prototypes = set()
    for call in call_rows:
        if call['prototype'] is None or call['prototype'] in emitted_prototypes:
            continue
        emitted_prototypes.add(call['prototype'])
        lines.append(call['prototype'])
    if call_rows:
        lines.append('')
    lines.append('%s %s(%s)' % (ret, definition_name, signature_params))
    lines.append('{')
    lines.extend(local_lines)
    if local_lines:
        lines.append('')
    if initializers:
        lines.append('    // Local initializer(s) copied from .data at %s: give the '
                     'aggregate an initializer; build with --data %s.' % (
                         ', '.join(wb.hexaddr(a) for a in initializers),
                         wb.hexaddr(initializers[0])))
    lines.append('    // TODO: recover control flow, stores and branch structure.')
    for call in call_rows:
        call_args = traced.get(call['site'], [])
        # discard trailing unknown/zero arguments beyond the declared arity
        if not call['params']:
            call_args = []
        while len(call_args) < len(call['params']):
            call_args.append('0')
        rendered = ', '.join(call_args) if call_args else ''
        lines.append('    %s(%s); // jal %s' % (
            call['identifier'], rendered, wb.hexaddr(call['target'])))
    if ret.strip() == 'void':
        lines.append('    return;')
    else:
        lines.append('    return 0;')
    lines.append('}')
    lines.append('')
    lines.append('#endif')
    text = '\n'.join(lines) + '\n'

    out = Path(args.out) if args.out else (
        wb.SCAFFOLD / ('%x_%s' % (address, wb.safe_name(function['name']))))
    out.mkdir(parents=True, exist_ok=True)
    stem = wb.safe_name(function['name'])
    source = out / (stem + '.cpp')
    source.write_text(text, encoding='utf-8')
    (out / 'disassembly.txt').write_text(
        '\n'.join(wb.listing(address, function['size'])) + '\n', encoding='utf-8')

    try:
        source_rel = source.resolve().relative_to(wb.DECOMP.resolve()).as_posix()
    except ValueError:
        import os
        if source.resolve().drive.lower() != wb.DECOMP.resolve().drive.lower():
            source_rel = source.resolve().as_posix()
        else:
            source_rel = os.path.relpath(source.resolve(), wb.DECOMP.resolve()).replace('\\', '/')
    (out / 'register.txt').write_text(
        register_command(function, source_rel, config) + '\n', encoding='utf-8')

    if not args.no_build_script:
        script = out / 'build.py'
        script.write_text(build_script(function, source, config), encoding='utf-8')

    summary = []
    summary.append('# %s (%s, %d bytes)' % (
        function['name'], wb.hexaddr(address), function['size']))
    summary.append('')
    summary.append('- DWARF: %s' % (sp.get('linkage_name') if sp else '(none)'))
    summary.append('- signature: `%s %s(%s)`' % (ret, definition_name, signature_params))
    summary.append('- source: `%s`' % source)
    summary.append('- build: `python %s`' % (out / 'build.py'))
    summary.append('')
    if sp and sp.get('local_variables'):
        summary.append('## DWARF locals')
        summary.append('')
        for local in sp['local_variables']:
            summary.append('- `%s %s`' % (wb.type_name(local.get('type')),
                                           local.get('name') or '?'))
        summary.append('')
    summary.append('## Direct calls')
    summary.append('')
    if call_rows:
        summary.append(wb.table(
            ['site', 'target', 'name', 'prototype'],
            [[wb.hexaddr(call['site']), wb.hexaddr(call['target']),
              call['identifier'], call['prototype']] for call in call_rows]))
    else:
        summary.append('(none)')
    summary.append('')
    summary.append('## Data references')
    summary.append('')
    if data_defsyms:
        summary.append('```')
        summary.extend(data_defsyms)
        summary.append('```')
    else:
        summary.append('(none)')
    summary.append('')
    summary.append('## Build definitions')
    summary.append('')
    summary.append('```')
    summary.extend(config['defsyms'])
    summary.append('```')
    summary.append('')
    summary.append('## Next steps')
    summary.append('')
    summary.append('1. Fill in the body from `disassembly.txt`; keep the emitted '
                   'signature and class offsets.')
    summary.append('2. Run `python %s` after every edit.' % (out / 'build.py'))
    summary.append('3. Use `diffclass.py` on the candidate ELF when the diff is small.')
    summary.append('4. Close out with `finalize.py` once the diff is zero.')
    (out / 'README.md').write_text('\n'.join(summary) + '\n', encoding='utf-8')

    print('scaffold:', out)
    print('  source :', source)
    print('  build  :', out / 'build.py')
    print('  calls  :', len(call_rows), 'data refs:', len(data_defsyms))
    print('  defsyms:', len(config['defsyms']))
    if initializers:
        print('  data   :', config['data'], '(local initializer in .data)')
    if 'vu0' in uses:
        print('  vu0    : includes include/vu0.h')
    if sp:
        print('  dwarf  :', wb.signature_text(sp))
    return 0


def build_script(function, source, config):
    compiler = Path(config['compiler'])
    try:
        compiler_rel = compiler.relative_to(wb.DECOMP).as_posix()
    except ValueError:
        compiler_rel = str(compiler)
    lines = [
        '#!/usr/bin/env python3',
        '"""Build and compare the scaffold for %s."""' % function['name'],
        'import sys',
        'from pathlib import Path',
        '',
        'HERE = Path(__file__).resolve().parent',
        'DECOMP = HERE.parents[2]',
        'sys.path.insert(0, str(DECOMP / "tools"))',
        'import workbench as wb',
        '',
        'SOURCE = HERE / %r' % source.name,
        'CONFIG = {',
        '    "compiler": str(DECOMP / %r),' % compiler_rel,
        '    "opt": %r,' % config.get('opt', '-O3'),
        '    "flags": %r,' % list(config.get('flags') or ()),
        '    "defsyms": %r,' % list(config.get('defsyms') or ()),
        '    "gp": %r,' % config.get('gp'),
        '    "rodata": %r,' % config.get('rodata'),
        '    "sdata": %r,' % config.get('sdata'),
        '    "data": %r,' % config.get('data'),
        '}',
        '',
        'function = wb.resolve(%r)' % wb.hexaddr(function['address']),
        'result = wb.build_score(SOURCE, function, CONFIG,',
        '                        work=HERE / "build")',
        'print(wb.score_text(result))',
        'if result.get("error"):',
        '    raise SystemExit(2)',
        'for row in result["mismatches"][:40]:',
        '    print("  %08x retail %08x %-32s build %08x %s" % (',
        '        row["address"], row["expected"],',
        '        wb.instruction_text(row["expected"]), row["actual"],',
        '        wb.instruction_text(row["actual"])))',
        'raise SystemExit(0 if result["ok"] else 1)',
        '',
    ]
    return '\n'.join(lines)


if __name__ == '__main__':
    raise SystemExit(main())
