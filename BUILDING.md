# Building from your own disc

This repository holds no game data. To build it you need your own copy of
**Shadow of Rome (Europe, Australia) (En,Fr,De,Es,It)**, product SLES-52950,
as an ISO image. Other regions and revisions have a different executable and
are refused.

## Quick start (Windows)

1. Install [Python 3.12 or newer](https://www.python.org/downloads/) and tick
   "Add python.exe to PATH".
2. Clone into a short path, in a folder named `decomp`:

   ```powershell
   git clone <repository url> C:\sor\decomp
   ```

   The 2003 CodeWarrior assembler cannot open paths longer than 127
   characters, so the `decomp` folder's own path must be 40 characters or
   less. The folder must be called `decomp`.
3. Double-click `Build from ISO.cmd` and pick your ISO, or drag the ISO onto
   it. The same from a terminal:

   ```powershell
   python -B C:\sor\decomp\tools\iso_setup.py "D:\Games\Shadow of Rome.iso"
   ```

## What it does

1. **Checks the disc.** Reads `SYSTEM.CNF` and `SLES_529.50` straight out of
   the ISO and checks the executable's SHA-256 (`7d613325…`). The whole image
   is also hashed and compared with the reference dump (SHA-1 `fd9e175b…`);
   a different image with the right executable is accepted with a note.
   `--skip-iso-hash` skips the slow whole-image hash.
2. **Extracts the executable** to `SLES_529.50` next to the `decomp` folder
   (for `C:\sor\decomp`, that is `C:\sor\SLES_529.50`), outside the
   repository, so it is never committed.
3. **Sets up the toolchains** in `decomp/build/toolchains` (git-ignored):
   - CodeWarrior for PS2 3.0b38, 3.0b50, 3.0-011126 and 3.0.1-020123 from the
     [decomp.me compilers release](https://github.com/decompme/compilers/releases/tag/compilers);
   - PS2 binutils (`ld`, `objdump`, `readelf`) from the
     [ps2dev release](https://github.com/ps2dev/ps2dev/releases/tag/latest)
     (a 270 MB download, of which three files are kept) and two MinGW runtime
     DLLs from MSYS2;
   - the project's own `matching-cc` driver (`tools/matching_cc.py`).

   Downloads are checked against pinned SHA-256 values and kept in
   `build/toolchains/downloads`, so a rerun does not download again. Each
   compiler is test-run on a one-line file.
4. **Builds and verifies.** Every registered C function is compiled, linked
   at its retail address and compared byte for byte with the retail
   executable (`tools/run_matches.py`), then every assembly range
   (`tools/asm_verify.py`). The first run takes about three minutes on 12
   cores. Logs go to `decomp/build/iso-build/`.

The last line says `SUCCESS` or `MISMATCH`. Exit codes: 0 everything
matched, 1 something did not match or was not built, 2 setup error.

## CodeWarrior licence check

You need a working CodeWarrior for PS2 3.0b38 and 3.0b50. Together they
build most of the game, and this repository does not supply them.

The decomp.me archives of those two releases stop at a FLEXlm licence check
when run as published ("License check failed: Cannot find license file").
The launcher does not work around that, and how you get a working copy is up
to you. Once you have one, point the launcher at it:

```powershell
python -B C:\sor\decomp\tools\iso_setup.py "D:\Games\Shadow of Rome.iso" --toolchains "D:\CodeWarrior"
```

The folder may hold one subfolder per release, named like
`decomp/build/toolchains` (`3.0b38-030307`, `mwcps2-3.0b50-030527`, ...).
A copy is only used when its `mwccps2.exe` is the exact expected build.

## Options

| Option | Effect |
| --- | --- |
| `--toolchains DIR` | use your own CodeWarrior installations |
| `--skip-iso-hash` | skip the whole-image hash (the executable is still checked) |
| `--setup-only` | stop after setting up, before the build |
| `--jobs N` | parallel builds (default: all CPUs) |
