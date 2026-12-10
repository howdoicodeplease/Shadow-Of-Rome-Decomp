"""Recover small direct-tail thunks as C.

Retail has a family of short functions whose body sets up a few argument
registers and ends in `j target`.  They are ordinary C wrappers, and with
`-Cpp_exceptions=off` the compiler emits the jump.  This tool decodes the
register setup, emits a C wrapper with eight register arguments, compiles and
links it with the retail ABI, and registers only byte-identical results.

    python decomp/tools/recover_thunks.py [--dry-run] [--max-size 24]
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

ELF_PATH = DECOMP.parent / 'SLES_529.50'
RETAIL = DECOMP / 'build' / 'retail-functions.json'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
SRC = DECOMP / 'src' / 'c_thunk'
COMPILER = '../build/toolchains/3.0b38-030307/mwccps2.exe'
LINKER = '../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe'

PARAMS = {4: 'a0', 5: 'a1', 6: 'a2', 7: 'a3',
          8: 't0', 9: 't1', 10: 't2', 11: 't3'}
ARG_REGS = [4, 5, 6, 7, 8, 9, 10, 11]


def signed16(value):
    return value - 0x10000 if value & 0x8000 else value


class Expr:
    def __init__(self, text, kind='int'):
        self.text = text
        self.kind = kind


def decode(words):
    """Return (target, expressions, data_addresses, statements) or None."""
    if len(words) < 2:
        return None
    jump_index = None
    for index in range(len(words) - 1, -1, -1):
        if (words[index] >> 26) == 2:
            jump_index = index
            break
    if jump_index is None:
        return None
    target = ((jump_index * 4 + 4) & 0xf0000000) | ((words[jump_index] & 0x3ffffff) << 2)
    exprs = {reg: Expr(name) for reg, name in PARAMS.items()}
    hi = {}
    addresses = set()
    statements = []
    for word in words[:jump_index + 2]:
        opcode = word >> 26
        rs = (word >> 21) & 31
        rt = (word >> 16) & 31
        rd = (word >> 11) & 31
        imm = signed16(word & 0xffff)
        if opcode == 0x0f:  # lui
            hi[rt] = word & 0xffff
            exprs[rt] = Expr(str(word & 0xffff), 'hi')
        elif opcode == 0x09:  # addiu
            if rs == 0:
                exprs[rt] = Expr(str(imm))
            elif rt in hi and rs == rt:
                value = (hi[rt] << 16) + imm
                addresses.add(value)
                exprs[rt] = Expr('%x' % value, 'addr')
            elif rs in exprs:
                exprs[rt] = Expr('(int)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode == 0x0d:  # ori
            if rt in hi and rs == rt:
                value = (hi[rt] << 16) | (word & 0xffff)
                addresses.add(value)
                exprs[rt] = Expr('%x' % value, 'addr')
            elif rs in exprs and rt in exprs:
                exprs[rt] = Expr('(%s | %d)' % (exprs[rs].text, word & 0xffff))
        elif opcode == 0x23:  # lw
            if rs not in exprs:
                return None
            exprs[rt] = Expr('*(int *)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode == 0x20:  # lb
            if rs not in exprs:
                return None
            exprs[rt] = Expr('*(signed char *)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode == 0x21:  # lh
            if rs not in exprs:
                return None
            exprs[rt] = Expr('*(short *)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode == 0x24:  # lbu
            if rs not in exprs:
                return None
            exprs[rt] = Expr('*(unsigned char *)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode == 0x25:  # lhu
            if rs not in exprs:
                return None
            exprs[rt] = Expr('*(unsigned short *)((char *)%s + %d)' % (exprs[rs].text, imm))
        elif opcode in (0x28, 0x29, 0x2b):  # sb / sh / sw
            if rs not in exprs:
                return None
            value = '0' if rt == 0 else (exprs[rt].text if rt in exprs else None)
            if value is None:
                return None
            cast = {0x28: 'unsigned char', 0x29: 'short', 0x2b: 'int'}[opcode]
            statements.append('*(%s *)((char *)%s + %d) = (%s)%s;' % (
                cast, exprs[rs].text, imm, cast, value))
        elif opcode == 0 and (word & 0x3f) == 0x21:  # addu
            if rt == 0 and rs == 0:
                exprs[rd] = Expr('0')
            elif rt == 0 and rs in exprs:
                exprs[rd] = exprs[rs]
            elif rs == 0 and rt in exprs:
                exprs[rd] = exprs[rt]
            elif rs in exprs and rt in exprs:
                exprs[rd] = Expr('(%s + %s)' % (exprs[rs].text, exprs[rt].text))
        elif opcode == 0 and (word & 0x3f) == 0x23:  # subu
            if rs in exprs and rt in exprs:
                exprs[rd] = Expr('(%s - %s)' % (exprs[rs].text, exprs[rt].text))
        elif opcode == 0 and (word & 0x3f) == 0x2d:  # daddu / move
            if rt == 0 and rs == 0:
                exprs[rd] = Expr('0')
            elif rt == 0 and rs in exprs:
                exprs[rd] = exprs[rs]
            elif rs == 0 and rt in exprs:
                exprs[rd] = exprs[rt]
        elif opcode == 0 and (word & 0x3f) == 0x04:  # sllv
            if rs in exprs and rt in exprs:
                exprs[rd] = Expr('(%s << %s)' % (exprs[rt].text, exprs[rs].text))
        elif opcode == 0 and (word & 0x3f) == 0:  # sll
            if rt in exprs:
                exprs[rd] = Expr('(%s << %d)' % (exprs[rt].text, (word >> 6) & 31))
        elif opcode == 0 and (word & 0x3f) == 0x02:  # srl
            if rt in exprs:
                exprs[rd] = Expr('((unsigned int)%s >> %d)' % (exprs[rt].text, (word >> 6) & 31))
        elif opcode == 0 and (word & 0x3f) == 0x03:  # sra
            if rt in exprs:
                exprs[rd] = Expr('(%s >> %d)' % (exprs[rt].text, (word >> 6) & 31))
    return target, exprs, addresses, statements


def source_for(address, target, exprs, addresses, statements):
    symbol = 'func_%x' % address
    lines = []
    for index in sorted(addresses):
        lines.append('extern unsigned char DAT_%x;' % index)
    if lines:
        lines.append('')
    lines.append('extern "C" int FUN_%x(int, int, int, int, int, int, int, int);' % target)
    lines.append('')
    lines.append('extern "C" int %s(int a0, int a1, int a2, int a3,' % symbol)
    lines.append('                      int t0, int t1, int t2, int t3)')
    lines.append('{')
    args = []
    for reg in ARG_REGS:
        value = exprs.get(reg)
        if value is None:
            args.append(PARAMS[reg])
        elif value.kind == 'addr':
            args.append('(int)(void *)&DAT_%s' % value.text)
        elif value.kind == 'hi':
            args.append('0')
        else:
            args.append(value.text)
    for statement in statements:
        lines.append('    ' + statement)
    lines.append('    return FUN_%x(%s);' % (target, ', '.join(args)))
    lines.append('}')
    lines.append('')
    return symbol, '\n'.join(lines), sorted(addresses)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--max-size', type=int, default=40)
    parser.add_argument('--limit', type=int, default=0)
    args = parser.parse_args(argv)
    elf = Elf(str(ELF_PATH))
    retail = json.loads(RETAIL.read_text(encoding='utf-8'))['functions']
    manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
    known = {int(entry['address'], 16) for entry in manifest['functions']}
    SRC.mkdir(parents=True, exist_ok=True)
    added = 0
    tried = 0
    with tempfile.TemporaryDirectory(prefix='thunk-') as folder:
        work = Path(folder)
        for entry in sorted(retail, key=lambda e: int(e['address'], 16)):
            address = int(entry['address'], 16)
            size = int(entry['size'])
            if address in known or size > args.max_size:
                continue
            units = entry.get('compilation_units') or []
            producer = units[0].get('producer', '') if units else ''
            if 'Assembler' in producer:
                continue
            words = tail_classify.words_of(elf, address, size)
            decoded = decode(words)
            if decoded is None:
                continue
            target, exprs, addresses, statements = decoded
            symbol, body, ordered = source_for(address, target, exprs, addresses,
                                               statements)
            source = SRC / ('%x.cpp' % address)
            source.write_text(body, encoding='utf-8')
            command = [
                'python', '-B', '../tools/build_function.py', COMPILER, LINKER,
                '{source}', '{output}', '--address', '0x%x' % address,
                '--entry', symbol, '--opt=-O3',
                '--flag=-Cpp_exceptions=off', '--flag=-sdatathreshold=0',
                '--defsym', 'FUN_%x=0x%x' % (target, target),
            ]
            for index in ordered:
                command += ['--defsym', 'DAT_%x=0x%x' % (index, index)]
            output = work / ('%x.elf' % address)
            arguments = [item.replace('{source}', '../src/c_thunk/%x.cpp' % address)
                         .replace('{output}', str(output)) for item in command]
            run = subprocess.run(arguments, cwd=DECOMP / 'config',
                                 capture_output=True, text=True)
            if run.returncode:
                continue
            tried += 1
            try:
                actual = Elf(str(output)).code(address, size)
            except (ValueError, OSError):
                continue
            if actual != elf.code(address, size):
                continue
            print('verified %#x -> %#x' % (address, target))
            if args.dry_run:
                continue
            inputs = [
                '../tools/build_function.py', COMPILER,
                '../build/toolchains/3.0b38-030307/LMGR326B.DLL', LINKER,
                '../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll',
                '../build/toolchains/ps2dev/ee/bin/libzstd.dll',
                '../src/c_thunk/%x.cpp' % address,
            ]
            manifest['functions'].append({
                'address': '0x%x' % address,
                'size': size,
                'symbol': symbol,
                'store_offsets': [],
                'variants': [{
                    'source': '../src/c_thunk/%x.cpp' % address,
                    'command': command,
                    'inputs': inputs,
                }],
                'handwritten': True,
            })
            known.add(address)
            added += 1
            if args.limit and added >= args.limit:
                break
    if not args.dry_run and added:
        manifest['functions'].sort(key=lambda e: int(e['address'], 16))
        MANIFEST.write_text(json.dumps(manifest, indent=1) + '\n', encoding='utf-8')
    print('tried %d, added %d' % (tried, added))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
