"""Whole-program link harness.

Every recovered function is compiled as its own object, then all of them are
linked into a single ELF with each function's `.text` pinned at its retail
address by a generated linker script.  This is the foundation the per-function
pipeline never had:

  * calls between recovered functions resolve as real symbols,
  * `_gp` is pinned so GP-relative data can be added later,
  * layout, padding and cross-function effects become visible.

The linker script uses GNU ld's per-object input-section syntax
(`"path/to/obj.o"(.text)`), which is what makes per-function placement possible
without renaming sections (no MIPS objcopy is available).

    python decomp/tools/link_program.py --limit 40
    python decomp/tools/link_program.py --all
"""

import argparse
import concurrent.futures
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

from match import Elf  # noqa: E402

WORK = DECOMP / 'build' / 'program'
OBJECTS = WORK / 'objects'
LINKER = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / \
    'mips64r5900el-ps2-elf-ld.bfd.exe'
GP = '0x4b8a70'
ELF_PATH = DECOMP.parent / 'SLES_529.50'


def commands(entry):
    command = entry['variants'][0]['command']
    compiler = command[3]
    opt = next((c.split('=', 1)[1] for c in command if c.startswith('--opt=')), '-O3')
    flags = []
    for index, item in enumerate(command):
        if item == '--flag':
            flags.append(command[index + 1])
    return compiler, opt, flags


def compile_object(entry, index, total):
    compiler, opt, flags = commands(entry)
    source = DECOMP / entry['variants'][0]['source'][3:]
    if not source.exists():
        return {'address': entry['address'], 'error': 'missing source'}
    obj = OBJECTS / ('%s.o' % entry['address'][2:])
    args = [str((TOOLS / compiler).resolve()), '-c', opt, '-cwd', 'include',
            '-I' + str(source.parent), '-I' + str(source.parent.parent)]
    args += flags + ['-I' + str(DECOMP / 'src'), '-o', str(obj), str(source)]
    result = subprocess.run(args, capture_output=True, text=True)
    if result.returncode:
        return {'address': entry['address'], 'error': result.stdout[-200:] or 'compile'}
    return {'address': entry['address'], 'object': obj}


OBJDUMP = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / \
    'mips64r5900el-ps2-elf-objdump.exe'


def has_gprel(obj):
    result = subprocess.run([str(OBJDUMP), '-r', str(obj)], capture_output=True, text=True)
    return 'R_MIPS_GPREL16' in (result.stdout or '')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--all', action='store_true')
    parser.add_argument('--jobs', type=int, default=8)
    args = parser.parse_args(argv)
    manifest = json.loads((DECOMP / 'config' / 'retail-functions.json')
                          .read_text(encoding='utf-8'))['functions']
    if args.limit:
        manifest = manifest[:args.limit]
    WORK.mkdir(parents=True, exist_ok=True)
    OBJECTS.mkdir(parents=True, exist_ok=True)

    compiled = []
    seen = set()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for index, outcome in enumerate(pool.map(
                lambda item: compile_object(item[1], item[0], len(manifest)),
                list(enumerate(manifest)))):
            if 'object' not in outcome or outcome['address'] in seen:
                continue
            seen.add(outcome['address'])
            compiled.append(outcome)
    print('compiled %d of %d objects' % (len(compiled), len(manifest)))
    excluded = []
    kept = []
    for outcome in compiled:
        if has_gprel(outcome['object']):
            excluded.append(outcome)
        else:
            kept.append(outcome)
    print('gp-relative objects excluded: %d' % len(excluded))
    compiled = kept

    asm_entries = []
    asm_manifest = DECOMP / 'config' / 'asm-functions.json'
    if asm_manifest.exists():
        ASM = DECOMP / 'build' / 'toolchains' / '3.0b38-030307' / 'asm_r5900_elf.exe'
        ASM_OBJECTS = WORK / 'asm'
        ASM_OBJECTS.mkdir(parents=True, exist_ok=True)
        for entry in json.loads(asm_manifest.read_text(encoding='utf-8'))['functions']:
            source = DECOMP / entry['source'][3:]
            if not source.exists():
                continue
            obj = ASM_OBJECTS / ('%s.o' % entry['address'][2:])
            result = subprocess.run(
                [str(ASM), '-endian', 'little', '-nodebug', '-o', str(obj), str(source)],
                capture_output=True, text=True)
            if result.returncode and not obj.exists():
                continue
            asm_entries.append({'address': entry['address'], 'object': obj,
                                'size': int(entry['size'])})
        print('assembled %d asm objects' % len(asm_entries))
        compiled.extend(asm_entries)

    script_lines = ['SECTIONS', '{']
    for outcome in compiled:
        address = int(outcome['address'], 16)
        relative = outcome['object'].relative_to(DECOMP.parent).as_posix()
        script_lines.append('  .f%x 0x%x : { "%s"(.text) }' % (address, address, relative))
    script_lines += [
        '  .rodata : { *(.rodata) *(.rodata.*) }',
        '  .data   : { *(.data) *(.data.*) }',
        '  .sdata  : { *(.sdata) *(.sdata.*) }',
        '  .bss    : { *(.bss) *(.bss.*) *(COMMON) }',
        '}',
    ]
    symbols = json.loads((DECOMP / 'build' / 'retail-symbols.json')
                         .read_text(encoding='utf-8'))
    provided = {entry['symbol'] for entry in manifest}
    definitions = {}
    for entry in manifest:
        command = entry['variants'][0]['command']
        for index, item in enumerate(command):
            if item == '--defsym' and index + 1 < len(command):
                name, value = command[index + 1].split('=', 1)
                definitions[name] = value
    for name, entry in symbols['symbols'].items():
        definitions.setdefault(name, entry['address'])
    script_lines += ['%s = %s;' % (name, value)
                     for name, value in definitions.items() if name not in provided]
    script = WORK / 'layout.ld'
    script.write_text('\n'.join(script_lines) + '\n', encoding='ascii')

    out = WORK / 'program.elf'
    link = [str(LINKER), '-m', 'elf32lr5900', '-T', str(script),
            '-e', manifest[0]['symbol'], '-o', str(out)]
    result = subprocess.run(link, capture_output=True, text=True)
    if result.returncode:
        print('link failed')
        print((result.stdout or '')[-1500:])
        print((result.stderr or '')[-1500:])
        return 1
    print('linked', out)

    binary = Elf(str(out))
    retail = Elf(str(ELF_PATH))
    matched = 0
    mismatched = 0
    absent = 0
    for entry in manifest:
        address = int(entry['address'], 16)
        size = int(entry['size'])
        try:
            actual = binary.code(address, size)
        except Exception:  # noqa: BLE001
            absent += 1
            continue
        expected = retail.code(address, size)
        if actual == expected:
            matched += 1
        else:
            mismatched += 1
            if mismatched <= 8:
                print('  mismatch %s %s' % (entry['address'],
                                            entry['symbol'].split('__')[0]))
    asm_matched = 0
    asm_mismatched = 0
    for entry in asm_entries:
        address = int(entry['address'], 16)
        size = entry['size']
        try:
            actual = binary.code(address, size)
        except Exception:  # noqa: BLE001
            continue
        if actual == retail.code(address, size):
            asm_matched += 1
        else:
            asm_mismatched += 1
    print('verified %d, mismatched %d, absent %d' % (matched, mismatched, absent))
    print('assembly: verified %d, mismatched %d' % (asm_matched, asm_mismatched))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
