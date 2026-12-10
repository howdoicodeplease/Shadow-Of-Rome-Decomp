"""Build a CodeWarrior draft and show an aligned retail R5900 diff.

Run from the workspace root. With no target arguments, one equip-hand source
is compiled for both equip functions. --watch rebuilds after an edit.
"""

import argparse
from difflib import SequenceMatcher
import itertools
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import time

from build_function import build
import decoder_schedule
from match import Elf, compare
from r5900 import disassemble


DECOMP = Path(__file__).resolve().parents[1]
TOOLS = DECOMP / 'build' / 'toolchains'
PREFIX = TOOLS / 'ps2dev' / 'ee' / 'bin' / 'mips64r5900el-ps2-elf-'
COMPILER = '3.0b38-030307'
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full')
SEED = DECOMP / 'build' / 'pl-common-pilot' / 'shared-family-transfer' / 'explicit.cpp'
HAND = 'Pl_move_equip_hand__FP11classPLAYER'
BACK = 'Pl_move_equip_back__FP11classPLAYER'
BRANCH = re.compile(r'^(?:b|b(?:eq|ne|eqz|nez|gez|gtz|lez|ltz)(?:al)?l?|bc[012][ft]l?)$')
REGISTER = re.compile(
    r'\b(?:zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra|f(?:[12]?\d|3[01]))\b'
)


def align_key(line):
    fields = line.split(maxsplit=3)
    word, mnemonic = fields[1:3]
    operands = ''.join(fields[3:]).replace(' ', '')
    if BRANCH.fullmatch(mnemonic):
        operands = re.sub(r'(?:0x)?[\da-f]+(?:<[^>]*>)?$', '<target>', operands)
    if mnemonic == '.word':
        operands = word
    return mnemonic, operands


def instruction_diff(reference, candidate, context):
    aligned = SequenceMatcher(None, list(map(align_key, reference)),
                              list(map(align_key, candidate)), autojunk=False)
    pairs = []
    for _, i, j, k, l in aligned.get_opcodes():
        pairs.extend(itertools.zip_longest(reference[i:j], candidate[k:l], fillvalue=''))
    changed = [i for i, (a, b) in enumerate(pairs) if a != b and (
        not a or not b or a.split()[1:] != b.split()[1:])]
    visible = {i for difference in changed for i in range(
        max(0, difference - context), min(len(pairs), difference + context + 1))}
    out = []
    last = -2
    for i in sorted(visible):
        if i != last + 1:
            out.append('  ...')
        a, b = pairs[i]
        marker = ('+' if not a else '-' if not b else '~') if i in changed else ' '
        out.append(f'{marker} {a.expandtabs(2):<58} | {b.expandtabs(2)}')
        last = i
    return out


def mismatch_windows(reference, candidate, words_per_window):
    """Rank positional differences with a separate measure of opcode alignment."""
    windows = []
    for offset in range(0, max(len(reference), len(candidate)), words_per_window):
        original = reference[offset:offset + words_per_window]
        compiled = candidate[offset:offset + words_per_window]
        counts = dict(register_operands=0, other_operands=0, opcode_or_length=0)
        for left, right in itertools.zip_longest(original, compiled):
            if not left or not right:
                counts['opcode_or_length'] += 1
                continue
            _, left_word, left_op, *left_operands = left.split()
            _, right_word, right_op, *right_operands = right.split()
            if left_word == right_word:
                continue
            left_args = ''.join(left_operands)
            right_args = ''.join(right_operands)
            if left_op != right_op:
                counts['opcode_or_length'] += 1
            elif left_args != right_args and REGISTER.sub('@', left_args) == REGISTER.sub('@', right_args):
                counts['register_operands'] += 1
            else:
                counts['other_operands'] += 1
        total = sum(counts.values())
        if total:
            alignment = SequenceMatcher(None, [line.split()[2] for line in original],
                                        [line.split()[2] for line in compiled], autojunk=False)
            first = (original or compiled)[0].split()[0].rstrip(':')
            windows.append(dict(address=f'0x{first}', differing_words=total,
                                opcode_aligned_words=sum(block.size for block in alignment.get_matching_blocks()),
                                **counts))
    return sorted(windows, key=lambda window: -window['differing_words'])


def parse_checkpoint(value):
    try:
        address, size = (int(part, 0) for part in value.split(':'))
    except ValueError as error:
        raise argparse.ArgumentTypeError('expected ADDRESS:SIZE') from error
    if address < 0 or size <= 0 or address % 4 or size % 4:
        raise argparse.ArgumentTypeError('address and positive size must be word aligned')
    return address, size


def commuted_operands(retail, candidate, address):
    """Find exact swaps of the two source registers in commutative R5900 ALU operations."""
    sites = []
    # SPECIAL encodings with no operation-dependent source operand ordering.
    operations = {0x20: 'add', 0x21: 'addu', 0x24: 'and', 0x25: 'or',
                  0x26: 'xor', 0x27: 'nor', 0x2c: 'dadd', 0x2d: 'daddu'}
    pairs = zip(struct.iter_unpack('<I', retail), struct.iter_unpack('<I', candidate))
    for index, ((expected,), (actual,)) in enumerate(pairs):
        name = operations.get(actual & 63)
        if expected == actual or not name or actual & 0xfc0007c0:
            continue
        swap = ((actual >> 21) ^ (actual >> 16)) & 31
        if expected == actual ^ (swap << 21) ^ (swap << 16):
            sites.append({'address': hex(address + index * 4), 'operation': name,
                          'retail_word': f'{expected:08x}', 'candidate_word': f'{actual:08x}'})
    return sites


def compare_checkpoint(retail, candidate, function_address, address, size):
    offset = address - function_address
    expected = retail[offset:offset + size]
    hits = []
    position = candidate.find(expected)
    while position >= 0:
        if position % 4 == 0:
            hits.append(function_address + position)
        position = candidate.find(expected, position + 1)
    status = ('exact' if address in hits else 'moved' if len(hits) == 1
              else 'ambiguous' if hits else 'missing')
    return {
        'address': hex(address),
        'size': size,
        'status': status,
        'matches': [{'address': hex(hit), 'displacement': hit - address} for hit in hits],
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, help=f'editable C++ source (default: {SEED.name} pilot)')
    parser.add_argument('--watch', action='store_true', help='watch source and headers until Ctrl+C')
    parser.add_argument('--watch-file', action='append', type=Path, default=[])
    toolchain = parser.add_mutually_exclusive_group()
    toolchain.add_argument('--compiler', type=Path)
    toolchain.add_argument('--profile', choices=('retail', 'decoder'),
                           help='use the matching compiler launcher with the selected profile')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--address', type=lambda value: int(value, 0))
    parser.add_argument('--size', type=lambda value: int(value, 0))
    parser.add_argument('--symbol')
    parser.add_argument('--decoder-schedule', action='store_true',
                        help='apply the post-link scheduling experiment to the pinned decoder build')
    parser.add_argument('--checkpoint', action='append', type=parse_checkpoint, default=[],
                        metavar='ADDRESS:SIZE', help='locate exact retail bytes within the candidate')
    parser.add_argument('--context', type=int, default=2)
    parser.add_argument('--mismatch-window', type=int, metavar='WORDS',
                        help='rank windows of this many instructions by retail mismatch count')
    parser.add_argument('--commutative-diff', action='store_true',
                        help='report exact source-register swaps at corresponding addresses')
    parser.add_argument('--json', type=Path, help='write verification details and the aligned diff')
    args = parser.parse_args()
    compiler = args.compiler or TOOLS / COMPILER / 'mwccps2.exe'
    profile_flags = FLAGS
    if args.profile:
        compiler = TOOLS / 'matching-profiles' / 'mwccps2.exe'
        if not compiler.is_file():
            parser.error('build the launcher with python -B decomp/tools/matching_cc.py --build-profile-driver')
        profile_flags = (f'--profile={args.profile}', *FLAGS) if args.profile == 'retail' else (
            '--profile=decoder',
        )
    custom = (args.address, args.size, args.symbol)
    if any(value is not None for value in custom) and not all(custom):
        parser.error('--address, --size and --symbol are required together')
    if args.decoder_schedule and custom != (decoder_schedule.ADDRESS, decoder_schedule.SIZE,
                                            decoder_schedule.SYMBOL):
        parser.error('--decoder-schedule requires the pinned decoder target')
    if args.checkpoint:
        if not all(custom):
            parser.error('--checkpoint requires an explicit function target')
        if any(not args.address <= start or start + size > args.address + args.size
               for start, size in args.checkpoint):
            parser.error('each checkpoint must lie within the retail function')
    if args.context < 0:
        parser.error('--context must be nonnegative')
    if args.mismatch_window is not None and args.mismatch_window <= 0:
        parser.error('--mismatch-window must be positive')
    source = (args.source or SEED).resolve()
    if not source.is_file():
        parser.error(f'source not found: {source}; pass --source with a C++ draft')
    if args.symbol:
        targets = [(args.address, args.size, args.symbol, args.defsym)]
    else:
        defs = ['g_player_motion_flags=0x5233a4', *args.defsym]
        targets = [(0x1628e0, 296, HAND, [*defs, 'Com_attack_equip_hand=0x1dee50']),
                   (0x162a10, 296, BACK, [*defs, 'Com_attack_equip_back=0x1df270'])]
    retail = Elf(DECOMP.parent / 'SLES_529.50')
    header_dir = DECOMP / 'src' / 'include'
    watch_paths = {source, *header_dir.glob('*.h'), *source.parent.glob('*.h'),
                   *(path.resolve() for path in args.watch_file)}

    def snapshot():
        return {path: path.read_bytes() if path.is_file() else None for path in watch_paths}

    with tempfile.TemporaryDirectory(prefix='live-diff-') as folder:
        work = Path(folder)
        objdump = PREFIX.with_name(PREFIX.name + 'objdump.exe')
        linker = PREFIX.with_name(PREFIX.name + 'ld.bfd.exe')
        reference = {address: disassemble(objdump, work, retail.code(address, size), address)
                     for address, size, _, _ in targets}
        previous = None
        while True:
            current = snapshot()
            if current != previous:
                previous = current
                report = []
                for address, size, symbol, definitions in targets:
                    entry = {'address': hex(address), 'symbol': symbol}
                    report.append(entry)
                    try:
                        active = source
                        if symbol == BACK and not args.symbol:
                            if current[source] is None:
                                raise FileNotFoundError(source)
                            text = current[source].decode('utf-8-sig')
                            text = re.sub(r'\b(Pl_move|Com_attack)_equip_hand\b', r'\1_equip_back', text)
                            active = work / 'equip-back.cpp'
                            active.write_text(text, encoding='utf-8')
                        out = work / 'candidate.elf'
                        log = work / 'build.log'
                        extra = (f'-I{source.parent}', f'-I{source.parent.parent}',
                                 f'-I{DECOMP / "src"}', *profile_flags, *args.flag)
                        with log.open('wb') as diagnostics:
                            build(compiler.resolve(), linker, active, out, hex(address), symbol,
                                  args.opt, extra_flags=extra, diagnostics=diagnostics, defsyms=definitions)
                        if args.decoder_schedule:
                            decoder_schedule.apply(out)
                            entry['decoder_schedule'] = [hex(site) for site in decoder_schedule.SITES]
                            entry['decoder_operand_order'] = [hex(site) for site in decoder_schedule.OPERAND_SITES]
                            entry['decoder_literal_address'] = [
                                hex(site) for site in decoder_schedule.LITERAL_ADDRESS_SITES
                            ]
                            entry['decoder_compaction'] = [hex(site) for site in decoder_schedule.COMPACTION_FIELDS]
                            entry['decoder_fast_address'] = hex(decoder_schedule.FAST_ADDRESS_SITE)
                            entry['decoder_mtf_setup'] = [hex(decoder_schedule.MTF_ENTRY_BRANCH),
                                                        hex(decoder_schedule.MTF_SETUP_SITE)]
                            entry['decoder_selector_addresses'] = [hex(site) for site in decoder_schedule.SELECTOR_ADDRESS_WORDS]
                            entry['decoder_selector_init'] = [
                                hex(site) for site in (decoder_schedule.SELECTOR_SETUP_JUMP,
                                                       decoder_schedule.SELECTOR_SETUP_SITE,
                                                       decoder_schedule.SELECTOR_CLEANUP_SITE)
                            ]
                            entry['decoder_code_table'] = [
                                hex(site) for site in (decoder_schedule.DECODER_TABLE_SETUP_SITE,
                                                       decoder_schedule.DECODER_TABLE_ADDR_SITE)
                            ]
                            entry['decoder_mtf_head'] = [hex(site) for site in decoder_schedule.MTF_HEAD_FIELDS]
                        candidate = Elf(out)
                        result = compare(retail, candidate, address, size, symbol, max_diffs=0)
                        entry.update(result)
                        if args.checkpoint or args.commutative_diff:
                            original = retail.code(address, size)
                            compiled = candidate.code(address, result['candidate_size'])
                        if args.commutative_diff:
                            entry['commuted_operands'] = commuted_operands(original, compiled, address)
                        if args.checkpoint:
                            entry['checkpoints'] = [
                                compare_checkpoint(original, compiled, address, start, length)
                                for start, length in args.checkpoint
                            ]
                        if not result['match']:
                            listing = disassemble(objdump, work, candidate.code(address, result['candidate_size']), address)
                            entry['diff'] = instruction_diff(reference[address], listing, args.context)
                        if args.mismatch_window:
                            entry['mismatch_windows'] = [] if result['match'] else mismatch_windows(
                                reference[address], listing, args.mismatch_window)
                        status = 'EXACT' if result['match'] else f"{result['differing_words']} positional differences"
                        print(f"\n{symbol} at {address:#x}  {result['candidate_size']}/{size} bytes  {status}")
                        if args.commutative_diff:
                            print(f"  {len(entry['commuted_operands'])} exact source-register swaps")
                        for window in entry.get('mismatch_windows', [])[:5]:
                            print(f"  {window['address']}  {window['differing_words']} differences, "
                                  f"{window['register_operands']} with only register operands changed")
                        for checkpoint in entry.get('checkpoints', []):
                            matches = ', '.join(f"{hit['address']} ({hit['displacement']:+d} bytes)"
                                                for hit in checkpoint['matches'])
                            detail = f" at {matches}" if matches else ''
                            print(f"  {checkpoint['address']} ({checkpoint['size']} bytes) "
                                  f"{checkpoint['status']}{detail}")
                        print('\n'.join(entry.get('diff', [])), flush=True)
                    except (OSError, ValueError, subprocess.SubprocessError) as error:
                        entry['error'] = str(error)
                        if isinstance(error, subprocess.CalledProcessError):
                            entry['diagnostics'] = log.read_text(encoding='utf-8', errors='replace')
                        print(f"{symbol}: {entry.get('diagnostics') or error}", file=sys.stderr, flush=True)
                if args.json:
                    args.json.parent.mkdir(parents=True, exist_ok=True)
                    args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
                if not args.watch:
                    return 2 if any('error' in item for item in report) else int(
                        not all(item['match'] for item in report))
            time.sleep(0.4)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(0)
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        sys.exit(f'error: {error}')
