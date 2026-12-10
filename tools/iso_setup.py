"""Build and verify the decomp from your own copy of the game.

    python -B decomp/tools/iso_setup.py "D:\\path\\to\\Shadow of Rome.iso"

Or double-click `Build from ISO.cmd` (or drop the ISO onto it).

Steps:
  1. check the ISO is Shadow of Rome (Europe, Australia), SLES-52950;
  2. read SLES_529.50 out of the ISO (pure Python ISO 9660 reader) and check
     its SHA-256; it is written next to the `decomp` folder, never inside the
     repository;
  3. fetch the public toolchains (decomp.me CodeWarrior archives, ps2dev
     binutils, two MSYS2 runtime DLLs) into decomp/build/toolchains and check
     that each compiler runs;
  4. rebuild every C function and every assembly range and compare each one,
     byte for byte, with the retail executable.

No game data is bundled or downloaded: the executable comes only from the
ISO you supply. CodeWarrior releases that need a FLEXlm licence will not run
as published; supply your own working installation with --toolchains.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
import tarfile
import tempfile
import time
import urllib.request
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
ROOT = DECOMP.parent
TOOLCHAINS = DECOMP / 'build' / 'toolchains'
DOWNLOADS = TOOLCHAINS / 'downloads'
WORK = DECOMP / 'build' / 'iso-build'

GAME = 'Shadow of Rome (Europe, Australia) (En,Fr,De,Es,It), SLES-52950'
BOOT = 'SLES_529.50'
ISO_SHA1 = 'fd9e175b604e41d298d2b9996dedc44b31e18c3f'
ISO_SIZE = 4693753856
ELF_SHA256 = '7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10'
CNF_SHA256 = 'c3114a9d3383be4d4fbd994870bffb0d749790188b915ae7df475e99efc6b828'

DECOMPME = 'https://github.com/decompme/compilers/releases/download/compilers/'
# local folder -> (decomp.me asset, sha256 of mwccps2.exe)
COMPILERS = {
    '3.0b38-030307': ('mwcps2-3.0b38-030307.tar.gz',
                      'acf1088553362dddef7eee2d269848b03208e29fd26caa441848e57b6299786a'),
    'mwcps2-3.0b50-030527': ('mwcps2-3.0b50-030527.tar.gz',
                             'c96f7ff4617048b0d882a98858d029e71adb98abd4aea46ab891516f26cc88e0'),
    '3.0-011126': ('mwcps2-3.0-011126.tar.gz',
                   '0e16a5d6205101f840f85c02664f21cd63b39a0dec2dff417b3a61b4477f0e00'),
    'mwcps2-3.0.1-020123': ('mwcps2-3.0.1-020123.tar.gz',
                            '488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8'),
}
PS2DEV = ('https://github.com/ps2dev/ps2dev/releases/download/latest/'
          'ps2dev-windows-latest.tar.gz',
          '0340d272ce5e6f9d41a038bffa63dc4b916278999c98144b62196b80d14087ff')
BINUTILS = ['mips64r5900el-ps2-elf-ld.bfd.exe', 'mips64r5900el-ps2-elf-objdump.exe',
            'mips64r5900el-ps2-elf-readelf.exe']
MSYS2 = 'https://repo.msys2.org/mingw/mingw32/'
DLLS = {  # dll -> (package, package sha256)
    'libgcc_s_dw2-1.dll': ('mingw-w64-i686-gcc-libs-15.2.0-9-any.pkg.tar.zst',
                           '39dea5a0361b3d13d409b02d3dc360a000b3260102925c2c45c7eac46fc32f20'),
    'libzstd.dll': ('mingw-w64-i686-zstd-1.5.7-2-any.pkg.tar.zst',
                    'e31d4194702b12f83b7b27b03fe4a68a5c2edc63dc4bd4689ab9d5a7bd8e5fff'),
}


class SetupError(Exception):
    pass


def say(text=''):
    print(text, flush=True)


def step(number, text):
    say()
    say('[%d/4] %s' % (number, text))


def sha(path, algorithm='sha256', label=None):
    digest = hashlib.new(algorithm)
    size = path.stat().st_size
    done, last = 0, 0.0
    with path.open('rb') as handle:
        while True:
            block = handle.read(8 << 20)
            if not block:
                break
            digest.update(block)
            done += len(block)
            if label and time.time() - last > 0.5:
                last = time.time()
                print('\r      %s %3d%%' % (label, done * 100 // max(size, 1)), end='', flush=True)
    if label:
        print('\r      %s 100%%' % label, flush=True)
    return digest.hexdigest()


# ----------------------------------------------------------------- ISO 9660

def iso_root_files(handle):
    """Map upper-case root file names to (offset, size)."""
    handle.seek(16 * 2048)
    for _ in range(32):
        descriptor = handle.read(2048)
        if len(descriptor) < 2048 or descriptor[1:6] != b'CD001':
            break
        if descriptor[0] == 1:
            break
        if descriptor[0] == 255:
            raise SetupError('no ISO 9660 primary volume descriptor')
    else:
        raise SetupError('no ISO 9660 primary volume descriptor')
    if descriptor[0] != 1 or descriptor[1:6] != b'CD001':
        raise SetupError('this file is not a disc image (no ISO 9660 volume)')
    block_size = struct.unpack_from('<H', descriptor, 128)[0]
    root = descriptor[156:190]
    extent, length = struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0]
    handle.seek(extent * block_size)
    data = handle.read(length)
    files, position = {}, 0
    while position < len(data):
        size = data[position]
        if size == 0:  # records never cross a sector; skip to the next one
            position = (position // block_size + 1) * block_size
            continue
        record = data[position:position + size]
        position += size
        name_length = record[32]
        name = record[33:33 + name_length].decode('ascii', 'replace').upper()
        if record[25] & 2 or name in ('\x00', '\x01'):
            continue
        name = name.split(';', 1)[0]
        files[name] = (struct.unpack_from('<I', record, 2)[0] * block_size,
                       struct.unpack_from('<I', record, 10)[0])
    return files


def iso_read(handle, files, name):
    if name not in files:
        raise SetupError('%s is not on this disc' % name)
    offset, size = files[name]
    handle.seek(offset)
    data = handle.read(size)
    if len(data) != size:
        raise SetupError('the ISO is truncated (could not read %s)' % name)
    return data


def check_iso(iso, skip_hash):
    step(1, 'Checking the disc image')
    if not iso.is_file():
        raise SetupError('file not found: %s' % iso)
    say('      %s' % iso)
    with iso.open('rb') as handle:
        files = iso_root_files(handle)
        config = iso_read(handle, files, 'SYSTEM.CNF')
        boot = BOOT in config.decode('ascii', 'replace').upper()
        if not boot:
            raise SetupError('this disc boots %r, not %s. This decomp needs %s.'
                             % (config.decode('ascii', 'replace').strip(), BOOT, GAME))
        elf = iso_read(handle, files, BOOT)
    if hashlib.sha256(elf).hexdigest() != ELF_SHA256:
        raise SetupError('%s on this disc is a different build (another region or '
                         'revision). This decomp needs %s.' % (BOOT, GAME))
    say('      boot file %s: correct game, region and revision' % BOOT)
    if skip_hash:
        say('      whole-image hash skipped (--skip-iso-hash)')
    elif iso.stat().st_size != ISO_SIZE:
        say('      note: image size differs from the reference dump; only the')
        say('      executable is used, and it matches, so this is fine')
    else:
        digest = sha(iso, 'sha1', 'hashing image')
        say('      image %s the reference dump (SHA-1 %s)'
            % ('matches' if digest == ISO_SHA1 else 'differs from', digest[:12]))
    return elf, config


def place_executable(elf):
    target = ROOT / BOOT
    if target.exists() and hashlib.sha256(target.read_bytes()).hexdigest() == ELF_SHA256:
        say('      %s already in place: %s' % (BOOT, target))
        return
    target.write_bytes(elf)
    say('      wrote %s (outside the repository, never committed)' % target)


# --------------------------------------------------------------- toolchains

def download(url, name, expected=None):
    DOWNLOADS.mkdir(parents=True, exist_ok=True)
    target = DOWNLOADS / name
    for candidate in (target, TOOLCHAINS / name):
        if candidate.is_file() and (not expected or sha(candidate) == expected):
            return candidate
    say('      downloading %s' % name)
    partial = target.with_suffix(target.suffix + '.part')
    curl = shutil.which('curl')
    if curl:  # curl.exe uses the Windows certificate store; Python's can be stale
        if subprocess.run([curl, '-fL', '--retry', '3', '-#', '-o', str(partial), url]).returncode:
            partial.unlink(missing_ok=True)
            raise SetupError('download failed: %s' % url)
    else:
        fetch(url, partial)
    if expected and sha(partial) != expected:
        partial.unlink()
        raise SetupError('%s did not match its pinned SHA-256; the upstream file '
                         'changed. Try again later or report it.' % name)
    partial.replace(target)
    return target


def fetch(url, partial):
    request = urllib.request.Request(url, headers={'User-Agent': 'decomp-setup'})
    with urllib.request.urlopen(request, timeout=60) as response, partial.open('wb') as out:
        total = int(response.headers.get('Content-Length') or 0)
        done, last = 0, 0.0
        while True:
            block = response.read(1 << 20)
            if not block:
                break
            out.write(block)
            done += len(block)
            if total and time.time() - last > 0.5:
                last = time.time()
                print('\r      %5.1f / %.1f MB' % (done / 1e6, total / 1e6), end='', flush=True)
    if total:
        print('\r      %5.1f / %.1f MB' % (done / 1e6, total / 1e6), flush=True)


def smoke(compiler):
    """Return None when the compiler builds a tiny file, else its error text."""
    with tempfile.TemporaryDirectory() as temp:
        source = Path(temp) / 't.c'
        source.write_text('int f(int a) { return a + 1; }\n')
        result = subprocess.run([str(compiler), '-c', '-O3', str(source), '-o',
                                 str(Path(temp) / 't.o')], capture_output=True,
                                text=True, cwd=temp, timeout=60)
        if result.returncode == 0 and (Path(temp) / 't.o').is_file():
            return None
        return (result.stdout + result.stderr).strip()


def install_compiler(folder, own):
    asset, exe_sha = COMPILERS[folder]
    target = TOOLCHAINS / folder
    exe = target / 'mwccps2.exe'
    if own:  # the user's own installation wins over the published archive
        for candidate in (own / folder, own / asset.replace('.tar.gz', ''), own):
            if (candidate / 'mwccps2.exe').is_file() and \
                    sha(candidate / 'mwccps2.exe') == exe_sha:
                shutil.copytree(candidate, target, dirs_exist_ok=True)
                say('      %s: copied from %s' % (folder, candidate))
                break
    if not exe.is_file():
        archive = download(DECOMPME + asset, asset)
        target.mkdir(parents=True, exist_ok=True)
        with tarfile.open(archive) as bundle:
            bundle.extractall(target, filter='data')
    if sha(exe) != exe_sha:
        raise SetupError('%s is not the expected compiler build' % exe)
    error = smoke(exe)
    if error is None:
        say('      %s: ok' % folder)
        return None
    if 'License' in error or 'license' in error:
        return folder
    raise SetupError('%s does not run:\n%s' % (exe, error[-600:]))


def install_binutils():
    bindir = TOOLCHAINS / 'ps2dev' / 'ee' / 'bin'
    bindir.mkdir(parents=True, exist_ok=True)
    if not all((bindir / name).is_file() for name in BINUTILS):
        archive = download(*PS2DEV[:1], 'ps2dev-windows-latest.tar.gz', PS2DEV[1])
        say('      unpacking binutils')
        wanted = {'ps2dev/ee/bin/' + name for name in BINUTILS}
        with tarfile.open(archive) as bundle:
            for member in bundle:
                if member.name in wanted:
                    with bundle.extractfile(member) as src, \
                            (bindir / Path(member.name).name).open('wb') as out:
                        shutil.copyfileobj(src, out)
    for dll, (package, digest) in DLLS.items():
        if (bindir / dll).is_file():
            continue
        archive = download(MSYS2 + package, package, digest)
        with tempfile.TemporaryDirectory() as temp:
            tar = Path(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'tar.exe')
            tar = str(tar) if tar.is_file() else shutil.which('tar') or 'tar'
            result = subprocess.run([tar, '-xf', str(archive), '-C', temp,
                                     'mingw32/bin/' + dll], capture_output=True, text=True)
            if result.returncode:
                raise SetupError('could not unpack %s (needs a tar with zstd support, '
                                 'as in Windows 10 1803+):\n%s' % (package, result.stderr))
            shutil.copy2(Path(temp) / 'mingw32' / 'bin' / dll, bindir / dll)
    result = subprocess.run([str(bindir / BINUTILS[0]), '--version'],
                            capture_output=True, text=True)
    if result.returncode:
        raise SetupError('the PS2 linker does not run:\n%s' % result.stderr)
    say('      ps2dev binutils: ok (%s)' % result.stdout.splitlines()[0])


def install_toolchains(own):
    step(3, 'Setting up the toolchains')
    install_binutils()
    unlicensed = [folder for folder in COMPILERS if install_compiler(folder, own)]
    matching = TOOLCHAINS / 'matching-cc' / 'mwccps2.exe'
    if not matching.is_file():
        subprocess.run([sys.executable, '-B', str(DECOMP / 'tools' / 'matching_cc.py'),
                        '--build-driver'], check=True, capture_output=True)
    say('      matching-cc driver: ok')
    if unlicensed:
        raise SetupError(
            'These CodeWarrior releases, as published on decomp.me, stop at a FLEXlm '
            'licence check:\n        %s\n'
            '      Install your own working copy of each and run again with\n'
            '        --toolchains "C:\\path\\to\\folder"\n'
            '      (the folder may hold one subfolder per release, named as above).'
            % '\n        '.join(unlicensed))


# -------------------------------------------------------------------- build

def build(jobs):
    step(4, 'Building every function and comparing it with the retail executable')
    WORK.mkdir(parents=True, exist_ok=True)
    state = WORK / 'results.json'
    state.unlink(missing_ok=True)
    manifest = json.loads((DECOMP / 'config' / 'retail-functions.json').read_text(encoding='utf-8'))
    missing = [entry for entry in manifest['functions']
               if not (DECOMP / entry['variants'][0]['source'][3:]).is_file()]
    say('      C functions (the first run takes a few minutes)...')
    result = subprocess.run(
        [sys.executable, '-B', 'decomp/tools/run_matches.py',
         'decomp/config/retail-functions.json', '--attempts', '3', '--seconds', '2400',
         '--state', str(state), '--jobs', str(jobs)],
        cwd=ROOT, capture_output=True, text=True)
    (WORK / 'run_matches.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    try:
        summary = json.loads(result.stdout[result.stdout.index('{'):])
    except ValueError:
        raise SetupError('the C build failed; see %s' % (WORK / 'run_matches.log'))
    sources = summary.get('ranges_with_candidate_sources', 0)
    verified = summary.get('verified_ranges', 0)
    failed = sources - verified + summary.get('errored_ranges', 0) - len(missing)
    say('      C functions byte-identical: %d of %d with sources (%.2f%% of the %d '
        'functions in the game)' % (verified, sources, summary.get('verified_range_percent', 0),
                                    summary.get('total_ranges', 0)))
    say('      assembly ranges...')
    asm = subprocess.run([sys.executable, '-B', 'decomp/tools/asm_verify.py', '--jobs', str(jobs)],
                         cwd=ROOT, capture_output=True, text=True)
    (WORK / 'asm_verify.log').write_text(asm.stdout + asm.stderr, encoding='utf-8')
    line = next((l for l in asm.stdout.splitlines() if l.startswith('assembly verified')), None)
    say('      %s' % (line or 'assembly check failed; see %s' % (WORK / 'asm_verify.log')))
    ok = failed == 0 and asm.returncode == 0 and line
    say()
    if missing:
        say('NOTE: %d registered function(s) have no source in the repository yet, '
            'so they were not built:' % len(missing))
        for entry in missing:
            say('        %s %s' % (entry['address'], entry['variants'][0]['source'][3:]))
    if ok and not missing:
        say('SUCCESS: every function rebuilds byte for byte identical to %s.' % BOOT)
    elif ok:
        say('SUCCESS for every function whose source is in the repository.')
    else:
        say('MISMATCH: some functions did not match. Logs are in %s' % WORK)
    return 0 if ok and not missing else 1


def pick_iso():
    try:
        import tkinter
        from tkinter import filedialog
        window = tkinter.Tk()
        window.withdraw()
        path = filedialog.askopenfilename(
            title='Select your Shadow of Rome (Europe) disc image',
            filetypes=[('Disc images', '*.iso *.bin *.img'), ('All files', '*.*')])
        window.destroy()
        if path:
            return Path(path)
    except Exception:
        pass
    typed = input('Path to your Shadow of Rome (Europe) ISO: ').strip().strip('"')
    return Path(typed) if typed else None


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('iso', nargs='?', type=Path, help='your disc image')
    parser.add_argument('--toolchains', type=Path,
                        help='folder with your own working CodeWarrior installations')
    parser.add_argument('--skip-iso-hash', action='store_true',
                        help='skip hashing the whole image (the executable is still checked)')
    parser.add_argument('--setup-only', action='store_true', help='stop before the build')
    parser.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2)))
    args = parser.parse_args(argv)

    say('Shadow of Rome decomp: build from your own disc')
    try:
        if sys.version_info < (3, 12):
            raise SetupError('Python 3.12 or newer is needed (found %s)' % sys.version.split()[0])
        if os.name != 'nt':
            raise SetupError('the CodeWarrior toolchain is Windows-only; run this on Windows')
        if DECOMP.name != 'decomp':
            raise SetupError('the repository folder must be named "decomp" (it is "%s"); '
                             'clone it as  git clone <url> decomp' % DECOMP.name)
        if len(str(DECOMP)) > 40:
            raise SetupError('the folder path is too long for the 2003 CodeWarrior assembler '
                             '(it cuts file paths at 127 characters):\n        %s\n'
                             '      Move the decomp folder somewhere short, such as C:\\sor\\decomp, '
                             'and run again.' % DECOMP)
        iso = args.iso or pick_iso()
        if not iso:
            raise SetupError('no disc image given')
        elf, _ = check_iso(iso, args.skip_iso_hash)
        step(2, 'Extracting the game executable')
        place_executable(elf)
        # The assembly corpus is retail code, so it is not in the repository:
        # regenerate it from the executable just extracted.
        subprocess.run([sys.executable, '-B', str(DECOMP / 'tools' / 'asm_generate.py')],
                       check=True)
        install_toolchains(args.toolchains)
        if args.setup_only:
            say('\nSetup done (--setup-only).')
            return 0
        return build(args.jobs)
    except SetupError as error:
        say('\nERROR: %s' % error)
        return 2
    except (OSError, subprocess.SubprocessError) as error:
        say('\nERROR: %s' % error)
        return 2


if __name__ == '__main__':
    sys.exit(main())
