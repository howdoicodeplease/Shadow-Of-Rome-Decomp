# Tail calls: compiler identification and the missing flag

## Symptom

Retail contains functions that end in a direct `j target` or an indirect
`jr v0` with no stack frame. Every probe compiled with the default C++ settings
ended in `jal` / `jalr v0` followed by `jr ra`, under every local build and
every `-O` level, so the families were recorded as compiler-blocked.

## Evidence in the compiler binary

`mwccps2.exe` (3.0b38-030307) has an option table at `0x55c108` with 6-byte
entries `{char *name; uint16 code;}`. `tailcall` is code `0x2e`. The
`#pragma` setter stores each option value at `0x5b5172 + code`.

The `-O3` handler at `0x437d80` sets both `schedule` (`0x2d`) and `tailcall`
(`0x2e`). The driver at `0x4370df` then decides whether to run the tail-call
pass at `0x4ae4d0`:

```
cmpb $0, 0x5b51a0      ; tailcall
je   skip
cmpb $0, 0x5b51c6      ; cplusplus
je   run
cmpb $0, 0x5b523a      ; exceptions (option 0xc8)
jne  skip
run: call 0x4ae4d0
```

So a C++ translation unit with exceptions enabled never runs the pass, even at
`-O3`. Option `0xc8` is `exceptions`, resolved from the pragma table at
`0x55c5d0`.

## Reproduction

```powershell
python decomp/tools/check_compiler.py decomp/build/toolchains/3.0b38-030307/mwccps2.exe --without-flag
# direct j : 0   tail-call codegen: no

python decomp/tools/check_compiler.py decomp/build/toolchains/3.0b38-030307/mwccps2.exe
# flags    : -O3 -Cpp_exceptions=off
# direct j : 1   tail-call codegen: YES
```

A C++ source `int f(int x) { return g(x); }` compiles to `j g; nop` with
`-Cpp_exceptions=off` and to a framed `jal` without it.

## Fingerprint

`compiler_id.py` over the corpus with the flag gives:

| Build | Matched | Bytes |
|---|---:|---:|
| 3.0b38-030307 | 570 / 574 | 21,740 |
| 3.0.3-020716 | 566 / 575 | 21,116 |
| 3.0.1-020123 | 561 / 575 | 20,688 |
| matching-cc | 560 / 574 | 20,708 |
| 3.0-011126 | 558 / 571 | 20,556 |
| 3.0.1b119 | 454 / 566 | 14,664 |
| 2.4-001213 | 355 / 575 | 8,728 |

The retail toolchain is therefore the build already in the tree:

```
mwccps2.exe 3.0b38-030307
-O3 -Cpp_exceptions=off -sdatathreshold=0
```

## Consequences

* Direct tails (`j target`), indirect tails (`jr v0` through a table) and the
  gp-relative dispatcher family are all C-recoverable.
* `recover_dispatchers.py` recovers the 24-52 byte dispatcher templates
  automatically and verifies each result before registering it.
* The assembly track is now only a temporary fallback for the few larger
  tail-call bodies not yet converted; it is no longer a compiler limitation.
