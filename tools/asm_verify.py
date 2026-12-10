"""Gate for the assembly transcription corpus.

Assembles every source in `decomp/config/asm-functions.json`, links it at its
retail address and compares the bytes.  Assembly entries are transcriptions of
the retail code, not C decompilation; this gate proves they reassemble exactly.

    python decomp/tools/asm_verify.py
    python decomp/tools/asm_verify.py --jobs 16

Verified byte sequences are cached under decomp/build/asm-cache, keyed by the
assembly source, address/symbol/size, assembler and linker.  Use --no-cache for
a cold reassembly.
"""

import argparse
import concurrent.futures
import hashlib
import json
import subprocess
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(DECOMP / 'build'))

from match import Elf  # noqa: E402

MANIFEST = DECOMP / 'config' / 'asm-functions.json'
ASM = DECOMP / 'build' / 'toolchains' / '3.0b38-030307' / 'asm_r5900_elf.exe'
LINKER = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / \
    'mips64r5900el-ps2-elf-ld.bfd.exe'
ELF_PATH = DECOMP.parent / 'SLES_529.50'
CACHE_VERSION = 'asm-v1'


def sha256_file(path):
    digest = hashlib.sha256()
    with path.open('rb') as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b''):
            digest.update(chunk)
    return digest.hexdigest()


def verify(entry, retail, cache_dir, asm_digest, linker_digest):
    address = int(entry['address'], 16)
    size = int(entry['size'])
    source = DECOMP / entry['source'][3:]
    if not source.exists():
        return {'address': entry['address'], 'error': 'missing source', 'hit': False}
    source_digest = sha256_file(source)
    cache_file = None
    if cache_dir is not None:
        material = '\0'.join((
            CACHE_VERSION, str(source.resolve()), source_digest,
            entry['address'], str(size), entry['symbol'],
            asm_digest, linker_digest,
        )).encode()
        cache_file = cache_dir / (hashlib.sha256(material).hexdigest() + '.bin')
        if cache_file.is_file():
            actual = cache_file.read_bytes()
            if len(actual) == size:
                return {'address': entry['address'],
                        'match': actual == retail.code(address, size), 'hit': True}
    with tempfile.TemporaryDirectory(prefix='asm-verify-') as folder:
        folder = Path(folder)
        obj = folder / 'function.o'
        assembled = subprocess.run(
            [str(ASM), '-endian', 'little', '-nodebug', '-o', str(obj), str(source)],
            capture_output=True, text=True)
        if assembled.returncode and not (obj.exists() and 'Error:' not in assembled.stdout):
            return {'address': entry['address'], 'error': 'assemble', 'hit': False}
        out = folder / 'function.elf'
        linked = subprocess.run(
            [str(LINKER), '-m', 'elf32lr5900', '-Ttext', '0x%x' % address,
             '-e', entry['symbol'], '-o', str(out), str(obj)],
            capture_output=True, text=True)
        if linked.returncode and not out.exists():
            return {'address': entry['address'], 'error': 'link', 'hit': False}
        actual = Elf(str(out)).code(address, size)
    if cache_file is not None:
        try:
            cache_dir.mkdir(parents=True, exist_ok=True)
            handle = tempfile.NamedTemporaryFile(
                dir=cache_dir, suffix='.tmp', delete=False)
            handle.write(actual)
            handle.close()
            Path(handle.name).replace(cache_file)
        except OSError:
            try:
                Path(handle.name).unlink(missing_ok=True)
            except (NameError, OSError):
                pass
    return {'address': entry['address'],
            'match': actual == retail.code(address, size), 'hit': False}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--cache-dir', type=Path,
                        default=DECOMP / 'build' / 'asm-cache')
    parser.add_argument('--no-cache', action='store_true')
    args = parser.parse_args(argv)
    payload = json.loads(MANIFEST.read_text(encoding='utf-8'))
    entries = payload['functions']
    by_address = {entry['address']: entry for entry in entries}
    cache_dir = None if args.no_cache else args.cache_dir
    asm_digest = sha256_file(ASM)
    linker_digest = sha256_file(LINKER)
    retail = Elf(str(ELF_PATH))
    failures = []
    matched = 0
    bytes_matched = 0
    hits = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        outcomes = pool.map(
            lambda entry: verify(entry, retail, cache_dir, asm_digest, linker_digest),
            entries)
        for outcome in outcomes:
            hits += bool(outcome.get('hit'))
            if outcome.get('match'):
                matched += 1
                bytes_matched += int(by_address[outcome['address']]['size'])
            else:
                failures.append(outcome)
    print('assembly verified %d of %d, %d bytes' % (matched, len(entries), bytes_matched))
    print('assembly cache hits: %d' % hits)
    for failure in failures[:10]:
        print(' ', failure)
    return 0 if not failures else 1


if __name__ == '__main__':
    raise SystemExit(main())
