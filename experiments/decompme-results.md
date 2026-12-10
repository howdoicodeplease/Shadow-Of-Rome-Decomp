# decomp.me compiler fingerprints

Run date: 2026-11-20.

## Correction (2026-11-20, later the same day)

An earlier version of this note claimed that every available `mwcps2` build
matched `gp_dispatch` 700/700 with `-G8`, and that `-G8` was therefore the
missing ingredient. **That was wrong.**

`-G8` is not accepted by any `mwcps2` binary shipped in the decomp.me compiler
set, including the one decomp.me runs. When compilation fails, decomp.me
returns `success: false` and still reports a diff whose `current_score` equals
`max_score`. Reading only `current_score`/`max_score` therefore turns a failed
compile into an apparent perfect match. Every `700/700` and `1300/1300` row in
the earlier table was a compile failure, not a match.

`decomp/tools/decompme_matrix.ps1` now prints `success=` and the compiler
output, so this cannot recur.

## Retail evidence

- `.comment`: `MW MIPS C Compiler (2.4.1.01)`
- DWARF producer: `MW MIPS C Compiler`
- Source paths:
  - `C:\Program Files\Metrowerks\CodeWarrior\PS2 Support\gcc_wrapper.c`
  - `C:\Program Files\Metrowerks\CodeWarrior\PS2 Support\Runtime\Sources\CPP_Support\mwUtils_PS2.c`
  - `C:\sce300\EE\lib\crt0.s`
- Assembler string: `Metrowerks MW GAS R5900 Assembler`
- `.reginfo` declares `$gp = 0x004b8a70`

The local `mwcps2-2.4-001213` binary reports:

```
Version 2.4 (Engineering Build 0017)
Runtime Built: Dec 13 2000 10:37:30
```

and contains the exact output string `MW MIPS C Compiler (2.4.1.01)`. It is
byte-identical to the binary decomp.me uses for `mwcps2-2.4-001213`
(sha256 prefix `98d3fb6fc362c6b2`).

## The gp-dispatch case

`Ctrl01_prog` at `0x29f830`:

```
lbu   v1,20(a0)
addiu v0,gp,-31856
sll   v1,v1,2
addu  v0,v0,v1
lw    v0,0(v0)
jr    v0
nop
```

`gp - 31856 = 0x4b0e00`. The six words there are `0x29f810`, `0x29f7f0`,
`0x29fb20`, `0x29fb10`, `0x29f940`, `0x29f850` - six code addresses, i.e. a
compiler-generated jump table, not a table of data pointers. So the retail
construct is a `switch`, and `jr v0` is a jump through that table.

### Sources probed

- `decomp/experiments/cases/gp_dispatch.cpp` - `switch`-free tail call through
  an `extern` function-pointer table, declared `__attribute__((section(".sdata")))`
- `decomp/experiments/cases/switch_probe.cpp` - a real 6-case `switch`

### Results, `-O3`, corrected

| Compiler | success | Score | Emitted table base |
| --- | --- | ---: | --- |
| `mwcps2-2.3-991202` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-2.3.3-000906` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-2.4-001213` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-3.0-011126` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-3.0.1-020123` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-3.0.3-020716` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-3.0b22-020926` | true | 110 / 700 | `lui`/`addiu` absolute |
| `mwcps2-3.0b38-030307` | true | 110 / 700 | `lui`/`addiu` absolute |

`-G8` on any of them:

```
### mwccps2.exe Usage Error:
#   Unknown option 'G8'
```

So compiler version does not explain the difference. Every available build,
from 2.3 through 3.0.3, compiles the same source to an absolute table base.

## What the local build can and cannot do

Local probes with `3.0-011126` (the 2.4 binary is FLEXlm-blocked for compiling):

- `extern fn tbl[64] __attribute__((section(".sdata")));` **does** produce
  `addiu v0,gp,0` with `R_MIPS_GPREL16`, for any object size.
- A compiler-generated `switch` jump table **always** lands in `.rodata` and is
  addressed with `R_MIPS_HI16`/`R_MIPS_LO16`, regardless of `-sdatathreshold`
  (0, 8, 64, 4096), `-str noreadonly`, `-O2`/`-O3`/`-O4`, or C vs C++.
- `-sdatathreshold` is a **linker** option on the driver; the compiler binary
  does not contain the string at all outside the driver's ELF-linker help, and
  passing it with `-c` changes nothing.
- This build does not tail-call an indirect call, so the `jr v0` shape cannot
  come from `tbl[i](p)` either.

The retail table sits inside the declared gp window, so the retail build put
compiler-generated jump tables somewhere gp-addressable. No available
`mwcps2` build does that. The remaining explanations are a retail-only
`2.4.1.01` release build and/or CodeWarrior linker relaxation performed by
`mwldps2.exe`, which the 2.4 tarball ships but FLEXlm blocks.

## Reproduce

```powershell
pwsh -NoProfile -File decomp/tools/decompme_matrix.ps1 `
    -CompilerList '["mwcps2-2.4-001213","mwcps2-3.0-011126"]' `
    -FlagSets '["-O3","-O3 -G8"]' `
    -TargetFile decomp/experiments/cases/gp_dispatch.s `
    -SourceFile decomp/experiments/cases/gp_dispatch.cpp
```

Use `pwsh` (PowerShell 7). Windows PowerShell 5.1 hangs on the same API calls.
Always read `success`; a failed compile reports `current_score == max_score`.
