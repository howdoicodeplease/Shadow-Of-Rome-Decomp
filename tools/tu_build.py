"""Rebuild a retail translation unit from its recovered function sources.

Retail compiled whole `.cpp` files.  The corpus stores one function per source,
each with its own placeholder class definition, which prevents compiling them as
one unit and hides the compiler decisions that depend on the TU (inlining,
ordering, data placement).

This tool parses the recovered sources for one unit, merges the class
declarations into shared definitions, hoists and de-duplicates external
declarations, concatenates the method bodies in retail address order, compiles
the result as a single object and compares every function's bytes against
retail.

    python decomp/tools/tu_build.py --unit c_event.cpp
    python decomp/tools/tu_build.py --unit c_event.cpp --keep
"""

import argparse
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
import match_lab as lab  # noqa: E402

WORK = DECOMP / 'build' / 'tu'
COMPILER = DECOMP / 'build' / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe'
LINKER = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / \
    'mips64r5900el-ps2-elf-ld.bfd.exe'
ELF_PATH = DECOMP.parent / 'SLES_529.50'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'


def balanced(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '{':
            depth += 1
        elif text[index] == '}':
            depth -= 1
            if depth == 0:
                return index
    return -1


CLASS_BLOCK = re.compile(r'^class\s+(\w+)\s*\{\s*public:\s*', re.MULTILINE)


def split_source(text):
    """Return (class_name, declarations, remainder)."""
    match = CLASS_BLOCK.search(text)
    if not match:
        return None, [], text
    brace = text.find('{', match.start())
    end = balanced(text, brace)
    if end < 0:
        return None, [], text
    block = text[brace + 1:end]
    declarations = [line.strip() for line in block.splitlines()
                    if line.strip().endswith(';')]
    remainder = text[:match.start()] + text[end + 1:]
    return match.group(1), declarations, remainder


def merge(entries):
    includes, typedefs, forwards = [], [], []
    classes = {}
    externs = []
    bodies = []
    for entry in entries:
        source = (DECOMP / entry['variants'][0]['source'][3:]).read_text(
            encoding='utf-8', errors='replace')
        name, declarations, remainder = split_source(source)
        if name:
            classes.setdefault(name, [])
            for declaration in declarations:
                if declaration not in classes[name]:
                    classes[name].append(declaration)
        for line in remainder.splitlines():
            stripped = line.strip()
            if stripped.startswith('#include'):
                if stripped not in includes:
                    includes.append(stripped)
            elif stripped.startswith('typedef '):
                if stripped not in typedefs:
                    typedefs.append(stripped)
            elif re.match(r'^class\s+\w+\s*;$', stripped):
                if stripped not in forwards:
                    forwards.append(stripped)
            elif stripped.startswith('extern '):
                if stripped not in externs:
                    externs.append(stripped)
            elif stripped:
                bodies.append(line)
    header = includes + [''] + forwards + [''] + typedefs + ['']
    header_text = (DECOMP / 'src' / 'include' / 'recovered_types.h').read_text(
        encoding='utf-8', errors='replace')
    header_classes = set(re.findall(r'^class\s+(\w+)\s*\{', header_text, re.MULTILINE))
    classes = {name: declarations for name, declarations in classes.items()
               if name not in header_classes}
    for name in sorted(classes):
        header.append('class %s {' % name)
        header.append('public:')
        header.extend('    ' + declaration for declaration in classes[name])
        header.append('};')
        header.append('')
    header.extend(externs)
    header.append('')
    return '\n'.join(header) + '\n' + '\n'.join(bodies) + '\n'


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--unit', required=True)
    parser.add_argument('--keep', action='store_true')
    args = parser.parse_args(argv)
    manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']
    entries = [entry for entry in manifest
               if (entry.get('unit') or entry['variants'][0]['command']) and
               unit_of(entry) == args.unit]
    entries.sort(key=lambda entry: int(entry['address'], 16))
    if not entries:
        print('no sources for', args.unit)
        return 2
    print('unit %s: %d functions' % (args.unit, len(entries)))
    merged = merge(entries)
    WORK.mkdir(parents=True, exist_ok=True)
    source = WORK / (Path(args.unit).stem + '.cpp')
    source.write_text(merged, encoding='utf-8')

    obj = WORK / (Path(args.unit).stem + '.o')
    compiled = subprocess.run(
        [str(COMPILER), '-c', '-O3', '-Cpp_exceptions=off',
         '-sdatathreshold', '0', '-cwd', 'include',
         '-I' + str(DECOMP / 'src'), '-I' + str(DECOMP / 'src' / 'include'),
         '-o', str(obj), str(source)], capture_output=True, text=True)
    if compiled.returncode:
        print('compile failed')
        print((compiled.stdout or '')[-2000:])
        return 1
    print('compiled', obj)

    linked = WORK / (Path(args.unit).stem + '.elf')
    command = [str(LINKER), '-m', 'elf32lr5900', '-Ttext', '0x100000',
               '-e', entries[0]['symbol'], '-o', str(linked), str(obj)]
    symbols = json.loads((DECOMP / 'build' / 'retail-symbols.json')
                         .read_text(encoding='utf-8'))['symbols']
    definitions = {}
    for entry in entries:
        command_line = entry['variants'][0]['command']
        for index, item in enumerate(command_line):
            if item == '--defsym' and index + 1 < len(command_line):
                name, value = command_line[index + 1].split('=', 1)
                definitions[name] = value
    for name, item in symbols.items():
        definitions.setdefault(name, item['address'])
    for entry in entries:
        definitions.pop(entry['symbol'], None)
    response = WORK / 'defsyms.rsp'
    response.write_text('\n'.join(
        '--defsym=%s=%s' % (name, value)
        for name, value in definitions.items()) + '\n', encoding='ascii')
    command += ['@' + str(response)]
    linked_run = subprocess.run(command, capture_output=True, text=True)
    if linked_run.returncode:
        print('link failed')
        print((linked_run.stdout or '')[-1500:])
        print((linked_run.stderr or '')[-1500:])
        return 1

    binary = Elf(str(linked))
    retail = Elf(str(ELF_PATH))
    matched = 0
    mismatched = 0
    missing = 0
    for entry in entries:
        size = int(entry['size'])
        try:
            address, _ = binary.function(entry['symbol'])
        except Exception:  # noqa: BLE001
            missing += 1
            continue
        if binary.code(address, size) == retail.code(int(entry['address'], 16), size):
            matched += 1
        else:
            mismatched += 1
    print('TU result: %d matched, %d mismatched, %d missing of %d' % (
        matched, mismatched, missing, len(entries)))
    return 0


def unit_of(entry):
    return Path(entry['variants'][0]['source']).parent.name + '.cpp'


if __name__ == '__main__':
    raise SystemExit(main())
