#!/usr/bin/env python3
"""tu_build_function.py -- build one function from a whole-TU source.

The normal pipeline compiles one function per object.  Some functions need the
compiler to see a static callee's body (interprocedural register allocation):
retail keeps a pointer in a caller-saved register across the call because the
callee is static and does not clobber it.  This wrapper compiles a combined
translation unit, gives the extra function's input section its own name, and
places it at its retail address with a linker script.  The target function is
placed at --address; the call therefore gets retail's exact jal offset while
the compiler still sees the callee body.

    python tu_build_function.py mwccps2.exe ld.bfd.exe source.cpp out.elf \
        --address 0x379180 --entry target_mangled \
        --opt=-O3 --flag=-Cpp_exceptions=off --flag=-sdatathreshold=0 \
        --flag=-opt --flag=full \
        --callee callee_mangled=0x36ffb0

The source must contain both functions (the callee usually marked static).
Only the target function is compared; the callee is placed at its retail
address so the call encoding matches.
"""

from __future__ import annotations

import argparse
import json
import struct
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent


def sections(data: bytearray):
    e_shoff = struct.unpack_from('<I', data, 0x20)[0]
    e_shentsize = struct.unpack_from('<H', data, 0x2E)[0]
    e_shnum = struct.unpack_from('<H', data, 0x30)[0]
    e_shstrndx = struct.unpack_from('<H', data, 0x32)[0]
    return e_shoff, e_shentsize, e_shnum, e_shstrndx


def section_name(data, shoff, shentsize, shstrndx, index):
    str_off, _ = struct.unpack_from('<II', data,
                                    shoff + shstrndx * shentsize + 16)
    name_off = struct.unpack_from('<I', data, shoff + index * shentsize)[0]
    end = data.find(b'\0', str_off + name_off)
    return data[str_off + name_off:end].decode('ascii', 'replace')


def symbol_section(data, symbol: str):
    shoff, shentsize, shnum, shstrndx = sections(data)
    symtab = None
    for i in range(shnum):
        if section_name(data, shoff, shentsize, shstrndx, i) == '.symtab':
            symtab = i
            break
    if symtab is None:
        raise SystemExit('no .symtab in object')
    sym_off, sym_size = struct.unpack_from('<II', data,
                                           shoff + symtab * shentsize + 16)
    link = struct.unpack_from('<I', data, shoff + symtab * shentsize + 24)[0]
    str_off, _ = struct.unpack_from('<II', data, shoff + link * shentsize + 16)
    for pos in range(sym_off, sym_off + sym_size, 16):
        name_off, value, size, info, other, shndx = struct.unpack_from(
            '<IIIBBH', data, pos)
        if not name_off:
            continue
        end = data.find(b'\0', str_off + name_off)
        name = data[str_off + name_off:end].decode('ascii', 'replace')
        if name == symbol:
            return shndx
    return None


def rename_section(data: bytearray, index: int, newname: str):
    shoff, shentsize, shnum, shstrndx = sections(data)
    str_off, str_size = struct.unpack_from('<II', data,
                                           shoff + shstrndx * shentsize + 16)
    name = newname.encode('ascii') + b'\0'
    insert_at = str_off + str_size
    data[insert_at:insert_at] = name
    if shoff > insert_at:
        shoff += len(name)
    struct.pack_into('<I', data, shoff + shentsize * shstrndx + 20,
                     str_size + len(name))
    struct.pack_into('<I', data, shoff + shentsize * index, str_size)
    for i in range(shnum):
        if i == shstrndx:
            continue
        off = struct.unpack_from('<I', data,
                                 shoff + shentsize * i + 16)[0]
        if off >= insert_at:
            struct.pack_into('<I', data, shoff + shentsize * i + 16,
                             off + len(name))
    struct.pack_into('<I', data, 0x20, shoff)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('compiler')
    parser.add_argument('linker')
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--address', required=True)
    parser.add_argument('--entry', required=True)
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--gp', default=None)
    parser.add_argument('--sdata', default=None,
                        help='pin .sdata (gp-relative constant pools) to this address')
    parser.add_argument('--rodata', default=None,
                        help='pin .rodata (jump tables) to this address')
    parser.add_argument('--data', default=None,
                        help='pin .data (local aggregate initializers) to this address')
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--callee', action='append', default=[],
                        help='mangled symbol=retail address (repeatable)')
    parser.add_argument('--keep', action='store_true')
    args = parser.parse_args(argv)

    callees = []
    for value in args.callee:
        name, address = value.split('=', 1)
        callees.append((name, address))

    work = args.output.parent
    work.mkdir(parents=True, exist_ok=True)
    obj = work / (args.output.stem + '.tu.o')

    compile_cmd = [str(args.compiler), '-c', args.opt, '-cwd', 'include',
                   '-I' + str(args.source.parent),
                   '-I' + str(args.source.parent.parent),
                   '-I' + str(DECOMP / 'src'),
                   '-I' + str(DECOMP / 'src' / 'include')]
    compile_cmd += args.flag
    compile_cmd += ['-o', str(obj), str(args.source)]
    compiled = subprocess.run(compile_cmd, capture_output=True, text=True)
    if compiled.returncode:
        print((compiled.stdout or '')[-3000:])
        print((compiled.stderr or '')[-1500:])
        return 1

    data = bytearray(obj.read_bytes())
    script = []
    script.append('SECTIONS {')
    for index, (name, address) in enumerate(callees):
        shndx = symbol_section(data, name)
        if shndx is None:
            print('callee symbol not found: %s' % name)
            return 1
        section = '.tu_callee_%d' % index
        rename_section(data, shndx, section)
        script.append('  %s %s : SUBALIGN(8) { *(%s) }' % (section, address, section))
    script.append('  .text %s : SUBALIGN(8) { *(.text) }' % args.address)
    if args.rodata:
        script.append('  . = %s;' % args.rodata)
        script.append('  .rodata : { *(.rodata) }')
    if args.sdata:
        script.append('  . = %s;' % args.sdata)
    script.append('  .sdata : { *(.sdata) }')
    if args.data:
        script.append('  . = %s;' % args.data)
    script.append('  .data : { *(.data) }')
    script.append('  .bss : { *(.bss) }')
    if args.gp:
        script.append('  _gp = %s;' % args.gp)
    script.append('  /DISCARD/ : { *(.mwcats) *(.comment) }')
    script.append('}')
    obj.write_bytes(data)
    script_path = work / (args.output.stem + '.tu.ld')
    script_path.write_text('\n'.join(script) + '\n', encoding='ascii')

    response = work / (args.output.stem + '.tu.rsp')
    response.write_text('\n'.join('--defsym=%s' % value
                                  for value in args.defsym) + '\n',
                        encoding='ascii')
    link_cmd = [str(args.linker), '-m', 'elf32lr5900', '-T', str(script_path),
                '-e', args.entry, '-o', str(args.output), str(obj)]
    if args.defsym:
        link_cmd += ['@' + str(response)]
    linked = subprocess.run(link_cmd, capture_output=True, text=True)
    if linked.returncode:
        print((linked.stdout or '')[-3000:])
        print((linked.stderr or '')[-1500:])
        return 1
    if not args.keep:
        for path in (obj, script_path, response):
            try:
                path.unlink()
            except OSError:
                pass
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
