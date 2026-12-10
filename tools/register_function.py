"""Register a recovered function in the C manifest after proving a byte match.

The corpus manifest is the single source of truth for verified C: every entry
carries the exact build command and the list of inputs that command reads.  This
tool builds a candidate with the same command line the corpus will use, compares
it against retail, requires the ELF to define the exact recorded symbol, and
only then appends the entry.

    python decomp/tools/register_function.py \
        --address 0x1e6500 --symbol Search_scene_info_tbl__Fv \
        --source src/c_scene/Search_scene_info_tbl.cpp \
        --defsym DAT_004ce2e8=0x4be2e8 --defsym FUN_001e6430__Fsss=0x1e6430
"""

import argparse
import contextlib
import os
import time
import json
import subprocess
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

from match import Elf  # noqa: E402

MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ELF_PATH = DECOMP.parent / 'SLES_529.50'
COMPILER = 'mwcps2-3.0b50-030527'
LINKER = 'ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe'


@contextlib.contextmanager
def manifest_lock(timeout=300):
    lock = MANIFEST.with_suffix('.json.lock')
    deadline = time.time() + timeout
    while True:
        try:
            handle = os.open(str(lock), os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            break
        except FileExistsError:
            if time.time() > deadline:
                raise SystemExit('manifest lock held too long: %s' % lock)
            time.sleep(0.2)
    try:
        os.write(handle, str(os.getpid()).encode())
        yield
    finally:
        os.close(handle)
        os.remove(str(lock))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--size', type=int, required=True)
    parser.add_argument('--symbol', required=True)
    parser.add_argument('--source', required=True,
                        help='path relative to decomp/, e.g. src/c_event/x.cpp')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--compiler', default=COMPILER)
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--gp', default=None,
                        help='pin _gp for gp-relative sources (e.g. 0x4b8a70)')
    parser.add_argument('--rodata', default=None,
                        help='pin .rodata jump tables to this retail address')
    parser.add_argument('--sdata', default=None,
                        help='pin .sdata constant pools to this retail address')
    parser.add_argument('--data', default=None,
                        help='pin .data local-initializer tables to this retail address')
    parser.add_argument('--callee', action='append', default=[],
                        help='SYMBOL=ADDRESS of a static callee defined in the same '
                             'source; builds with tu_build_function.py (same-file '
                             'build, see ipa_candidates.py)')
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--replace', action='store_true',
                        help='replace the build command of an address that is '
                             'already registered (same symbol and size), after '
                             'the same byte verification; used to move an entry '
                             'to another compiler or flag set')
    args = parser.parse_args(argv)

    address = int(args.address, 16)
    source = DECOMP / args.source
    if not source.exists():
        print('source missing:', source)
        return 2
    compiler = '../build/toolchains/%s/mwccps2.exe' % args.compiler
    linker = '../build/toolchains/' + LINKER
    builder = '../tools/tu_build_function.py' if args.callee else '../tools/build_function.py'
    command = [
        'python', '-B', builder,
        compiler, linker, '{source}', '{output}',
        '--address', '0x%x' % address, '--entry', args.symbol,
        '--opt=' + args.opt,
    ]
    for flag in args.flag:
        command += ['--flag=' + flag]
    for definition in args.defsym:
        command += ['--defsym', definition]
    if args.gp:
        command += ['--gp', args.gp]
    if args.rodata:
        command += ['--rodata', args.rodata]
    if args.sdata:
        command += ['--sdata', args.sdata]
    if args.data:
        command += ['--data', args.data]
    for callee in args.callee:
        command += ['--callee', callee]

    with tempfile.TemporaryDirectory(prefix='register-') as folder:
        output = Path(folder) / 'candidate.elf'
        relative_source = '../' + args.source.replace('\\', '/')
        arguments = [item.replace('{source}', relative_source).replace(
            '{output}', str(output)) for item in command]
        run = subprocess.run(arguments, cwd=MANIFEST.parent, capture_output=True,
                            text=True)
        if run.returncode:
            print('build failed')
            print((run.stdout + run.stderr)[-2000:])
            return 1
        candidate_elf = Elf(str(output))
        defined = candidate_elf.functions_at(address)
        if args.symbol not in defined:
            print('symbol mismatch at %#x' % address)
            print('  expected:', args.symbol)
            print('  defined :', ', '.join(defined) or '(none)')
            print('  check the mangled parameter list before registering')
            return 1
        actual = candidate_elf.code(address, args.size)
    expected = Elf(str(ELF_PATH)).code(address, args.size)
    if actual != expected:
        print('byte mismatch: %d of %d bytes differ' % (
            sum(1 for a, b in zip(actual, expected) if a != b), args.size))
        return 1
    print('verified %d bytes at %#x' % (args.size, address))
    if args.dry_run:
        return 0

    inputs = [
        builder,
        compiler,
        str(Path(compiler).parent / 'LMGR326B.DLL').replace('\\', '/'),
        linker,
        '../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll',
        '../build/toolchains/ps2dev/ee/bin/libzstd.dll',
        '../' + args.source.replace('\\', '/'),
    ]
    entry = {
        'address': '0x%x' % address,
        'size': args.size,
        'symbol': args.symbol,
        'store_offsets': [],
        'variants': [{
            'source': '../' + args.source.replace('\\', '/'),
            'command': command,
            'inputs': inputs,
        }],
        'handwritten': True,
    }
    # Several sessions may register at once; the read-modify-write of the
    # manifest runs under an exclusive lock file so no entry is lost.
    with manifest_lock():
        manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
        entries = manifest['functions']
        existing = [item for item in entries
                    if item['address'].lower() == '0x%x' % address]
        if existing and not args.replace:
            print('already registered')
            return 0
        if args.replace:
            if not existing:
                print('--replace: %#x is not registered' % address)
                return 1
            current = existing[0]
            if current['symbol'] != args.symbol or int(current['size']) != args.size:
                print('--replace: symbol or size differs from the registered entry')
                return 1
            # keep every other field of the entry; only the build changes
            current['variants'] = entry['variants']
            current['handwritten'] = True
        else:
            entries.append(entry)
        entries.sort(key=lambda item: int(item['address'], 16))
        temporary = MANIFEST.with_suffix('.json.tmp')
        # bytes, so the manifest keeps LF line endings on Windows
        temporary.write_bytes((json.dumps(manifest, indent=1) + '\n').encode('utf-8'))
        # Windows refuses the rename while another process (a gate run in
        # another session) has the manifest open for reading; retry.
        for attempt in range(150):
            try:
                os.replace(temporary, MANIFEST)
                break
            except PermissionError:
                if attempt == 149:
                    raise
                time.sleep(0.2)
    print('replaced in' if args.replace else 'registered in', MANIFEST)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
