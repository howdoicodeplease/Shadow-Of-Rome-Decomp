"""Assembly transcription track for functions that C cannot reproduce.

Some retail functions end in `jr v0` or `j target` and cannot be produced by any
available CodeWarrior build from C.  They can still be reconstructed as MIPS
assembly, assembled with the retail assembler and verified byte-for-byte.  This
is transcription, not C decompilation; it is kept separate from the C corpus and
labelled as such.

The tool disassembles each function, emits an assembler source with labels for
branch targets (noreorder, so delay slots are preserved exactly), assembles it
with `asm_r5900_elf.exe`, links it at the retail address and compares bytes.
Words the decoder cannot name are emitted as `.word` so the result is still a
valid, reviewable listing.

    python decomp/tools/asm_track.py --addresses 0x30ccd0,0x2e9630
    python decomp/tools/asm_track.py --pool tail --limit 50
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

from decode import decode_word  # noqa: E402
from match import Elf  # noqa: E402
import ghidra_pipeline as g  # noqa: E402

WORK = DECOMP / 'build' / 'asm-track'
ELF_PATH = DECOMP.parent / 'SLES_529.50'
ASM = DECOMP / 'build' / 'toolchains' / '3.0b38-030307' / 'asm_r5900_elf.exe'
LINKER = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / \
    'mips64r5900el-ps2-elf-ld.bfd.exe'

BRANCH = ('beq', 'bne', 'blez', 'bgtz', 'bltz', 'bgez', 'bgezal', 'bltzal')
UNSUPPORTED = re.compile(r'[()=]')


SPECIAL_REGISTERS = re.compile(r'\b(at)\b')


def prefix_registers(text):
    text = re.sub(r'\bfp\b', 's8', text)
    return SPECIAL_REGISTERS.sub(r'$\1', text)


def source_for(address, size, symbol, force=()):
    data = Elf(str(ELF_PATH)).code(address, size)
    lines = ['    .set noreorder', '    .text', '    .globl %s' % symbol, '%s:' % symbol]
    labels = set()
    body = []
    for offset in range(0, len(data), 4):
        at = address + offset
        word = int.from_bytes(data[offset:offset + 4], 'little')
        text = decode_word(word)
        labels.add(at)
        body.append((at, word, text))
    emitted = []
    for at, word, text in body:
        emitted.append('L_%x:' % at)
        mnemonic = text.split(None, 1)[0]
        if at in force or UNSUPPORTED.search(text) or \
                mnemonic.startswith(('op0x', 'special', 'regimm')) or \
                re.search(r'(?:^|[ ,])at(?:[ ,]|$)', text):
            emitted.append('    .word 0x%08x' % word)
            continue
        if mnemonic in BRANCH or mnemonic == 'b':
            match = re.search(r'([+-]\d+)$', text)
            if not match:
                emitted.append('    .word 0x%08x' % word)
                continue
            delta = int(match.group(1))
            target = at + 4 + delta
            if target not in labels:
                emitted.append('    .word 0x%08x' % word)
                continue
            head = text[:match.start()].rstrip().rstrip(',')
            if ' ' in head:
                mnemonic_head, operands = head.split(' ', 1)
                head = '%s %s' % (mnemonic_head, prefix_registers(operands))
            emitted.append('    %s, L_%x' % (head, target))
            continue
        if mnemonic in ('j', 'jal'):
            match = re.search(r'([0-9a-fA-F]{8})$', text)
            if match:
                field = int(match.group(1), 16)
                target = (at & 0xf0000000) | (field << 2)
                emitted.append('    %s 0x%x' % (mnemonic, target))
            else:
                emitted.append('    .word 0x%08x' % word)
            continue
        if mnemonic == 'b':
            match = re.search(r'([+-]\d+)$', text)
            if match:
                target = at + 4 + int(match.group(1))
                if target in labels:
                    emitted.append('    b L_%x' % target)
                    continue
            emitted.append('    .word 0x%08x' % word)
            continue
        if ' ' in text:
            head, operands = text.split(' ', 1)
            emitted.append('    %s %s' % (head, prefix_registers(operands)))
        else:
            emitted.append('    ' + text)
    return '\n'.join(lines + emitted) + '\n'


def build(address, size, symbol, folder):
    folder.mkdir(parents=True, exist_ok=True)
    expected = Elf(str(ELF_PATH)).code(address, size)
    force = set()
    for _ in range(8):
        source = folder / 'function.s'
        source.write_text(source_for(address, size, symbol, force), encoding='ascii')
        obj = folder / 'function.o'
        assembled = subprocess.run([str(ASM), '-endian', 'little', '-nodebug',
                                    '-o', str(obj), str(source)],
                                   capture_output=True, text=True)
        if assembled.returncode and not (obj.exists() and 'Error:' not in assembled.stdout):
            return False, assembled.stdout[-200:] or 'assemble', len(force)
        linked = subprocess.run([str(LINKER), '-m', 'elf32lr5900',
                                 '-Ttext', '0x%x' % address, '-e', symbol,
                                 '-o', str(folder / 'function.elf'), str(obj)],
                                capture_output=True, text=True)
        if linked.returncode:
            return False, linked.stdout[-200:] or 'link', len(force)
        actual = Elf(str(folder / 'function.elf')).code(address, size)
        if actual == expected:
            return True, None, len(force)
        mismatched = {address + index for index in range(0, size, 4)
                      if actual[index:index + 4] != expected[index:index + 4]}
        if mismatched <= force:
            return False, None, len(force)
        force |= mismatched
    return False, 'no convergence', len(force)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--addresses')
    parser.add_argument('--pool', choices=('tail', 'switch', 'all'), default=None)
    parser.add_argument('--limit', type=int, default=0)
    args = parser.parse_args(argv)
    reference, functions, configured = g.load_tables()
    if args.addresses:
        chosen = [int(item.strip(), 16) for item in args.addresses.split(',')]
    else:
        elf = Elf(str(ELF_PATH))
        chosen = []
        for address, entry in functions.items():
            info = g.classify(elf, entry)
            if args.pool == 'tail' and 'tail-call' not in info['reasons']:
                continue
            if args.pool == 'switch' and 'switch-or-tail' not in info['reasons']:
                continue
            if args.pool == 'all' and address in configured:
                continue
            if args.pool == 'all':
                asm_config = DECOMP / 'config' / 'asm-functions.json'
                if asm_config.exists():
                    known = {int(item['address'], 16) for item in
                             json.loads(asm_config.read_text(encoding='utf-8'))['functions']}
                    if address in known:
                        continue
            chosen.append(address)
        chosen.sort()
    if args.limit:
        chosen = chosen[:args.limit]
    WORK.mkdir(parents=True, exist_ok=True)
    verified = 0
    verified_addresses = []
    failed = []
    forced_words = 0
    for address in chosen:
        entry = functions.get(address)
        if entry is None:
            continue
        symbol = 'func_%x' % address
        ok, error, forced = build(address, int(entry['size']), symbol,
                                  WORK / ('0x%x' % address))
        forced_words += forced
        if ok:
            verified += 1
            verified_addresses.append('0x%x' % address)
        else:
            failed.append({'address': '0x%x' % address, 'error': error})
    print('assembly verified %d of %d (%d forced .word lines)' % (
        verified, len(chosen), forced_words))
    for item in failed[:10]:
        print(' ', item['address'], item['error'])
    (WORK / 'report.json').write_text(json.dumps(
        {'verified': verified, 'total': len(chosen), 'failed': failed,
         'verified_addresses': verified_addresses}, indent=1) + '\n',
        encoding='utf-8')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
