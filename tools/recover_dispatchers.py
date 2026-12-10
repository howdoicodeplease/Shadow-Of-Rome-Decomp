"""Recover small indirect-tail dispatchers as C by template.

A large family of retail functions ends in `jr v0` after loading a function
pointer from a table.  Two shapes cover most of the 24-32 byte entries:

  self-indexed:  lbu v1,K(a0); <table>; sll; addu; lw v0; jr v0
  argument:      sll v1,a2,2;  <table>; addu; lw v0; jr v0

`<table>` is either an absolute `lui/addiu` pair or `addiu v0,gp,offset`.
This tool extracts K and the table address, emits the matching C, compiles and
links it with the retail ABI, and registers every function that matches.

    python decomp/tools/recover_dispatchers.py [--dry-run] [--limit N]
"""

import argparse
import json
import subprocess
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

from match import Elf  # noqa: E402
import tail_classify  # noqa: E402
from build_function import build as BUILD  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
RETAIL = DECOMP / 'build' / 'retail-functions.json'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
SRC = DECOMP / 'src' / 'c_dispatch'
COMPILER = '../build/toolchains/3.0b38-030307/mwccps2.exe'
LINKER = '../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe'
GP = 0x4b8a70


def signed16(value):
    return value - 0x10000 if value & 0x8000 else value


def decode_shape(words):
    """Return (kind, index_or_offset, table_address, gp) or None."""
    if len(words) < 6:
        return None
    if words[-1] != 0 or (words[-2] >> 26) != 0 or (words[-2] & 0x3f) != 8:
        return None
    if (words[-3] & 0xffff0000) != 0x8c420000:  # lw v0,0(v0)
        return None
    # sll v1,<src>,2 immediately before the load or before the table materialization
    index_source = None
    for word in words[:-3]:
        if (word & 0xfc000000) == 0 and (word & 0x3f) == 0 and \
                ((word >> 11) & 31) == 3 and ((word >> 6) & 31) == 2:
            index_source = (word >> 16) & 31
            break
    if index_source is None:
        return None
    # table materialization
    table = None
    gp = False
    for i, word in enumerate(words[:-3]):
        if (word & 0xffff0000) == 0x3c020000:  # lui v0,HI
            hi = word & 0xffff
            for nxt in words[i + 1:i + 4]:
                if (nxt & 0xffff0000) == 0x24420000:  # addiu v0,v0,LO
                    table = (hi << 16) + signed16(nxt & 0xffff)
                    break
            break
        if (word & 0xffff0000) == 0x27820000:  # addiu v0,gp,OFF
            table = GP + signed16(word & 0xffff)
            gp = True
            break
    if table is None:
        return None
    if index_source == 3:  # v1: self-indexed through lbu
        offset = None
        for word in words:
            if (word & 0xffff0000) == 0x90830000:  # lbu v1,K(a0)
                offset = word & 0xffff
                break
        if offset is None:
            return None
        return 'self', offset, table, gp
    if index_source == 6:  # a2: third argument
        return 'arg', None, table, gp
    return None


def decode_offset_shape(words):
    """Recognise `table[(unsigned short)(state_byte - base)]`."""
    if len(words) < 8:
        return None
    if words[-1] != 0 or (words[-2] >> 26) != 0 or (words[-2] & 0x3f) != 8:
        return None
    if (words[-3] & 0xffff0000) != 0x8c420000:
        return None
    offset = None
    base = None
    table = None
    gp = False
    for i, word in enumerate(words):
        if (word & 0xffff0000) == 0x90830000:
            offset = word & 0xffff
        elif (word & 0xffff0000) == 0x24630000:      # addiu v1,v1,-base
            base = signed16(word & 0xffff)
        elif word == 0x3063ffff:                      # andi v1,v1,0xffff
            pass
        elif (word & 0xffff0000) == 0x3c020000:
            hi = word & 0xffff
            for nxt in words[i + 1:i + 4]:
                if (nxt & 0xffff0000) == 0x24420000:
                    table = (hi << 16) + signed16(nxt & 0xffff)
                    break
        elif (word & 0xffff0000) == 0x27820000:
            table = GP + signed16(word & 0xffff)
            gp = True
    if offset is None or base is None or table is None:
        return None
    return offset, base, table, gp


def offset_source(address, shape):
    offset, base, _table, gp = shape
    symbol = 'func_%x' % address
    attribute = ' __attribute__((section(".sdata")))' if gp else ''
    return symbol, (
        'typedef void (*FN)(void *);\n\n'
        'extern FN table[]%s;\n\n'
        'extern "C" void %s(void *self)\n'
        '{\n'
        '    unsigned char index = *(unsigned char *)((char *)self + %d);\n'
        '    table[(unsigned short)(index - %d)](self);\n'
        '}\n' % (attribute, symbol, offset, -base))


def decode_wrapper(words):
    """Recognise a dispatcher that stores a small state block first."""
    if len(words) < 9:
        return None
    if words[-1] != 0 or (words[-2] >> 26) != 0 or (words[-2] & 0x3f) != 8:
        return None
    if (words[-3] & 0xffff0000) != 0x8c420000:
        return None
    index_offset = None
    table = None
    gp = False
    stores = []
    values = {}
    for i, word in enumerate(words):
        if (word & 0xffff0000) == 0x90830000:      # lbu v1,K(a0)
            index_offset = word & 0xffff
        elif (word & 0xffff0000) == 0x3c020000:    # lui v0,HI
            hi = word & 0xffff
            for nxt in words[i + 1:i + 4]:
                if (nxt & 0xffff0000) == 0x24420000:
                    table = (hi << 16) + signed16(nxt & 0xffff)
                    break
        elif (word & 0xffff0000) == 0x27820000:    # addiu v0,gp,OFF
            table = GP + signed16(word & 0xffff)
            gp = True
        elif (word & 0xffff0000) == 0x24020000:    # addiu v0,zero,imm
            values[2] = word & 0xffff
        elif (word & 0xffff0000) == 0x24030000:    # addiu v1,zero,imm
            values[3] = word & 0xffff
        elif (word & 0xfc000000) == 0xa0000000 and \
                ((word >> 21) & 31) == 4:           # sb rs,off(a0)
            register = (word >> 16) & 31
            stores.append((word & 0xffff, 0 if register == 0 else values.get(register)))
    if index_offset is None or table is None or not stores:
        return None
    if any(value is None for _off, value in stores):
        return None
    return stores, index_offset, table, gp


def wrapper_source(address, shape):
    stores, index_offset, _table, gp = shape
    symbol = 'func_%x' % address
    attribute = ' __attribute__((section(".sdata")))' if gp else ''
    lines = ['typedef void (*FN)(void *);', '',
             'extern FN table[]%s;' % attribute, '',
             'extern "C" void %s(void *self)' % symbol, '{']
    for offset, value in stores:
        lines.append('    *(unsigned char *)((char *)self + %d) = %d;' % (offset, value))
    lines.append('    table[*(unsigned char *)((char *)self + %d)](self);' % index_offset)
    lines += ['}', '']
    return symbol, '\n'.join(lines)


def source_for(address, shape):
    kind, offset, table, gp = shape
    symbol = 'func_%x' % address
    attribute = ' __attribute__((section(".sdata")))' if gp else ''
    if kind == 'self':
        body = ('typedef void (*FN)(void *);\n\n'
                'extern FN table[]%s;\n\n'
                'extern "C" void %s(void *self)\n'
                '{\n'
                '    table[*(unsigned char *)((char *)self + %d)](self);\n'
                '}\n' % (attribute, symbol, offset))
    else:
        body = ('typedef void (*FN)(void *, int);\n\n'
                'extern FN table[]%s;\n\n'
                'extern "C" void %s(void *a0, int a1, int index)\n'
                '{\n'
                '    table[index](a0, a1);\n'
                '}\n' % (attribute, symbol))
    return symbol, body


def command_for(address, symbol, table, gp):
    command = [
        'python', '-B', '../tools/build_function.py',
        COMPILER, LINKER, '{source}', '{output}',
        '--address', '0x%x' % address, '--entry', symbol,
        '--opt=-O3', '--flag=-Cpp_exceptions=off',
    ]
    if not gp:
        command += ['--flag=-sdatathreshold=0']
    command += ['--defsym', 'table=0x%x' % table]
    if gp:
        command += ['--gp', '0x%x' % GP]
    return command


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--limit', type=int, default=0)
    args = parser.parse_args(argv)
    elf = Elf(str(ELF_PATH))
    retail = json.loads(RETAIL.read_text(encoding='utf-8'))['functions']
    manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
    known = {int(entry['address'], 16) for entry in manifest['functions']}
    SRC.mkdir(parents=True, exist_ok=True)
    added = 0
    tried = 0
    with tempfile.TemporaryDirectory(prefix='dispatch-') as folder:
        work = Path(folder)
        for entry in sorted(retail, key=lambda e: int(e['address'], 16)):
            address = int(entry['address'], 16)
            size = int(entry['size'])
            if address in known or size > 52:
                continue
            blocked, kind, _detail = tail_classify.classify(
                address, size, tail_classify.words_of(elf, address, size))
            if not blocked or kind != 'indirect-tail':
                continue
            words = tail_classify.words_of(elf, address, size)
            candidates = []
            shape = decode_shape(words)
            if shape is not None:
                candidates.append((source_for(address, shape),
                                   shape[2], shape[3], shape[0], shape[1]))
            offset_shape = decode_offset_shape(words)
            if offset_shape is not None:
                candidates.append((offset_source(address, offset_shape),
                                   offset_shape[2], offset_shape[3], 'offset',
                                   offset_shape[1]))
            wrapper = decode_wrapper(words)
            if wrapper is not None:
                candidates.append((wrapper_source(address, wrapper),
                                   wrapper[2], wrapper[3], 'wrapper', wrapper[1]))
            if not candidates:
                continue
            tried += 1
            for (symbol, body), table, gp, label, detail in candidates:
                source = SRC / ('%x.cpp' % address)
                source.write_text(body, encoding='utf-8')
                command = command_for(address, symbol, table, gp)
                output = work / ('%x.elf' % address)
                arguments = [item.replace(
                    '{source}', '../src/c_dispatch/%x.cpp' % address).replace(
                    '{output}', str(output)) for item in command]
                run = subprocess.run(arguments, cwd=DECOMP / 'config',
                                     capture_output=True, text=True)
                if run.returncode:
                    continue
                try:
                    actual = Elf(str(output)).code(address, size)
                except (ValueError, OSError):
                    continue
                if actual != elf.code(address, size):
                    continue
                print('verified %#x %s index=%s table=%#x gp=%s' % (
                    address, label, detail, table, gp))
                if args.dry_run:
                    break
                manifest['functions'].append({
                    'address': '0x%x' % address,
                    'size': size,
                    'symbol': symbol,
                    'store_offsets': [],
                    'variants': [{
                        'source': '../src/c_dispatch/%x.cpp' % address,
                        'command': command,
                        'inputs': [
                            '../tools/build_function.py', COMPILER,
                            '../build/toolchains/3.0b38-030307/LMGR326B.DLL',
                            LINKER,
                            '../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll',
                            '../build/toolchains/ps2dev/ee/bin/libzstd.dll',
                            '../src/c_dispatch/%x.cpp' % address,
                        ],
                    }],
                    'handwritten': True,
                })
                known.add(address)
                added += 1
                break
            if args.limit and added >= args.limit:
                break
    if not args.dry_run and added:
        manifest['functions'].sort(key=lambda e: int(e['address'], 16))
        MANIFEST.write_text(json.dumps(manifest, indent=1) + '\n', encoding='utf-8')
    print('tried %d, added %d' % (tried, added))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
