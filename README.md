# Shadow of Rome executable analysis

This directory contains read-only ELF and legacy DWARF analysis tools and a generic linked-function byte verifier. It uses Python 3.12 and its standard library. Run the commands from the parent directory. The supplied disc files remain in place.

**Bring your own game.** This repository contains no game data, no retail code and no compilers. Clone it into a folder named `decomp` and run `python -B decomp/tools/iso_setup.py <your ISO>` to extract `SLES_529.50` next to it, fetch the public toolchains and verify the build. The assembly transcriptions under `src/asm/` are copies of retail code, so they are not tracked: `iso_setup.py` generates them, or run `python -B decomp/tools/asm_generate.py` yourself once `SLES_529.50` sits next to the `decomp` folder.

## Live matching diff

Run the equip-pair pilot with the existing CodeWarrior and R5900 objdump tools.
Edit the equip-hand draft and both comparisons update on save. The second
build substitutes `Pl_move_equip_back` and its callee at the retail addresses.

```powershell
python -B decomp/tools/live_diff.py --watch --source decomp/build/pl-common-pilot/shared-family-transfer/explicit.cpp
```

Omit `--watch` for a single build. Exit codes are 0 for exact, 1 for a byte
difference, and 2 for a build or comparison error. Use `--address`, `--size`
and `--symbol` together to diff a different function. Pass additional linker
definitions with `--defsym NAME=VALUE` and add watched dependencies with
`--watch-file PATH`.

For an explicit function target, add `--checkpoint ADDRESS:SIZE` to track
an instruction block across rebuilds. For example, `--checkpoint 0x2a2c50:52`
tracks the decoder's table-walk loop. The option is repeatable and reports an
exact match at the retail address, a uniquely moved block, an ambiguous
match, or a missing block. Checkpoints also appear in `--json` output.
The exit code still reflects the whole function.

Add `--mismatch-window 64` to rank 64-instruction windows by positional
differences. JSON output includes counts for changed register operands,
other operand changes, and opcode or length differences, plus the number
of mnemonics that align within each window. These counts guide inspection
and do not change the byte-match result.

Use `--commutative-diff` to count instructions whose only encoding change
is an exchange of source registers in a supported commutative R5900
operation. The JSON report includes both instruction words and each address.

For the pinned decoder draft, `--decoder-schedule` applies the experimental
Huffman scheduling pass to the temporary linked candidate before comparison.
The pass requires the expected function address, size, symbol, and SHA-256
of the compiled function. It rewrites three bit-read sequences and reorders
the source registers of nine commutative `addu` instructions. It also
exchanges two temporary destinations in the literal frequency lookup and
two temporary row addresses in the compaction loop. It also reschedules the
fast-path address setup and replaces the general-case move-to-front entry
sequence on the pinned build.
The pass also adjusts the selector decoder's stack-buffer addressing and
the move-to-front head update's temporary registers.
The unmodified source build has 107 differing words. With the selector init
and code-table address rewrites enabled, the post-link function matches all
9,568 retail bytes. The source-only build is still a partial match.

For a bounded search using the same compiler profile, give the existing cache
runner the draft and its retail symbol addresses. A follow-up live diff can
build the resulting equip-hand candidate against both retail functions.

```powershell
$draft = 'decomp/build/pl-common-pilot/shared-family-transfer/explicit.cpp'
python -B decomp/tools/search_batch.py --address 0x1628e0 --seed "0x1628e0=$draft" --defsym g_player_motion_flags=0x5233a4 --defsym Com_attack_equip_hand=0x1dee50 --budget 40 --max-seconds 30
```

## Matching compiler driver

The main game corpus is pinned to CodeWarrior `3.0b38-030307` with
`-O3 -Cpp_exceptions=off`. The bzip2 pilot needs its own profile. The
status notes record exact helper matches with `3.0-011126`, while the
current `decompress__FP6DState` draft builds closest with
`mwcps2-3.0.1-020123` and
`-O3 -Cpp_exceptions=off -sdatathreshold=0 -opt full`. That draft is 9,568
bytes with 209 differing instruction words. The same draft with
`3.0-011126` and `3.0b38-030307` differs by 2,154 and 2,616 words,
respectively, with those flags. These results identify a useful build
profile for the draft. An exact decoder match is still open.

Build the profile-selecting launcher from the workspace root:

```powershell
python -B decomp/tools/matching_cc.py --build-profile-driver
& 'decomp/build/toolchains/matching-profiles/mwccps2.exe' --profile=decoder -version
```

The launcher's default profile is `retail`. Pass `--profile=decoder` to
select the decoder compiler and flags. Both profiles forward compile jobs
to stock CodeWarrior. The scheduling driver below is built separately.

CodeWarrior's optimization argument order affects the current decoder draft.
The launcher emits `-opt full` before the build adapter's `-O3`. A direct
build that puts `-opt full` last produces 88 differing words where the
launcher produces 76. For direct `search_batch.py` trials with this
toolchain, append `--flag=-O3` to reproduce the launcher's instruction bytes.

Use `live_diff.py --profile retail` for the equip pilot or
`live_diff.py --profile decoder` with an explicit decoder target. The retail
live diff retains its small-data and optimization options for the equip pilot.

From the workspace root, build the Windows driver with the project's Python
interpreter and pip, then compare stock and custom output for the same source.

```powershell
python decomp/tools/matching_cc.py --build-driver
python decomp/tools/compiler_matrix.py --address 0x208c90 --compiler decomp/build/toolchains/3.0-011126/mwccps2.exe --compiler decomp/build/toolchains/matching-cc/mwccps2.exe
```

The driver forwards C/C++ compilation to the adjacent `3.0-011126` installation.
Before linking, it fills eligible unconditional branch delay slots with stores
and aligns local branch targets to eight bytes. The pass accepts stripped,
single-function leaf objects with supported instructions and metadata. Other
object layouts pass through stock. The driver reads the generated object only.
The matrix command separately compares the linked result with the retail ELF.
`ghidra_pipeline.py try` includes this compiler at `-O3` and `-O2`.
The scheduling driver also accepts the experimental `-mguard-delay` flag.
For supported leaf objects, it moves certain non-trapping immediate
instructions into empty branch delay slots when the branch does not read
their destination register. Pass it to live diff with `--flag=-mguard-delay`
and select the `matching-cc` executable with `--compiler`.

Both launchers accept the experimental `-mstack-constants` flag. It
reschedules an independent `lui` around a stack store in supported
single-function objects while keeping instruction offsets and relocations
fixed. On `area0c7_prog` at `0x3dfb90`, this reduces the 3.0-011126
driver's two differing words to zero. The retail profile already matches
this function with the manifest's flags.

## Target

| Evidence | Value | Confidence |
| --- | --- | --- |
| Boot configuration | `SLES_529.50;1`, version `1.00`, PAL | Direct from `SYSTEM.CNF` |
| Disc label | Europe, Australia, En/Fr/De/Es/It | Supplied filename |
| ELF SHA-256 | `7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10` | Measured |
| ELF size and entry | 45,579,696 bytes, `0x00100008` | Direct from file |
| ELF format | Little-endian MIPS ELF32, ET_EXEC, flags `0x20924000` | Direct from header |
| Compiler | Metrowerks CodeWarrior for PS2 | High confidence in the family. The ELF comment reads `MW MIPS C Compiler (2.4.1.01)`, and 5,971 DWARF units name MW MIPS C Compiler. A compiler that reports Version 3.0 emits the same comment, so the exact build remains unresolved. |
| Assembler | `Metrowerks MW GAS R5900 Assembler` | Direct from one DWARF compilation unit for startup |
| ABI and optimisation | ELF flags identify R5900, EABI64 and MIPS III in a little-endian ELF32 container | Header-level evidence. Exact calling convention details and per-unit optimisation flags remain unresolved. |

The local ISO's root `SYSTEM.CNF` specifies `SLES_529.50;1`, version 1.00 and PAL. The boot file read directly from that ISO matched all 45,579,696 bytes of the workspace reference. The extracted and embedded `SYSTEM.CNF` files also matched. The provenance check reads both entries through bsdtar without mounting or writing to the disc image. Its hash is for the boot ELF, with no full-image hash.

```powershell
python decomp/tools/verify_disc.py 'Shadow of Rome (Europe, Australia) (En,Fr,De,Es,It).iso' SLES_529.50 --system-cnf SYSTEM.CNF > decomp/build/retail-disc-provenance.json
```

The conventional `.symtab` and `.strtab` are empty. The executable has 39,611,108 bytes of DWARF 1-style `.debug` data and 2,094,082 bytes of associated `.line` data. The inventory decodes producer, source basename, language and PC range attributes from selected legacy records. The function context command adds selected line and type records. There are 5,456 distinct mapped function ranges covering 2,977,896 bytes after merging overlap. The count is a debug-derived inventory, with aliases sharing a range counted once.

All 5,456 mapped ranges have a compilation-unit association. The 5,971 links between adjacent unit records agree with the recorded sibling offsets. By source extension, 5,309 mapped ranges come from `.cpp`, 81 from `.c`, 63 from `.icp`, and three from `.s`. All Metrowerks compiler units have language code `0x4` (C++), including units with `.c` basenames. Startup has the separate language value `0x8000`. Treat the suffix and language code as independent evidence. In particular, the pilot needs C++ probes, and a `.c` suffix alone does not establish the frontend mode or flags.

The main load segment begins at virtual address `0x00100000` and file offset `0x100`. It contains 3,873,664 file-backed bytes in an unnamed writable/executable section and extends to 4,630,784 bytes in memory. The main section flags do not distinguish code, data and padding. A second load segment reserves 256 memory bytes at `0x05000000`. No standard ELF relocation sections were found. Global variables, jump tables, mixed code/data boundaries and precise ABI details remain to be classified.

GNU readelf 2.45.1 decodes both the retail header and the CodeWarrior probe headers as R5900, EABI64, and MIPS III. The retail flags are `0x20924000`. The CodeWarrior object and the GNU-linked probe carry `0x20924001`, with the additional `noreorder` bit. The inspector now decodes the retail `.reginfo` record, which declares `$gp = 0x004b8a70`. A signed 16-bit displacement from that base can reach `0x004b0a70` through `0x004c0a6f`. Treat this as a header-declared base for investigating small data, and check the actual register setup when interpreting individual instructions. The sample probe object and linked probe have no `.reginfo` record. The shared ABI flags narrow toolchain experiments. They do not identify the retail linker or prove a calling convention for every function.

Retail startup corroborates the declared value. Instructions at `0x00100198` and `0x001001ac` form `0x004b8a70` in `a0`, and `0x001001c0` copies it to `gp`. The read-only scanner found 3,014 load/store sites with a `gp` base across the mapped DWARF inventory and 314 distinct effective addresses under that base assumption. For example, GNU objdump independently confirms `sb v1,-28400(gp)` at `0x0012d67c`, corresponding to `0x004b1b80`. The scan recognizes selected load/store encodings. It does not follow changes to `gp`, recover object bounds or types, or count address computations outside those encodings.

```powershell
python decomp/tools/gp_references.py SLES_529.50 > decomp/build/retail-gp.json
```

The report classifies the candidate address itself by its load-segment backing. Of 314 distinct addresses, 101 are file-backed (319 instruction sites) and 213 fall in zero-fill memory (2,695 sites). The zero-fill span of the main segment starts at `0x004b1b80`. For file-backed addresses the report includes the file offset. These classifications cover the computed address and do not identify an object's size or initial value after startup. One of the 25 pilot functions contains four recognised `gp`-relative sites, so the size-stratified pilot gives limited coverage of this dependency.

The report joins each candidate address to named variable records with an exact absolute DWARF location. It found such records at 257 of the 314 candidate addresses, accounting for 2,926 of the 3,014 instruction sites. The report retains the record offset, name and recorded type for each match. A name can occur at several addresses, and a reference into the interior of an object will only match if a debug record starts at that exact address. These joins depend on the startup `gp` assumption.

The independent variable inventory reads nonzero absolute locations from global and local DWARF variable records whether or not a `gp` instruction references them. It found 8,002 records at 5,041 distinct addresses. Of those addresses, 4,507 are file-backed, 533 are zero-fill, and one is outside the ELF load segments. The last is the record for `_stack` at `0x01ff8000`. This is a debug-record inventory. Duplicate declarations can share an address, and register-relative, stack-relative, and other location expressions are outside this scan.

```powershell
python decomp/tools/variable_inventory.py SLES_529.50 > decomp/build/retail-variables.json
python decomp/tools/variable_inventory.py SLES_529.50 --address 0x4b1f4c
```

The absolute-reference scan matches adjacent `lui` and load/store instructions whose signed displacement resolves to a named variable's exact address. It found 152 sites for 66 addresses. Of the sites, 109 point to zero-fill addresses and 43 to file-backed addresses. For example, `resource_set_core` reads the address recorded for `area_prog_tbl` at a halfword load at `0x138fe4`. This scan covers adjacent instruction encodings and exact object addresses. It does not follow register values through other instructions or resolve accesses inside unnamed parts of objects.

```powershell
python decomp/tools/absolute_references.py SLES_529.50 --variables decomp/build/retail-variables.json > decomp/build/retail-absolute-references.json
```

Sony EE-GCC and SN Systems ProDG are historical alternatives. A CodeWarrior support path named `gcc_wrapper.c` appears in debug metadata and its compilation-unit producer is MW MIPS C Compiler. The versioned Metrowerks comment and producer distribution make CodeWarrior the supported first hypothesis for this ELF. For historical comparison, Ratchet & Clank's project documents use of SN GCC alongside Sony EE-GCC for different components. [OpenRAC toolchain notes](https://github.com/OpenRAC/rac1-decomp/blob/main/docs/TOOLCHAIN.md).

## Reproduce the inspection

```powershell
New-Item -ItemType Directory -Force decomp/build | Out-Null
python decomp/tools/match.py inspect SLES_529.50 > decomp/build/elf.json
python decomp/tools/dwarf1.py SLES_529.50 > decomp/build/functions.json
```

Refresh the interdependent retail analysis reports with one command. It generates the files in a temporary directory, checks that every report carries the same executable hash, and then replaces the outputs. It runs up to three independent generators concurrently by default. In one local comparison, all 15 reports matched byte for byte with `--jobs 1` and `--jobs 3`; elapsed times were 10.76 and 6.38 seconds. Use `--jobs 1` to run serially. The reviewed trace requires `--reviewed`, and full disassembly requires `--objdump`. Omit either flag if only the unattended trace or summary is needed.

```powershell
$objdump = 'decomp/build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump.exe'
python decomp/tools/refresh_analysis.py SLES_529.50 --output decomp/build --objdump $objdump --reviewed decomp/config/retail-jump-tables.json
```

The verifier accepts two statically linked MIPS ELF32 executables and looks up a sized candidate function symbol in the candidate ELF. The original range must agree with a DWARF record when a legacy `.debug` section exists. For a reference without that section, establish the boundaries independently before supplying them.

```powershell
python decomp/tools/match.py verify ORIGINAL.ELF CANDIDATE.ELF --sha256 ORIGINAL_SHA256 --address 0x100000 --size 0x10 --symbol candidate_function
```

Link the candidate at the exact original virtual address and resolve external symbols at the correct addresses. Exit status 0 means all bytes and lengths match, 1 means they differ, and 2 means verification could not run. The JSON report contains function hashes and differing instruction words at their virtual addresses. The verifier rejects relocatable objects, ELFs with relocation sections, dynamic links, and ambiguous mappings. It compares already-resolved bytes. Candidate provenance and the contents of external objects reached by the function are outside the comparison.

Pass `--objdump` to the verifier or manifest runner to annotate mismatching words with R5900 instruction text. It only invokes objdump after a byte mismatch and respects the remaining runner time budget. If disassembly fails, the raw byte comparison still determines the outcome and the report contains a diagnostic error. Decoded differences are grouped into mnemonic changes, pure stack or other memory displacement changes, other operand changes, missing words, undecoded words and identical displayed text. These categories use objdump's printed aliases and compare by original position. For example, the relocated data probe reports `lw v0,128(gp)` versus `lw v0,132(gp)` as one memory displacement change.

Use `--align` for a second view of a mismatch that aligns exact instruction words and reports inserted, deleted, or replaced blocks with addresses on both sides. It is bounded to 512 words per side and skips work if the runner's budget has expired. It is a diagnostic alignment, so repeated words can admit several valid groupings. Match status and candidate ranking still use the original byte comparison. In the mixed-float probe, three positional differences align as one insertion and one replacement.

Use `--max-diffs N` to limit the number of positional word differences printed per attempt. The report includes the total and omitted counts when entries are hidden. Ranking, attempt history, decoded difference totals and the optional alignment still use the full comparison. A limit of zero gives a count-only positional report. A truncated result remains a mismatch even when the listed differences are empty.

## Work plan and status

1. Use the ELF hash and DWARF inventory as inputs for a local analysis project. Import into Ghidra with an Emotion Engine language module. Check legacy DWARF import support against the Python inventory. Label ranges with evidence from debug records and cross-references. Classify code and data before creating a Splat configuration. [Ghidra Emotion Engine extension](https://github.com/chaoticgd/ghidra-emotionengine-reloaded).
2. Identify and pin the relevant CodeWarrior PS2 build, companion assembler, and linker. Two historical releases are present under the ignored build directory. Version 3.0 compiles the local probes, and the linker hurdle is documented below. Exact retail compiler selection and per-unit options remain open.
3. Use independently authored C/C++ fixtures with known boundaries to validate actual compilation, linking, and instruction diagnostics before connecting a build adapter. Retain source and tool hashes alongside exact byte results. A word delta can be paired with an R5900 disassembler for opcode and register explanations. [objdiff project](https://github.com/encounter/objdiff).
4. For an authorised source corpus, use the bounded build-and-verify runner below. Connect the period toolchain after independently validating it. Automated C/C++ generation and instruction decoding are outside the runner.

Five thousand four hundred and fifty retail functions are verified byte-identical against the retail executable, with recovered source for 5,450. Clean C (no inline asm outside vu0.h) covers 5,450 / 5,456 debug-derived ranges (99.8900%) and 2,964,480 / 2,977,896 debug-derived code bytes (99.5495%); the other 0 functions / 0 bytes are C with inline asm. Counting the 1,016 verified assembly ranges and deduplicating the 1011 shared ranges, combined coverage is 5,455 / 5,456 (99.9817%) and 2,976,016 / 2,977,896 bytes (99.9369%). No manifest entry is in error, and every previously verified function still verifies. The compiler is pinned: CodeWarrior 3.0b38 with `-O3 -Cpp_exceptions=off`; that flag enables the tail-call pass and is what took the tail-call families from "impossible" to C-recoverable. Of the three functions the earlier plan named as inspection targets, `set_draw_page` (`0x13d0c0`, 8 bytes) and `model_valid_check` (`0x145f00`, 12 bytes) are matched, while `_CpCB_Null` (`0x1480e0`, 12 bytes) is matched in the assembly corpus because its body is the `sync` and `ei` instructions. See the verified retail matches section for the pipeline, the evidence it produced, and the open blockers. The independently authored probes under `decomp/probes` remain the toolchain validation suite.

The recovery tool suite (`scaffold.py`, `mutate.py`, `family_clone.py`, `diffclass.py`, `finalize.py`, `work_queue.py`) is documented in `decomp/tools/WORKBENCH.md`; `finalize.py` is the one-command verify/install/register/gate/docs close-out.

## Verified retail matches

What a byte match is, and how this project meets it: a function is a byte
match when its recovered source, compiled with the pinned period compiler and
linked at the function's retail address, produces exactly the bytes of that
function in the retail executable `SLES_529.50`, every instruction word
included, with no patching afterwards. Nothing is accepted on "equivalent
behaviour" or "same instructions in another order". `finalize.py` registers a
function only after that comparison succeeds, and the gate (`run_matches.py`,
`metrics.py --verify`, `compile_all.py`, `asm_verify.py`) rebuilds every
registered function and every remaining assembly range on each run. The
project meets that definition range by range: of the 5,456 code ranges in
the executable, 5,453 are rebuilt byte-identically on every gate run, 5,448
of them from clean C (99.8%) and the rest from verified assembly or C with
inline asm. The 3 ranges not yet reproduced by any source in the repository
are the open work listed in `REMAINING_SPLIT.md`. The ranges that are
complete but are not clean C are listed, each with its reason, under
Exceptions below; each of those rebuilds to the retail bytes.

## Exceptions

The rule is: recovered source is plain C/C++, with no inline assembly outside
the shared VU0/MMI helpers in `src/include/vu0.h`. Every departure from that
rule is listed here with its reasoning, and any further one must be added to
this section before it is used.

**1. `asm("nop")` alignment pads (frozen, historical).** Sixty-five recovered sources carry at least one labelled `asm("nop")` line. Retail
8-byte aligns the branch target that follows a guarded body, and no C++ spelling
makes this build emit that pad, so for ranges that had not already verified the
generator appends `asm("nop");   // retail branch-target alignment` as the last
statement of the guarded block (`derive_stores.py --pad-alignment`). The pad is
a compiler artifact, not recovered logic: deleting the line changes no
behaviour. It is confined to the files frozen in `config/asm-in-c.json` (no new ones
are accepted). All of them have since been rewritten without it; the last,
`Clear_mem`, moved to `__I_nop()` on 2026-12-10 (Exceptions 2), so the
"C with inline asm" count in the status line and `STATUS.md` is now zero.

**2. The `__I_nop()` compiler intrinsic (three functions).** Approved on 2026-12-10: the CodeWarrior
compiler intrinsic `__I_nop()`. It is a built-in function call, not an `asm`
statement, and each call compiles to exactly one `nop`. It is used only in the
nop-bodied delay loops of `CpCheckEE_IOPComEnd` (`0x148130`, four per wait
loop), `Cms_SysInit` (`0x281870`, four in the `sceSifBindRpc` retry delay)
and `Clear_mem` (`0x1d72c0`, three in its clearing loop, added 2026-12-10).
The reasoning: in all three functions the retail DWARF line table gives every one of
those `nop`s its own source line, so the original C called a one-instruction
built-in on each line rather than leaving the loop body empty; an empty loop
compiles to no `nop`s at all, and no other C spelling emits them. The
intrinsic therefore reconstructs the original source as written and produces
the retail bytes without any inline assembly, so all three count as
clean C.

**3. `decompress`: third-party code, unknown compiler.** One function is deliberately left without matching C: `decompress__FP6DState`
(0x2a13c0, 9,568 bytes). It is not game code. It is `BZ2_decompress` from the
third-party bzip2 1.0.2 library, trimmed for the game, and it was built as
part of that library with a different CodeWarrior build from the one used for
the game. Its logic is fully recovered in C and the closest compiler we have
(`mwcps2-3.0.1-020123`) reproduces all but 15 instruction words: a handful of
`addu` operand orders and two `addiu v0,v0,0` zero adds inside the bit-reader
loops, which none of the compiler builds available to us emits. We know what
the source is but not which compiler build produced it, so the function stays
parked (decision of 2026-12-10) rather than being forced to match with inline
assembly. The drafts and notes are listed in `REMAINING_SPLIT.md`.
It is tracked as complete with a caveat in `config/third-party.json` and is
built from an assembly transcription (`src/asm/002a13c0_decompress__FP6DState.s`)
that `asm_verify.py` reassembles to the retail bytes on every gate run.

**4. `shape_move_parts`: original hand-written assembly.**
`shape_move_parts` (0x221360, 404 bytes, a C-linkage function called by
`classMIMESEQ::move_update`) moves shape vertices on VU0. Its outer loops are compiled C, but the two inner loops are
assembly the original programmers wrote by hand inside the function. The
evidence is in the retail bytes: the loops use `addi`, which this compiler
never emits (it always emits `addiu`), together with `lqc2`/`sqc2` and VU0
macro instructions, hand-placed `nop`s and registers (`t9`, `s2`) taken
outside the compiler's allocation order. Since the original source was
itself assembly there, no C can or should reproduce it, and writing it as
inline assembly would break the rule above for no gain. It is therefore
marked complete as "original assembly by design" (decision of 2026-12-10,
`config/third-party.json`), is not counted as clean C, and is built from its
verified assembly range.

**5. `classWATER_SURFACE::move`: original hand-written assembly.**
`classWATER_SURFACE::move` (0x305530, 1,028 bytes) animates the water mesh.
Its set-up, the buffer swaps and the outer row loops are compiled C, but the
two inner loops that run the wave equation over a row are assembly the
original programmers wrote by hand. The retail bytes show it the same way as
for `shape_move_parts`: 13 `addi` and 2 `add` instructions (this compiler
only ever emits `addiu` and `addu`), a `bne zero,a0` with its operands in an
order the compiler does not use, 16 `lqc2`/`sqc2` and 32 VU0 macro
instructions with four `vnop`s placed by hand, `nop`-padded loop tails, and
the registers `t1` to `t7` used outside the compiler's allocation order.
It is marked complete as "original assembly by design" (decision of
2026-12-10, `config/third-party.json`), is not counted as clean C, and is
built from its verified assembly range.

**6. `_start` and `_root`: the crt0 startup stub.**
`_start` (0x100008, 528 bytes) and `_root` (0x100220, 8 bytes) come from the
SDK's `crt0.s`, which is assembly in every PS2 program: `_start` clears the
registers with MMI instructions and makes the set-up syscalls before calling
`main`, and `_root` is a bare `li v1,0x23; syscall`. There was never C source
for them, so they are listed with the hand-written functions above (decision
of 2026-12-10), are not counted as clean C, and are built from their verified
assembly ranges.

The first milestone recovered source for 1,047 retail functions, all verified
byte-identical at the time. Every result was produced by
`mwccps2.exe` (3.0, 2001-11-26; `regist`, `ev_cap_mot_set`, `ev_mot_set` and `area0c6_lamp_fall_init` use 3.0b38, 2003-03-07), linked at the function's retail virtual
address with GNU ld 2.45.1 `-m elf32lr5900`, and accepted only after
`match.py verify` reported `match: true` with an empty word-difference list.
The verifier rejects relocatable objects, ELFs carrying relocations, candidates
that do not link at the exact original address, and original ranges that do
not agree with a mapped DWARF 1 record.

The four hand-written reconstructions, each recovered from its disassembly and
DWARF record by hand:

| Retail function | Address | Bytes | Recovered source | Source lines |
| --- | --- | ---: | --- | --- |
| `set_draw_page` | `0x13d0c0` | 8 | `decomp/src/c_print.cpp` | 83 |
| `model_valid_check` | `0x145f00` | 12 | `decomp/src/c_adj_scr_man.cpp` | 377–380 |
| `em49_emc_preset_func` | `0x3cb8e0` | 8 | `decomp/src/em49.cpp` | 668 |
| `ctrl0e_move_init` | `0x3331d0` | 20 | `decomp/src/ctrl0e.cpp` | 76–77 |

The remaining 355 were derived mechanically. `decomp/tools/survey_leaves.py`
scans every mapped range of at most 96 bytes that contains no call, no
`gp`/`sp`/`fp` access, no `lui` and no multiply or divide: 1,405 ranges were
scanned and 649 survived, each with its DWARF linkage name, return type and
raw instruction words. Two generators turn those into one recovered file per
function under `decomp/src/<translation unit>/`:

| Generator | Shape it accepts | Count |
| --- | --- | ---: |
| `decomp/tools/derive_trivial.py` | `jr ra; nop`, `jr ra; move v0,zero`, `jr ra; li v0,1` | 104 |
| `decomp/tools/derive_stores.py` | `li`/`move`/load/arithmetic/`store` runs through `a0` or a pointer parameter, optionally under one guard branch, ending in `jr ra` | 251 |

`derive_stores` parses the whole instruction run rather than one delay slot,
so it covers both the single store and the multi-assignment initialisers such
as `li v1,2; sb v1,20(a0); sb zero,21(a0); ...; jr ra; sb zero,23(a0)`, and it
carries values through `sll`/`addu`/`subu`/`andi`/`ori`/`xori`/`slti`, so an
assignment can read a member, mask it and store it back, and a condition can
be `p->counter < 255`. Where a leaf is `if (cond) { stores }` - one
conditional branch whose target is the function's own return - the guard is
rendered as a C++ `if`. Each generated file records its evidence, and bodies
**inferred from the instruction pattern** rather than recovered from source
are marked as such: `return 0;` may have been a retail expression that
constant-folded.

Nineteen cases in that parser are worth stating, because each is an inference
forced by what the machine code does:

- **A leaf needs neither a store nor a body, only a value.** A return-only
  leaf such as `jr ra; andi v0,v0,2` with the load before it is
  `return (p->flag & 2);`, and the parser accepts it as long as a return value
  exists. That single relaxation added nine functions.

- **The return register is an instruction, not a statement.** Retail sets
  `v0` with the same `li`/`move` vocabulary (`li v0,1`), so a non-void leaf
  gets a trailing `return 1;` rather than silently dropping the value.
- **A word store through a byte-only offset.** Retail writes `sw` to offset 20
  of `classOM` while other verified functions write `sb` to the same offset,
  and the only recorded member there is the byte `mRno0` - an alias the debug
  data does not show. The recovered source stores through
  `*(unsigned int*)&mRno0 = 2;`, which CodeWarrior folds into the single
  `sw v1,20(a0)` and which invents no field name.
- **Pointer members.** Zero is written as `= 0` because a null pointer
  constant is already legal, a pointer value is converted to the member's
  pointee type, and an integer written into a pointer (`mpOya_model = -1`)
  uses the same word-through-a-cast form. This compiler rejects the implicit
  `void *` conversion that C++ would allow, so `(void *)` is never used. A
  stored pointer that retail increments (`lw; addiu v1,v1,1; sw`) is read as
  `*(unsigned int*)&mpProc` so the arithmetic stays in raw bytes instead of
  being scaled by `sizeof`, and `(unsigned int)this + 2500` reproduces
  `addiu v1,a0,2500` for the same reason.
- **Unsigned narrow loads.** For `p->mBe_flag |= 0x10` retail emits `lbu`
  while this build emits `lb`, because at `-O1` and above CodeWarrior replaces
  a zero-extending load with a signed one whenever only the low byte survives
  the store back. `-O0` emits `lbu` but has no delay-slot scheduling, so no
  single flag reproduces both. Writing the access as `(unsigned int)` makes the
  promotion observable and restores `lbu`/`lhu` at `-O3`.
- **`addu a0, v1, a0` advances the object pointer.** Retail computes
  `sll v1,a1,6; addu a0,v1,a0` and then loads at `4(a0)`, which is
  `array[index].field` where the shift amount is the log of the element size.
  The generator records the advance, requires it to match a real array's
  element size, and renders the shift's source as the subscript; a delta it
  cannot express is reported rather than silently indexed from zero.
- **Member interiors and array indices.** An offset with no exact member is
  searched inside the member that contains it, which resolves `classCTRL`
  offset 948 to `mFree[1]` of an `int[32]`, and a store into the first field
  of an array element to `array[0].field`.
- **The object pointer can move into a temporary.** `sll v1,a1,6;
  addu v1,v1,a0; sw a2,12(v1)` is `mWork[index].field` with the base held in
  `v1` rather than in `a0`. The parser tracks which registers currently hold
  `this + delta` - formed by `addu`, `addiu` or `move` from a base - and
  resolves loads and stores through them with the same index rule as an `a0`
  advance, so `stack_alloc` reaches `mWork[p0].pStack`.
- **A store through a pointer parameter.** Some functions do not write through
  `this` at all: `sb v0,4(a1)` stores through `a1`, a class pointer parameter,
  and the offset must be resolved against *that* parameter's pointee class.
  Each base register now carries the parameter it started from, so the member
  is looked up in the class named by the declared parameter type and the
  receiver is spelled `pN->`. Three functions became expressible this way. A
  register that is not a declared class pointer - an `int` argument, or one
  the parser only ever saw as scratch - is reported, not guessed, and float
  parameters are never treated as integer-register arguments.
- **Operand order in `addu` follows the expression, not the meaning.**
  `*(unsigned int*)&mWork[i].p = v` compiles to `addu v1,a0,v1` while
  `mWork[i].p = (void*)v` compiles to `addu v1,v1,a0`, and retail has the
  second. A direct assignment with an explicit cast is therefore preferred,
  and the word-through-a-cast spelling is kept only where the pointee type has
  no name the header can declare. A delta that is not a whole number of array
  elements - `classCOLOSSEUM` stores at `this + index*4 + 60` where the only
  member there is a `signed char[64]` - would need a typed cast to express at
  all, which would flip the operand order back, so those are reported rather
  than forced.
- **A guard branch becomes an `if`, and its operand decides the compare.**
  `blez v1,end` over a member load renders as `if (member > 0)`, and
  `slti at,v0,255; beqz at,end` as `if (counter < 255)`. The load is left
  uncast inside a condition: promoting an `unsigned char` to `unsigned int`
  there turns the signed `slti` retail uses into `sltiu`, and eight
  `*_counter_up` functions differed on exactly that word. Only one branch is
  accepted, and only when it targets the function's own return; a leaf whose
  two paths return different values - which one `jr ra` cannot express - is
  reported rather than flattened into a single return. Four guarded units -
  `status_set` at `0x1a3db0`, `counter_guard_reaction_check` at `0x24cfa0`,
  `appeal_ctrl` at `0x1bb5d0` and `muteki_ctrl` at `0x1bb6b0` - compile to one
  instruction fewer than retail: retail carries a `nop` between the guarded
  body and the return that seven different C++ spellings of the same source,
  at every level from `-O0` to `-O4`, fail to reproduce, so they are recorded
  as partial matches rather than claimed.
- **A guard with an unguarded tail.** `if (cond) { body } rest;` is a single
  conditional branch that jumps *over* the body to an ordinary label, not to
  the return: `beqz a1,end; nop; sb zero,4(a1); sw zero,72(a1); end: sw
  zero,1484(a0); ...`. The parser now treats [branch+2, target) as the guarded
  body and everything from the target to the return as ordinary statements, and
  it renders the `if` in statement order, so a tail after the body stays after
  the braces. Three functions verify this way; rendering the tail as though it
  were still inside the `if` was a real bug that the byte comparison caught.
- **A store through a loaded pointer member, and a raw-offset store.** Some
  functions write through a pointer they first load from a member:
  `lw v1,1600(a0); sb a1,1870(v1)` is `p0->mpCtrl_env_class->field = p1`.
  The parser now accepts a store whose base register holds a member load, and
  resolves the offset against that member's pointee class. When the pointee
  class records no member at the offset - `WORK_CORE` ends in an
  `unsigned char[1]` reservation at 19, so 1870 has no name - it falls back to
  a typed store through the byte address,
  `*(unsigned char*)((char *)p0->mpCtrl_env_class + 1870) = p1;`, which
  reproduces the load and the store exactly. A variable index is never dropped
  into that fallback: only a constant offset is folded, because discarding an
  index would change which bytes are written. Fourteen functions verify this
  way, all two-case `switch` statements:
  `switch (p0->mCtrl_env_type) { case 0: break; case 1: ... break; }`
  compiles to `beq`/`beqz`/`b` with the body placed after the dispatch. One
  further dereference function, `ctrl26_move_init` at `0x3ab9d0`, is partial:
  retail loads the pointer member into `a1` before the counter update while the
  same source loads it into `v1` afterwards, a register-allocation and
  scheduling difference the current statement model cannot steer.
- **An early return with two values.** `tex_data_set` is
  `beqz a1,end; move v0,zero; sw a1,8(a0); li v0,1; end: jr ra`. The branch
  skips to the return, the delay slot supplies the skipped path's value, and
  the guarded path sets its own before the return, which is exactly
  `if (p0) { mpAnm_tex_handle = p0; return 1; } return 0;` - retail emits both
  values and this build reproduces the whole function byte for byte. When the
  guarded return re-reads a member the guarded body overwrites
  (`hit_attribute_change` computes `(b0 << 8) | b1` and then writes both
  bytes), retail reads the bytes first, which this statement order cannot
  express, so that one is reported instead.
- **Raw pointer parameters.** `CPK_get_original_size` takes a `void*` and is
  just `jr ra; lw v0,8(a0)`, which is
  `return *(unsigned int*)((char *)p0 + 8);`. When a free function's first
  parameter is a pointer whose pointee is not a class, the function still has a
  body but every access is a typed read or write at a byte offset; the same
  applies to a later `float*` or `unsigned char*` parameter. `Kill_lens_flare`
  is `*(unsigned short*)((char *)p0 + 16) |= 0x8000;`, whose read-modify-write
  is emitted as the compound assignment because retail uses one `ori` rather
  than a reload. A parameter register is never treated as an object base in
  that case, so `lw v0,8(a0)` is not misread as a member load.
- **Accesses through an indexed pointer member.** `lw a0,124(a0); sll v1,a1,1;
  addu v1,v1,a1; sll v1,v1,7; addu v1,v1,a0; sb a2,2(v1)` is
  `mpParts[p0].field = p2`, not a raw byte access. The base is the pointer
  member plus an index, and CodeWarrior strength-reduces the element scaling
  (`p0 * 384` appears as `((p0 << 1) + p0) << 7`), so the index is recovered by
  dividing the affine form of the delta by the element size. The element type
  comes from the member's pointee, and those types are now loaded into the
  header as well. `set_parts_vu_type` verifies this way. Four functions with the
  same source shape are recorded as partial because retail schedules them
  differently: `rad_set`, `vertical_size_set` and `physics_jnt_disable` compute
  the index before loading the pointer member, while this build loads the
  member first; `get_hit_power` returns through the pointer, so retail keeps the
  pointer in `v0` and the index in `v1` where this build swaps them. Introducing
  an explicit local (`TYPE* p = member; if (p) p[i].f = v;`), which is the
  natural source for the shape, does not change the order at `-O3`, `-O4`,
  `-O3 -Op` or `-O3 -Os`; the difference is instruction scheduling between the
  retail compiler and 3.0-011126, not the source.
- **Single-precision floats, and the integer-register ABI past `a3`.** `swc1`
  and `lwc1` are modelled as four-byte accesses whose value is a floating-point
  register: `swc1 $f12,32(a0)` is `mRatio = p0;` and `jr ra; lwc1 $f0,256(v0)`
  is `return mTable[i].field;` with an `f0` return. Naming `$f12` needs the
  float parameters, which are separate from the integer ones:
  `equip_om_ofs_set(classEM_CONTROLLER*, classOM*, float, float, float, short,
  short, short)` puts the pointer in `a1`, the floats in `f12`-`f14`, and the
  three shorts in `a2`, `a3` and `t0`. Integer arguments therefore continue
  past `a3` into `t0`-`t3`, and a parameter maps by its position among the
  *integer* parameters, not by a fixed register offset. Three functions verify
  with this support; `double` (`ldc1`/`sdc1`) is not modelled.
- **A 64-bit flag word.** Five leaves set one bit of a `unsigned long`
  condition word: `ld a1,48(a0); li v1,16; dsll32 v1,v1,0; or v1,a1,v1;
  sd v1,48(a0)`. The expression model is 32-bit, so the parser recognises the
  whole group and emits `p0->mCondition2 |= ((unsigned long)16 << 32);`, which
  `mwccps2` compiles back to exactly those five instructions. Four more
  functions verify this way; the remaining 64-bit cases (`or` of two members,
  `daddu`) are a separate shape and stay reported.
- **A load or store whose width disagrees with the recorded member.** Retail
  reads a byte where the only member at that offset is an `unsigned short`,
  and reads a signed half out of `mEmnpc_free`, a `signed char[96]`. Both are
  reproduced as `*(unsigned char *)&member` / `*(short *)&member`, which folds
  to a single `lbu`/`lh` at the same displacement while the address is a base
  plus a constant. Where the folding or the signedness depends on the original
  type - which the debug data does not record for an alias - the result can
  still differ, and two such functions are partial. A pointer member returned
  as a narrow integer is reported instead of forced: C++ will not convert it
  implicitly and this compiler rejects it. A *pointer* stored at such an offset
  is reported too: `*(T**)&array[i]` compiles to `addu v1,a0,v1` where retail
  has `addu v1,v1,a0`, and no spelling that indexes the recorded element type
  reproduces the order, so the four `classCOLOSSEUM` table setters and three
  byte-array pointer stores stay reported rather than forced.

A word store into an array member is written as `member[0]`, which is how
`ctrl_dummy_quit` reaches `classCTRL.mFree`, an `int[32]`. Survivors the
generators cannot express are reported rather than guessed at: 403 of the 762
are skipped, of which 68 are `gp`-relative dispatch leaves (see the blocker
below) and the rest contain more than one branch, compute through registers the
parser does not model, use floating-point or coprocessor operands, have no
recorded return type, resolve to an offset whose only covering member is not a
whole number of elements away, or name a member that cannot be resolved.

Coverage is 5,450 of 5,456 debug-derived ranges verified byte-identical, with
recovered source for 5,450, and 2,964,480 of 2,977,896 debug-derived code bytes
covered. Separately, 1,947 unverified ranges now have a compiling C build
(1,491 triage seeds, 453 bulk Ghidra drafts, 3 model builds), so 4,447 of
5,456 ranges have some recovered C; 1,008 ranges still lack a build. The
corpus now spans leaf stores, functions with calls, absolute
addresses, gp-relative data and tail-call dispatchers. Hand-written
declarations live in `decomp/src/include/`; the generated
`decomp/src/include/recovered_types.h` covers the classes the derived stores
need.

### gp-relative data, and the 69 dispatchers that stay unverified

A four-byte global normally compiles to `lw v0,-32752(gp)`. The retail binary
also addresses a **function-pointer table** this way, for example in
`Ctrl01_prog` at `0x29f830`:

```
lbu   v1,20(a0)        # state byte
addiu v0,gp,-31856     # table base, gp-relative
sll   v1,v1,2
addu  v0,v0,v1
lw    v0,0(v0)
jr    v0               # tail transfer, with a nop delay slot
```

The table at `gp-31856` (`0x4b0e00`) holds six code addresses and is followed
immediately by unrelated data, and the index is not range-checked. It is
therefore a six-entry function-pointer array indexed unchecked, not a
compiler-generated `switch` jump table. Retail performs an **indirect tail
call** here (no stack frame, `jr v0`); every available 3.0 build emits `jalr v0`
with a frame. Two things are settled by probes against this build:

1. **Plain gp data is fully reproducible.** Declaring the global as
   `__attribute__((section(".sdata")))` makes the compiler emit
   `R_MIPS_GPREL16` for an object of any size, and pinning `_gp` to the retail
   `.reginfo` value (`build_function.py --gp 0x4b8a70`) makes the linked
   displacement match retail byte for byte. Four such accessors from
   `bzip2.cpp` and `c_mimeseq.cpp` are verified this way.
2. **3.0 performs the indirect tail call when exceptions are off.**
   `tbl[i](p)` in tail position compiles to `jr v0` under
   `-O3 -Cpp_exceptions=off`. With exceptions on, the driver skips the
   tail-call pass and emits a frame plus `jalr v0; ld ra; jr ra`; that was the
   source of the earlier "no tail calls" conclusion. An earlier note claiming
   `-G8` fixed the dispatch was wrong: `-G8` is an unknown option and
   decomp.me reports failed compiles as a perfect score (see
   `decomp/experiments/decompme-results.md`).

A second optimiser setting matters just as much: **`-opt full`**. With plain
`-O3`, CodeWarrior emits a hardware `div` for `x / 100`; with `-opt full` it
emits the magic-multiply strength reduction that retail uses
(`0x51eb851f`, `mult`, `mfhi`, `sra 5`). The setting also changes register
allocation enough to fix several families that were one to three words off:
the 52-byte `Efc*` dispatch wrappers, the `area*_prog` two-call wrappers and
the `*_recalc`/`*_damage_*` set. `set_bgm_volume` is the clearest example:
it matches only with `-opt full`. New corpus entries record the flag in their
build command.

So these dispatchers are C-recoverable. `decomp/tools/recover_dispatchers.py`
extracts the table address and index shape from the retail words, emits the
matching C, compiles and links it, and registers only byte-identical results.
The first runs recovered 206 of them. `recover_thunks.py` covers a related
family of 8-40 byte wrappers that end in `j target` but were classified as
"veneers" and skipped: it decodes the register setup, emits an eight-register C
wrapper, and registers only byte-identical results (77 recovered). 18 larger
tail-call bodies remain on the assembly track.

The **direct** tail call has the same cause and the same fix. `exit`, `reset`,
`init`, `target_condition_check` and `system_work_malloc` are thunks that end in
`j target`; a probe compiled with the default C++ settings produces
`addiu sp; sd ra; jal; ld ra; jr ra`, but with `-Cpp_exceptions=off` it produces
the `j target` form. `check_compiler.py` is the gate for this property and now
reports `tail-call codegen: YES` for 3.0b38.

Rebuild and re-verify every currently matching function, then report the Phase 5
metrics. It exits nonzero if any previously verified function fails to verify.

```powershell
python decomp/tools/metrics.py SLES_529.50 --verify --output decomp/build/retail-metrics.json
```

The report carries total identified functions, functions with recovered source,
verified and partial counts, verified code bytes, matching percentages by
function and by byte, and the open toolchain issues. Discovery runs, which add
or re-verify candidates, use the shared runner:

```powershell
$objdump = 'decomp/build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump.exe'
python decomp/tools/run_matches.py decomp/config/retail-functions.json --attempts 3 --seconds 600 --state decomp/build/retail-functions.results.json --objdump $objdump
```

`decomp/config/retail-functions.json` lists each range with its address, size,
mangled symbol and the compiler variants to try. Variants are tried in order
and stop at the first exact match, so `-O3` is listed first, then `-O4`, then
`-O2` as a fallback for units where the higher levels over-transform. The
runner records source, header, adapter, compiler, linker and DLL SHA-256
hashes, so a changed input invalidates a saved result instead of silently
reusing it; `--rebuild` refuses to rebuild when a verified variant or any
declared input has changed.

Assert that the recovered class declarations still reproduce the sizes recorded
in DWARF. A wrong size becomes a zero-length array and fails the compilation.

```powershell
$compiler = 'decomp/build/toolchains/3.0-011126/mwccps2.exe'
& $compiler -c -O3 -cwd include -Idecomp/src -o decomp/build/layout-checks.o decomp/src/layout_checks.cpp
```

### Evidence the four matches produced

- **Optimisation level.** `-O3` and `-O4` reproduce all four functions byte for
  byte. `-O2` fails on all four: it emits the store or constant move before
  `jr ra` and leaves the return delay slot as a NOP, while retail schedules the
  final instruction into the delay slot. That matches the earlier probe finding
  that `-O2` fills no delay slot and `-O3` does, and it places retail at
  level 3 or 4 with scheduling enabled. It does not yet distinguish `-O3` from
  `-O4`, because `-O4` differs only by adding `intrinsics`.
- **Type sizes.** Measured directly with this compiler: `char` 1, `short` 2,
  `int` 4, `long` **8**, `long long` 8, `float` 4, `double` 8, pointer 4,
  function pointer 4, `bool` 1, `enum` 4. The eight-byte `long` with eight-byte
  alignment is what makes `classWORK_CORE.mCondition` occupy eight bytes and
  the class reach its recorded 64 bytes, so the retail `unsigned long` fields
  are eight bytes wide on this target.
- **Calling convention, corroborated on retail code.** Object pointer in `a0`,
  first integer argument in `a1`, integer return in `v0`, no stack frame for
  these leaves. `set_draw_page` stores `a1` through `a0`; `ctrl0e_move_init`
  uses `a0` only; `em49_emc_preset_func` ignores six arguments and returns zero
  in `v0`.
- **Class inheritance is recorded, but only as tag `0x1C`.** `classCTRL` has no
  named member before offset 896. Its first child is a nameless tag `0x1C`
  record with a type reference to `classOBJ_MODEL` and location offset 0, and
  `classOBJ_MODEL` repeats the pattern for `classWORK_CORE`. The chain resolves
  `classCTRL` → `classOBJ_MODEL` → `classWORK_CORE` → `mRno1` at 21, which is
  exactly the displacement in `ctrl0e_move_init`. `type_layout.py` previously
  discarded these children, so any class with a base was reported without the
  bytes before its first named member; it now reports them under
  `base_classes` and the member lookup descends through them.
- **Layout fidelity.** `layout_checks.cpp` asserts the recorded sizes
  `classPRINT` 4176, `PRINT_WK` 4160, `classADJ_SCR_MAN` 112 and
  `classWORK_CORE` 64, and compiles clean. An independent probe returning
  `&classPRINT::mPrint_cnt` emits `addiu v0,a0,4160`, matching the retail
  displacement used at `0x13cfec` and `0x13d0b0`.

### The type emitter

`decomp/tools/emit_types.py` turns DWARF 1 type records into a C++ header.
For a set of root classes it walks base subobjects, members and arrays, and
writes them in dependency order with explicit padding for every gap that no
recorded member accounts for. Under `RECOVERED_TYPES_LAYOUT_CHECKS` each
emitted aggregate also gets a `typedef char _DwarfLayoutCheck_X[sizeof(X) ==
N];`, so a wrong layout fails the compilation instead of silently producing
wrong offsets.

```powershell
python decomp/tools/emit_types.py SLES_529.50 --name classEMNPC_EX --name classPLAYER --out decomp/src/include/recovered_types.h --methods decomp/config/recovered-methods.json
python decomp/tools/check_emitted_sizes.py
```

The current header covers 109 types from forty-eight roots and every recorded
size reproduces (`check_emitted_sizes.py` reports zero mismatches across all
109; the layout assertions compile clean). What it took to get there is worth
recording, because each item is evidence about the retail debug data or the
compiler:

- **Base subobjects are nameless tag `0x1C` children**, carrying a type
  reference and a location but no name. `type_layout.py` originally dropped
  them, which made `classCTRL` look like it started at offset 896. This is
  how `ctrl0e_move_init` resolved `classCTRL` to `classWORK_CORE.mRno1`.
- **A two-byte modifier block (`0x63`) carries a fundamental type code, not a
  record offset**; that is how `void *` is written. Treating it as a record
  offset produced `invalid DWARF record at 0x3`.
- **Tag `0x15` is the subroutine type** (return type in `0x55`, parameters as
  tag `0x05` children). Tag `0x14` records in this binary are subprograms
  with code addresses, not types.
- **CodeWarrior flattens anonymous unions and nested structs into the
  enclosing class**, so overlapping members are normal: `classOBJ_MODEL` has
  `mrSpd` at 576 next to `mSpd_x` at 576, and `classOBJ_MODEL.mTimer` at 624
  overlaps `mTimer0`/`mTimer1` at 624/626. The emitter keeps one member per
  byte range and pads the rest, which preserves every offset; the report lists
  all 90 overlaps and 117 pads, and the four members whose types it cannot
  spell (128-bit integer fields of `QWORD`) are dropped without moving any
  offset. When a function stores through such a group the store width selects
  the member, which is why `om01_move` uses `mTimer0` for its `sh` rather than
  the four-byte `mTimer`.
- **Some records carry a placeholder name.** CodeWarrior writes `@class` as
  the name of at least one record, which is not a usable C++ identifier;
  emitting it verbatim produced `class @class;` and failed every function that
  included the header. Records whose name is not an identifier are now emitted
  as `_dwarf_anon_<offset>`, and only identifier-shaped names take part in the
  one-definition-per-name deduplication.
- **A class is emitted once per name, not once per record.** The debug data
  repeats every class once per compilation unit that sees it, so the same
  name can be reached from two roots at different record offsets. Emitting
  both spellings produced `classEMNPC_CORE redefined` and failed every
  function that included the header; `ensure()` now canonicalises the record
  offset through the name first, and `derecord()` reports a size conflict if
  two spellings disagree (none currently do).
- **An empty class that inherits must not be given a dummy byte.** Adding
  `char _empty[1]` to `classMODEL` (whose only content is a 448-byte base)
  rounded to 456 under eight-byte alignment and pushed every derived class
  along by exactly eight bytes. All seven size failures were that one bug.
- **C++ only allows an out-of-line member definition when the class declares
  it**, so recovered method signatures accumulate in
  `decomp/config/recovered-methods.json` and are injected into the emitted
  class bodies. The root set accumulates in
  `decomp/config/recovered-roots.json`, because the header is shared by every
  recovered function that includes it.

`decomp/tools/derive_stores.py` drives the emitter: it resolves each store's
member path through the base chain, records the method declarations, rebuilds
the header, writes the sources and appends the manifest entries in one run.
`reconcile_methods.py` repairs the declaration set on its own after adding a
hand source: it takes each `classX::name(args)` definition in `decomp/src` as the
authoritative prototype, replaces any stale declaration of that name, merges
`hand-methods.json`, and re-emits the header. Run it whenever a hand-written
method is not yet declared, otherwise regenerating the header can drop or
mistype another source's prototype.
`reset_stores.py` and `reset_trivial.py` return the manifest and the generated
sources to a clean state; they never touch the hand-written reconstructions.
`derive_stores.py --compiler/--linker` records a different toolchain in the
manifest, so the whole corpus can be re-derived and re-verified against another
`mwccps2` build in one run; `decomp/STATUS.md` gives the exact commands and
summarises what is blocked and why. `decomp/src/README.md` documents the layout
of the recovered sources, the three conventions a reader needs (typed casts,
literal addresses in `include/symbols.h`, `_dwarf_anon_*` types), and how to
build and edit them safely; `tools/compile_all.py` compiles the whole corpus
(402 of 402 at present) without linking.

### Open blockers and unresolved questions

Recorded in `decomp/config/toolchain-issues.json` and reported by `metrics.py`:

1. **`_CpCB_Null` at `0x1480e0` is blocked.** Its body is `sync` followed by
   `ei` in the delay slot. No ISO C or C++ construct produces those
   instructions, and the project rules forbid inline assembly and machine-code
   injection. Reaching it needs a recognised compiler intrinsic, and the
   archive ships no headers to declare one from.
2. **No standard headers.** `MWCIncludes` is unset and the archive contains no
   MSL or system headers, so recovered sources cannot include `<stddef.h>` or
   any other standard header. `offsetof` is unavailable, which is why
   `layout_checks.cpp` asserts sizes only; member offsets are proven by the
   matched displacements instead.
3. **`PRINT_WK` carries 16 unexplained bytes.** Its eleven recorded members end
   at byte 4139, yet the record states 4160, `classPRINT` states 4176 with
   `mPrint_cnt` at 4160, retail code reads and writes 4160, and the next BSS
   object after `Print` starts at exactly `Print + 4176`. The DWARF sibling
   chain contains no skipped records, so no member accounts for the gap.
   mwccps2 3.0 offers no flag or pragma that reproduces it: `#pragma options
   align=16`, `=power`, `=reset`, `pack(16)`, `align=packed` and `align=mac68k`
   all leave the size at 4140, and an alignment attribute on the buffer yields
   4144. `class_print.h` therefore uses an alignment attribute plus a
   documented `reserved[]` pad, which reproduces 4160, 4176 and every recorded
   member offset. Whether the retail build used a different compiler default, a
   different build, or a source-level declaration is unresolved.
4. **Two headers define the same classes and must not be included together.**
   The hand-written `decomp/src/include/class_ctrl.h` declares `classOBJ_MODEL`
   and `classCTRL` partially - 47 and 7 later members are not reconstructed, so
   they do not reach their recorded sizes of 896 and 1072 - while the generated
   `recovered_types.h` carries a complete padded `classOBJ_MODEL` for the
   `classOM` and `classCHARACTER` chains. No translation unit currently
   includes both, and each verified function is unaffected, but the two must be
   consolidated onto the emitter before a function that needs `classCTRL`'s
   later members is attempted.
5. **The retail compiler build and linker remain unidentified**, and both the
   FLEXlm-blocked 2.4 and later 3.0.x builds are untestable, as recorded in the
   issues file.

### Family workbench (large backlog)

The remaining functions are large and call-heavy: the average unverified range
is about 680 bytes, and 690 functions over 1 KiB hold 53% of the remaining
bytes. For that tier, the similarity/priority workbench is the recommended
selection path:

```powershell
python decomp/tools/family_scan.py scan --refresh
python decomp/tools/family_scan.py next --limit 25
python decomp/tools/unit_report.py --list
python decomp/tools/unit_report.py --unit c_emnpc_core.cpp
python decomp/tools/template_scan.py explain 0x247210
```

It clusters remaining functions by unit, opcode/CFG shape, call neighbourhood,
class offsets and constants, ranks targets, and reports per-unit ladders,
offset hints and callee readiness. `decomp/tools/FAMILY_WORKBENCH.md` documents
the feature set, detector registry (`decomp/config/templates.json`), scores and
limitations. The output is advisory; only `metrics.py --verify` accepts a
match.

### Selecting the next functions

The candidate survey is repeatable: `decomp/tools/survey_leaves.py` classifies
every mapped range of at most 96 bytes that contains no call, no `gp`, `sp` or
`fp` access, no `lui`, no multiply or divide and no coprocessor operand, ranks
the survivors by size, and writes their DWARF linkage names, return types,
instruction words and top disassembly to two JSON reports.

Widening the limit paid off in two steps and then saturated. At 64 bytes, 967
ranges were scanned and 533 survived; at 96 bytes, 1,405 were scanned and 649
survived; at 128 bytes, 1,711 were scanned and 703 survived but **none of the 54
extra candidates parsed** - they are all multi-branch or loop shapes. So 96
bytes is the saturation point for the main survey, and it is pinned there.

`decomp/tools/survey_literals.py` adds a complementary pool the main survey
excludes by construction: 113 ranges of at most 96 bytes whose only excluded
feature is a `lui` that forms or indexes an absolute address used by a load or
store. Those are recovered as typed accesses at literal addresses
(`*(unsigned int*)0x4FF884 = v;`), which compiles to the same
`lui`/`addiu` pair; the symbol names are unknown but the addresses are direct
evidence. Seven verify so far and the rest remain candidates.

Of the 75 candidates in the 49-64 band, 8 parsed and 6 were added (2
verified, 4 partial); of the 116 in the 65-96 band, 7 parsed and 5 were added
(3 verified, 2 partial). The added functions are mostly multi-assignment
initialisers, which the store run generator handles well (`append_set_init`,
`salvo_disp_init`, `thread_all_suspend`, `init__13classOM_COLOR`).

Beyond 96 bytes the pool is dominated by `if`/`else`: 47 two-branch, 28
three-branch, 40 four-branch, 42 five-branch and 12 six-branch ranges. That is
the tier the scheduling difference blocks, and also the tier where retail pads
guarded bodies with a `nop` so the shared return lands on an 8-byte boundary
(`live_num_entry`, `set_num_entry`, `view_camera_clear`, `view_camera_set`,
`helmet_release_set`). The parser already handles the statements; only the pad
is missing. Compiling `live_num_entry` at `-O2`, `-O3`, `-O4`, `-O3 -Op`,
`-O4 -Op` and `-O3 -Os` shows the body and register allocation matching retail
exactly at `-O3`/`-O4` with only the pad absent, and no alignment flag exists
(see the `branch-target-alignment` issue).

```powershell
python decomp/tools/survey_leaves.py SLES_529.50 --objdump $objdump --candidates decomp/build/next-candidates.json --signatures decomp/build/next-signatures.json
```

The current survey keeps 762 of 1,518 scanned ranges. 552 have recovered
source and 546 verify: one hundred and fifty-seven by hand, 104 as constant and empty leaves, and
296 as store, switch or return runs (285 verify, 11 are partial). The
remaining 360 break down precisely, and `classify_leaves.py` prints this
against any manifest so the next feature can be chosen by how many ranges it
would unlock:

| Bucket | Ranges | Blocking feature |
| --- | ---: | --- |
| `gp`-relative dispatch data | 167 | 3.0 does not tail-call an indirect call |
| straight-line, not a store run | 17 | COP1 float operands, raw pointer parameters, memory-free returns |
| one conditional branch | 18 | the same features, plus branches to an intermediate label |
| two conditional branches | 35 | compound guards, loops, or unsupported instruction idioms |
| three conditional branches | 28 | nested `if`/`else` |
| four conditional branches | 40 | nested `if`/`else` |
| five conditional branches | 42 | nested `if`/`else` |
| six conditional branches | 12 | nested `if`/`else` |
| register-indirect jump | 1 | unknown target |

```powershell
python decomp/tools/classify_leaves.py decomp/build/next-signatures.json --manifest decomp/config/retail-functions.json --top 0
```

The multi-branch tier is now largely done: 14 of the 15 three-branch leaves
verify as two-case `switch` statements, and a new if/else parser handles the
`cond_branch`, arm, `b end`, arm shape in one pass. Twenty-four of the 36
functions added when the generator last grew verify exactly; the remainder
match except for a known scheduling difference (the `addu` operand order, or
the 8-byte branch-target pad). The 36 came from rows already present in
`next-signatures.json`: 21 straight-line indexed or pointer-array stores, 14
two-branch `if`/`else` leaves and one one-branch leaf. None came from widening
the survey. Seven further sources came from ranges with no recorded return
type, where a word returned in `v0` is inferred as `int` or the pointee type of
a pointer member; all seven of those sources verify. Two of the remaining two-branch
leaves are compound `&&` and `||`
guards; every condition compare matches retail word for word, but retail
places the guarded body one instruction later, at an 8-byte-aligned address,
with a `nop` filler that no spelling of the `if` reproduces at any
optimisation level (recorded as the `compound-guard-body-offset` issue). The
rest are loops, `sra`/`sllv` idioms and early-return forms outside the current
parser.

Indexed accesses through pointer members now hoist the address into a local
when the guard tests the same member or the base is stored through more than
once:

```cpp
ADJ_SCR_FORM_WORK* pForm_work = &mpForm_work[p1];
if ((mpForm_work != 0)) {
    pForm_work->rad = p0;
}
```

That ordering is a source shape, not a compiler flag: it makes retail compute
the index before the guard and reuse one pointer load. Single unguarded stores
hoist only when the retail `addu` has `a0` first; when it has `a0` second, the
inline `member[index].field` spelling (or an index-first byte address) is what
reproduces it. The same rule now covers array elements such as
`mEmc_thread_work[p0]`, which took the four `EM_CTRLCODE` leaves and the three
`classCOLOSSEUM` team-battle setters. `get_hit_power` hoists its indexed return
through a local as well.

Two more source-shape recoveries came out of the same pass:

- **Post-increment fusion.** `mpProc = mpProc + 1; value = *mpProc;` and
  `value = *mpProc++;` differ in whether retail reloads the member. The parser
  matches the increment/dereference counts against the retained statements and
  emits `*mpProc++` only where retail fused the pair. This took eight
  `classEVENT` leaves.
- **Signedness from the retail opcode.** A widened member access now uses
  `short`/`signed char` when the function's words contain `lh`/`lb` at that
  offset, and `unsigned` forms for `lhu`/`lbu`. A comparison whose words contain
  `sltiu` is written with an `unsigned int` left operand, which took
  `Weapon_required_check` and `em4c_move`.
- **Array-base plus element index.** When a constant base lands inside a
  recorded array, folding it into the access changes retail's `addiu`. The
  generator now emits a typed local at the array base and indexes it, which
  took `em2e_wep_supply_ck`.
- **Strength-reduced arithmetic.** For non-exact ranges, a shift/add chain that
  represents one non-power-of-two product is written back as `term * N`, and
  `this + (index + K)` is regrouped as `(this + index) + K`. This reproduces
  retail's `addu` then `addiu` order and took `after` at 0x237430.
- **Synthetic data symbols.** A literal address used as a base register becomes
  `_data_<address>` with a source-local `extern "C"` declaration and a linker
  `--defsym`, which produces retail's `lui/addiu`. Addresses folded into a load
  displacement keep the literal spelling. This took `Cms_MovieBgmPlayCheck`
  at 0x30fd30.

Indexed stores into a class offset the debug data does not describe are now
recoverable too. The generator folds `sll`/`subu` chains into a scale and,
when the bytes are a recorded gap, adds a `_placeholder_<offset>` array member
to the emitted class; when an existing member owns the bytes, it keeps the
index and writes through a typed byte address instead. Both keep the index in
the source, which a raw store cannot.

The fourteen `Emc_env_*_set` functions that used to head this list are now
verified; their source shape is:

```cpp
void Emc_env_view_camera_flag_set(classEM_CONTROLLER* p0, int p1)
{
    switch (p0->mCtrl_env_type)
    {
    case 0:
        break;
    case 1:
        *(unsigned char*)((char*)p0->mpCtrl_env_class + 1870) = p1;
        break;
    }
}
```

Two further shapes are analysed and reported rather than emitted, because the
difference is instruction scheduling rather than source: a guarded update of a
returned value (`int v = …; if (c) v = …; return v;`, see the
`guarded-value-scheduling` issue) and the indexed-member functions above. The
compiler's level 3 is the lowest level that schedules at all, and it exposes no
separate scheduling option, so these cannot be steered by a flag. The one
remaining loop (`Clear_mem`, a `do { *p++ = 0; } while (p != end)`) is in the
same family: every `while`, `for` and `do` spelling compiles to six instructions
where retail has nine, with `nop`s between the store and the increment and the
compare operands reversed - retail's older compiler did not compact the block.

Floating point turned out to be a smaller unblock than the bucket suggested:
only 14 of the unverified ranges touch the FPU at all, and single-precision
stores and `$f0` returns are now modelled, which took three of them. What
remains is a float access through an *indexed pointer member*
(`lw a0,28(a0); ...; lwc1 $f0,20(v1)` in `vertical_size_get`) and `double`
(`ldc1`/`sdc1`). The 33-128 byte band of `retail-pilot-with-abi.json` starts
with `data_set` and `fall_start`, which add `gp`-relative data and struct
members and so exercise the data-reference machinery the current 406 do not.
`Human_motion_set_func_entry` at `0x24fac0`, named as a target in an earlier
round, is already covered: its store resolves through `classEMNPC_EX`, whose
chain over `classEMNPC_CORE` (139 members) and `classCHARACTER` (188 members)
is emitted and size-checked, so the remaining work on that family is writing
bodies rather than types.

A second derive pass over the 128-, 192- and 256-byte surveys adds the few
straight-line store runs that the 96-byte survey excludes. `ev_camera_adj`
(128 bytes), `base_init` (184 bytes) and `init__14classENEMY_MAN` (208 bytes)
came from the wider signature files; after the main derive, run the same
command with those files and a nonexistent `--removed` path so the pass does
not re-report entries already in the manifest. `ev_se_call` came from the
same pool but is kept as a handwritten source because its first two-byte value
is read before the second pointer advance and used after the guard. Surveys at
384 and 512 bytes add no new derivable sources; beyond 256 bytes the pool is
dominated by loops, calls and `gp`-relative code.

Two tools exist for picking the next target and diagnosing a miss:
`decomp/tools/classify_leaves.py` prints the canonical instruction shape of
every surveyed leaf with a worked example, and
`decomp/tools/show_failures.py` prints the retail disassembly, the differing
words and the recovered statements for every range in the ledger that does not
verify, plus a likely next transform and the matching `shape_lab` command.
`decomp/tools/triage.py` ranks every partial by differing words, size delta and
likely next action, which is the fastest way to choose the next target.

`compile_all.py`, `run_matches.py` and `metrics.py --verify` all accept
`--jobs` now. The parallel rebuild verifies the 1,519 recorded matches instead of
a serial pass, and the compile gate covers 1,519 sources.

`decomp/tools/compiler_matrix.py` builds one manifest entry with every local
`mwccps2.exe` under `decomp/build/toolchains` and reports match, word diff or
toolchain/licence failure. It makes the 2.4-versus-3.0 question a one-command
check:

```powershell
python decomp/tools/compiler_matrix.py decomp/config/retail-functions.json --address 0x29fb20 --jobs 4
```

`decomp/tools/shape_lab.py` automates the source-shape loop for the remaining
partials. It applies a catalogue of proven transforms (early return, local
result, swapped arms, signed/unsigned casts, index-first address, pad removal
or placement, condition spellings), compiles every variant in parallel with
the manifest's own compiler and linker, and ranks them by differing words:

```powershell
python decomp/tools/shape_lab.py decomp/config/retail-functions.json --partials --jobs 12
python decomp/tools/shape_lab.py decomp/config/retail-functions.json --address 0x29fb20 --depth 1
```

It writes variants and a `report.json` under `decomp/build/shape-lab` and never
edits `decomp/src` or the manifest. The tool is an explorer, not a verifier;
only a clean `metrics.py --verify` run changes the corpus.

`decomp/tools/match_lab.py` is the general search harness. Unlike `shape_lab`
it takes any candidate source, expands it through the transform catalogue
(alignment pads in each arm, `addr-symbols` for `(T*)0xADDR` table bases,
`+`/`|` swaps in packed expressions, local signedness), tries every local
toolchain at `-O2`/`-O3`/`-O4`, and reports the best word diff:

```powershell
python decomp/tools/match_lab.py --address 0x2aff00 --source draft.cpp
python decomp/tools/match_lab.py --address 0x2aff00 --source draft.cpp --apply
```

`--apply` writes only on an exact match, then records the winning toolchain,
optimisation level and `--defsym` set in the manifest. Its first use closed
`Pl_wep_set` and `Pl03_init`, both of which had resisted manual shaping because
the table bases were written with the wrong `lui` form.

## Call-containing functions: the DWARF symbol table

The leaf pipeline rejects any function that calls another, because the callee
bodies are not in the translation unit. Retail resolved each `jal` to an
absolute address, and the linker reproduces that encoding when the callee is
defined with `--defsym` (`decomp/probes/call_relocation.c` proves it).

Three tools turn that into a pipeline:

| Tool | Purpose |
|---|---|
| `retail_symbols.py` | reads every DWARF subprogram and writes `decomp/build/retail-symbols.json` (linkage name to address) plus a signature table |
| `ApplySignatures.java` | replays those signatures into the Ghidra project so the decompiler emits call arguments instead of `FUN_x();` |
| `call_draft.py` | turns a `BatchDecompile` dump into a compilable TU: declares each callee, rewrites `FUN_` calls with the right ABI types, and writes a `.defsyms` file |

```powershell
python decomp/tools/retail_symbols.py --signatures decomp/build/call-pipeline/signatures.tsv
# headless: ApplySignatures.java <signatures.tsv>
# headless: BatchDecompile.java <addresses.txt> <drafts.txt>
python decomp/tools/call_draft.py --decompiled <drafts.txt> --try --jobs 10
python decomp/tools/match_batch.py --call-drafts decomp/build/call-pipeline/drafts --apply
```

The draft-repair loop is four tools: `fix_draft_addresses.py` rewrites raw
`(void *)0x...` constants to linker symbols, `diff_batch.py` ranks every draft
by differing bytes under `-opt full`, `inspect_diff.py` prints the divergent
instructions, and `register_diff.py` copies a fixed draft into `src/` and
registers it only after a byte match. `optfull_batch.py` runs the whole draft
set with the retail optimiser settings.

`triage.py` classifies why a near miss still differs (branch displacement,
alignment pad, commutative operands, load width, register allocation) and
`flag_probe.py` tries the whole compiler optimisation surface on a single
candidate:

```powershell
python decomp/tools/triage.py decomp/build/last-batch-report.json `
    --drafts decomp/build/call-pipeline/drafts-256
python decomp/tools/flag_probe.py --address 0x144c20 --source draft.cpp `
    --defsym-file draft.defsyms --transform addr-symbols --transform pad-return
```

`beam_synth.py` is the deterministic synthesis engine: structural transforms,
similarity scoring, hashed candidates, resumable checkpoints, and an
exact-only apply path.

```powershell
python decomp/tools/beam_synth.py --address 0x173280 --source draft.cpp `
    --defsym-file draft.defsyms --depth 3 --beam 8 --apply
python decomp/tools/beam_synth.py --bench decomp/build/triage-300.json `
    --drafts decomp/build/call-pipeline/drafts-256 --count 10 --fresh
```

`asm_track.py` is a temporary fallback that reconstructs not-yet-recovered
tail-call bodies as editable MIPS assembly, and `asm_verify.py` is its gate.
Tail calls are C-recoverable with `-Cpp_exceptions=off`, so every recovered
function moves from this corpus to the C corpus; the target is an empty assembly
corpus. `tail_classify.py` defines the bucket and `recover_dispatchers.py`
recovers the 24-32 byte dispatcher family automatically. The two corpora are
counted separately:

```powershell
python decomp/tools/asm_track.py --pool tail
python decomp/tools/asm_manifest.py
python decomp/tools/asm_verify.py
python decomp/tools/coverage.py
```

The flag matrix closed none of the twenty closest misses, so the remaining
one-word gaps are source/allocator artefacts rather than a wrong compiler
build.

`ApplySignatures.java` matters more than it looks: without a prototype Ghidra
decompiles `heap->free(p)` as `FUN_0012c5c0();`, losing the arguments entirely.
With the DWARF prototype it emits `FUN_0012c5c0(param_1,param_2)`, and that text
is what the draft translator can turn into a linked call.

When a DWARF range has no linkage name (static or stripped records), `call_draft`
synthesises a signature from Ghidra's own prototype instead of dropping the
function. That raised the draft rate from 75% to 88% on the 257–512 byte pool.

The first 34 translated functions produced two exact matches (`pad_data_clear`,
96 bytes, and `old_offset_set`, 76 bytes) and several four-word near misses.

Mass recovery is now the next phase. The compiler and its flags are pinned
(3.0b38 with `-O3 -Cpp_exceptions=off`), the tail-call and dispatcher families
are C-recoverable, and the per-function gate is stable. What remains is source
recovery for the ordinary functions, not toolchain calibration.

## Historical compiler probes

The decomp.me archive lists Version 2.4 Engineering Build 0017 (2000-12-13) and Version 3.0 (2001-11-26). Both version banners ran locally. The 2.4 compiler and linker refused work with FLEXlm error `-1,359` for feature `Win32_Plugins_MIPS_PS2`. The 3.0 compiler compiled the probes and its archive has no `mwldps2.exe`. [decomp.me compiler releases](https://github.com/decompme/compilers/releases).

| Local archive under `decomp/build/toolchains` | Computed SHA-256 |
| --- | --- |
| `mwcps2-2.4-001213.tar.gz` | `0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e` |
| `mwcps2-3.0-011126.tar.gz` | `b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f` |
| `mwcps2-3.0b38-030307.tar.gz` | `db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276` |
| `mwcps2-3.0.1b119-040914.tar.gz` | `5c6984d5d52f21b62b6bc9161749bde7bb14e136fbee41f0f4df7fcee7b06c13` |

Version 3.0 build 38 and Version 3.0.1 build 119 both reported their archived version banners. Both compilers and both companion linkers stopped with FLEXlm error `-1,359` for `Win32_Plugins_MIPS_PS2`. A valid license for that feature is required to test these builds. Neither produced an artifact for comparison.

```powershell
$compiler = './decomp/build/toolchains/3.0-011126/mwccps2.exe'
& $compiler -c -O2 -o decomp/build/probe-3.0.o decomp/probes/probe.c
& $compiler -c -O3 -o decomp/build/probe-3.0-O3.o decomp/probes/probe.c
python decomp/tools/match.py inspect decomp/build/probe-3.0.o
```

Two `-O2` builds emitted the same 888-byte object with SHA-256 `6004b22bf5e812352628ad107b8cb51c9eafe873351d145bc15cc3c32966e985`. Its `.comment` contains `MW MIPS C Compiler (2.4.1.01)`. In both probes, `-O2` put a NOP in the return delay slot. With `-O3`, the final constant-building instruction or store moved into the return delay slot and each function became four bytes shorter. This demonstrates scheduling in this compiler build on the local probes. It does not establish which flags produced the game.

On the working 2001 Version 3.0 compiler, adding `-g` to the `-O3` command emitted legacy `.debug` and `.line` sections of type `MIPS_DEBUG`, as seen in the retail ELF. Its first compilation-unit record has the same unversioned producer string, `MW MIPS C Compiler`. Both probe text sections remained byte-identical with and without `-g` (12 and 8 bytes). This establishes that this compiler can emit the observed style of debug data while still producing the scheduled probe code. Its applicability to the retail build remains unresolved.

### Linked probe verification

GNU Binutils 2.45.1 from the Windows ps2dev release linked the historical objects with explicit emulation `-m elf32lr5900`. Its default `elf32lr5900n32` rejected them. The probe adapter pins the code address at `0x100000`. The linked reference contains no relocation sections, and its symbols place `probe_value` at `0x100000` (12 bytes) and `probe_store` at `0x100010` (8 bytes). GNU ld is used here to validate the pipeline on standalone probes. The retail linker and its behaviour remain unverified. [ps2dev releases](https://github.com/ps2dev/ps2dev/releases).

The Windows archive SHA-256 is `0340d272ce5e6f9d41a038bffa63dc4b916278999c98144b62196b80d14087ff`. The extracted linker is `ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe` under `decomp/build/toolchains`. It uses the adjacent 32-bit runtime files `libgcc_s_dw2-1.dll` and `libzstd.dll`, extracted respectively from `mingw-w64-i686-gcc-libs-15.2.0-9-any.pkg.tar.zst` and `mingw-w64-i686-zstd-1.5.7-2-any.pkg.tar.zst`. [MSYS2 package repository](https://repo.msys2.org/mingw/mingw32/).

```powershell
$compiler = 'decomp/build/toolchains/3.0-011126/mwccps2.exe'
$linker = 'decomp/build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe'
python decomp/probes/build_probe.py $compiler $linker decomp/probes/probe.c decomp/build/probe-reference.elf --opt=-O3
python decomp/tools/run_matches.py decomp/build/probes.json --attempts 2
python decomp/tools/run_matches.py decomp/build/probes.json --rebuild
```

The local `decomp/build/probes.json` manifest records SHA-256 `79cc7c82b0a6fd13086e07547ff6c7d99f98fa1e0191eeeeba6a255e688a7ff7` for the reference. To recreate that manifest, use the two symbol ranges above, set each source to `../probes/probe.c`, and add two variants calling `../probes/build_probe.py` with the compiler and linker paths relative to the manifest, followed by `{source}`, `{output}`, and `--opt=-O2` or `--opt=-O3`. Both fresh `-O2` builds differed from the reference. Both fresh `-O3` builds and both recorded rebuilds verified exactly, covering 20 probe bytes.

### Address-dependent probe

CodeWarrior emits `R_MIPS_GPREL16` for the external data load in `decomp/probes/relocation.c`. The test places the function at `0x100000` and resolves the external symbol to an absolute test address with GNU ld. It compares the encoded reference only. The test does not execute the probe or supply a backing object at that address.

```powershell
& $compiler -c -O3 -o decomp/build/relocation.o decomp/probes/relocation.c
foreach ($address in '0x108100','0x108104') {
    & $linker -m elf32lr5900 -Ttext 0x100000 -e probe_read_external "--defsym=probe_external=$address" -o "decomp/build/relocation-$address.elf" decomp/build/relocation.o
}
$reference = 'decomp/build/relocation-0x108100.elf'
$sha256 = (Get-FileHash $reference).Hash
python decomp/tools/match.py verify $reference decomp/build/relocation-0x108104.elf --sha256 $sha256 --address 0x100000 --size 8 --symbol probe_read_external
```

An independent relink using `0x108100` verified all eight bytes. Moving the external symbol four bytes changed the delay-slot word at `0x100004` from `0x8f820080` to `0x8f820084`, and verification exited 1. The relocatable object was rejected, and linking with the external symbol at `0x200100` failed because the displacement overflowed the relocation. This adds one verified standalone probe to the two above.

The direct-call probe in `decomp/probes/call_relocation.c` exercises `R_MIPS_26`. Build it with `-O3` as above and link with `-m elf32lr5900 -Ttext 0x100000 -e probe_call_external` plus `--defsym=probe_callee=0x101000`. Verify the symbol `probe_call_external` at `0x100000` with size `32`. A second link at the same callee address matched all 32 bytes. Linking with `--defsym=probe_callee=0x101004` changed only the `jal` word at `0x100008`, from `0x0c040400` to `0x0c040401`, and verification exited 1. The callee address is a linker symbol for testing and the resulting reference is used for comparison only. Across the original probes and both relocation probes, there are four independently authored functions with 60 verified bytes.

Run both relocation checks together with the compiler and linker paths from the linked probe section. The command recompiles the sources in a temporary directory, then checks each same-address relink and each expected single-word change. It prints JSON and exits nonzero if compilation, linking, or either comparison fails.

```powershell
python decomp/probes/check_relocations.py $compiler $linker
```

### C++ member-function probe

The independent `decomp/probes/member.cpp` builds with CodeWarrior 3.0. It exports `advance__12ProbeCounterFUi`, puts the object pointer in `a0` and the unsigned argument in `a1`, and accesses the two test fields at offsets zero and four from `a0`. This documents the observed calling convention for this probe. More complex types and calls need separate checks.

```powershell
$symbol = 'advance__12ProbeCounterFUi'
foreach ($build in 'reference','repeat','O2') {
    $opt = if ($build -eq 'O2') { '-O2' } else { '-O3' }
    & $compiler -c $opt -o "decomp/build/member-$build.o" decomp/probes/member.cpp
    & $linker -m elf32lr5900 -Ttext 0x100000 -e $symbol -o "decomp/build/member-$build.elf" "decomp/build/member-$build.o"
}
$reference = 'decomp/build/member-reference.elf'
$sha256 = (Get-FileHash $reference).Hash
python decomp/tools/match.py verify $reference decomp/build/member-repeat.elf --sha256 $sha256 --address 0x100000 --size 28 --symbol $symbol
```

Two independent `-O3` builds matched all 28 bytes. The `-O2` candidate was 32 bytes and differed at six word positions. GNU ld rejected the `-g` C++ object with a generic ELF relocation error, even when `-b elf32-littlemips` was specified. The verified builds omit `-g`; the debug object is usable for symbol inspection. There are now five verified standalone functions covering 88 bytes.

The independent virtual-dispatch probe in `decomp/probes/virtual_dispatch.cpp` exports `probe_dispatch__FR14ProbeTransformUi`. In this probe CodeWarrior loads the vtable pointer from offset zero of the object, loads the callee pointer from offset eight of the vtable, and calls through `t9` with `jalr`. The object also contains `.rel.exceptix` and `.rel.mwcats` relocations that refer to the function itself. This is evidence for this compiler and class shape only.

```powershell
$symbol = 'probe_dispatch__FR14ProbeTransformUi'
python decomp/probes/build_probe.py $compiler $linker decomp/probes/virtual_dispatch.cpp decomp/build/virtual-reference.elf --opt=-O3 --entry $symbol
python decomp/tools/run_matches.py decomp/build/virtual-probes.json --rebuild
```

The local manifest selects the symbol at `0x100000`, size 40 bytes, and uses the same adapter arguments with `--opt=-O2` and `--opt=-O3`. A fresh `-O3` build and a recorded rebuild matched all 40 bytes. The `-O2` candidate was 44 bytes and differed at five word positions. The total is six verified standalone functions and 128 bytes.

The independent three-method interface in `decomp/probes/virtual_slots.cpp` confirms the later slot offsets for this compiler and class shape. Both functions load the table pointer from `0(a0)`; the second method loads its call target from byte offset 12 and the third from offset 16 before `jalr t9`. Both `-O3` functions matched the linked reference and rebuilt exactly (40 bytes each). The offsets agree with the two most frequent retail instruction patterns. This does not identify any retail class or method.

```powershell
$entry = 'probe_second__FR10ProbeSlotsUi'
python decomp/probes/build_probe.py $compiler $linker decomp/probes/virtual_slots.cpp decomp/build/virtual-slots-reference.elf --opt=-O3 --entry $entry
python decomp/tools/run_matches.py decomp/build/virtual-slots-probes.json --rebuild
```

The local manifest verifies the entry at `0x100000` and `probe_third__FR10ProbeSlotsUi` at `0x100030`. Both symbols use the same build arguments, so the two comparisons in rebuild mode share one compiler/linker invocation. There are eight verified standalone functions covering 208 bytes.

Rebuild and check all twelve standalone functions with one command. It creates fresh outputs in temporary directories and needs no existing manifests or results. Ten functions compare independent `-O3` builds and check that `-O2` still differs. Two compare repeated links and check the exact instruction changes caused by moving an external symbol. The suite also checks all twelve function SHA-256 hashes against a baseline measured with CodeWarrior 3.0 (2001-11-26) and GNU ld 2.45.1. That catches shared code-generation drift across two fresh builds. The command emits the observed hashes and comparison results as JSON and returns a nonzero exit status on failure.

The indexed dispatch probe in `decomp/probes/indexed_dispatch.c` checks an unsigned index before calling through a three-entry function-pointer table. The linked table uses four-byte slots and contains the three helper addresses. In the 72-byte `-O3` function, CodeWarrior puts the index shift between `lui` and `addiu`, then adds the index, loads the slot, and calls through it. The table-reference scan recognizes this scheduling pattern. The `-O2` build is 88 bytes and differs at 21 word positions.

The mixed floating-point probe in `decomp/probes/mixed_float.c` takes arguments of types `float, int, float, float`. The first, third, and fourth arguments arrive in `f12`, `f13`, and `f14`. The integer argument arrives in `a0` and is moved to the FPU and converted. The result returns in `f0`. A separately compiled caller passes a constant integer in `a0` while putting the extra floats in `f13` and `f14`, corroborating the argument placement for this signature. The 28-byte `-O3` build matches its pinned baseline. The `-O2` build is 32 bytes and differs at three word positions. The full suite verifies 308 standalone function bytes.

The aggregate-return probe in `decomp/probes/aggregate_return.c` returns a 20-byte structure. The callee receives the caller's result buffer in `a0`, its first explicit unsigned argument in `a1`, and the float argument in `f12`. The separately compiled caller passes a stack address in the call delay slot and reads the returned fields from caller-owned storage. The probe stores the computed weight as a float because an earlier unsigned conversion emitted an external `fptoui` helper. The 104-byte `-O3` function matches its pinned baseline, and the 116-byte `-O2` build differs at 27 word positions. The full suite now verifies 412 standalone function bytes.

The debug-enabled standalone object records a direct type reference to `ProbeAggregate` with a recorded size of 20 bytes. The retail scan found zero direct class, struct, or union return types among 5,456 mapped function records. The retail return metadata includes pointers to class records, which the scan excludes. This gives no evidence of aggregate returns in the current sample or inventory through this encoding. It leaves other representations and functions outside DWARF coverage open. No aggregate-specific supplement was added to the pilot.

```powershell
python decomp/tools/aggregate_signatures.py SLES_529.50 --pilot decomp/build/retail-pilot-with-abi.json
```

A retail metadata scan found 181 signatures with recorded unmodified floating-point arguments or returns, including 113 with both floating-point and integer arguments. None appear in the 34-range pilot. The counts exclude pointers and references to floating-point values and depend on the available parameter records. One short example, `classAVOID_OBJ::form_set` at `0x328bd0`, records an object pointer, an integer and three floats. R5900 disassembly shows the object base in `a0`, the integer in `a1`, and the float values in `f12`, `f13`, and `f14`. This agrees with the standalone probe's use of separate integer and floating-point argument registers for these signatures.

```powershell
python decomp/tools/float_signatures.py SLES_529.50 --pilot decomp/build/retail-pilot-with-gp.json > decomp/build/retail-float-signatures.json
```

The expanded pilot adds two ranges from each of three floating-point signature groups: mixed integer and floating-point arguments, floating-point arguments without a recorded integer argument, and a floating-point return without a recorded floating-point argument. The pools contain 113, 43 and 25 ranges respectively. The original 34 addresses stay intact, and the refresh uses the resulting 40-range sample for context reports. Keep the six targeted cases separate from the size-band throughput estimate.

```powershell
python decomp/tools/pilot_sample.py SLES_529.50 --gp-report decomp/build/retail-gp.json --float-report decomp/build/retail-float-signatures.json > decomp/build/retail-pilot-with-abi.json
```

```powershell
python decomp/probes/check_all.py $compiler $linker
```

The optimisation profile reports function addresses, sizes and byte hashes, and checks address and hash equality against the pinned `-O3` baseline. The two fixed-address relocation probes are outside this profile. The initial five-profile sweep measured nine functions across 35 translation-unit builds. The expanded profile covers ten functions with `-O0` through `-O4`, plus `-O3 -Op` and `-O3 -Os`. It completed 56 builds and 70 function measurements. The driver accepts `-Op` and `-Os`. Direct use of the advertised `-opt speed` and `-opt space` spellings produced unknown-option warnings in this build.

The independent `fixed_sum.c` probe sums eight values. CodeWarrior produced a 68-byte straight-line function with `-O3 -Op` and a 48-byte loop with `-O3 -Os`, identical to the pinned default `-O3` output. The aggregate-return probe also differed between the speed and space modes. These results help order compiler experiments on similar standalone code. They do not identify the retail settings. The standalone verification suite now covers 460 function bytes.

The retail scheduling scan counts exact `jr ra` encodings and PC-relative branches that target an earlier word in the same DWARF range. It found 4,453 nonzero return delay slots and 653 zero words, plus 3,179 local backward branch sites. The 40-function pilot contains 30 nonzero and seven zero return slots, plus 38 local backward branches. Nonzero words are a proxy for scheduling, and backward branches are a proxy for loops. Neither uniquely identifies an optimisation level. For example, the fixed-sum probe has a zero return delay slot at both `-O2` and `-O3`. The mixed-float probe fills that slot at `-O3`.

```powershell
python decomp/tools/schedule_inventory.py SLES_529.50 --pilot decomp/build/retail-pilot-with-abi.json
```

```powershell
python decomp/probes/profile_optimisation.py $compiler $linker > decomp/build/standalone-optimisation-profile.json
```

Read-only inspection of the three retail ranges found a return in each, no direct calls or branches, and no embedded absolute addresses. The return delay slot contains a byte store in `set_draw_page` and an unsigned comparison in `model_valid_check`. `_CpCB_Null` contains a synchronization instruction and a COP0 instruction, so it is a lower priority for an ordinary C code-generation comparison.

### Retail function context

```powershell
$objdump = 'decomp/build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump.exe'
python decomp/tools/function_context.py SLES_529.50 --objdump $objdump set_draw_page model_valid_check _CpCB_Null
```

The command disassembles each selected DWARF PC range with R5900 GNU objdump. It extracts the exact range into a temporary file because direct ELF disassembly can also print bytes from the non-loaded debug sections at the requested addresses. It scans the 5,456 mapped DWARF ranges for direct `j` and `jal` instructions that target selected entry addresses. The scan does not resolve register-indirect calls, data references, branches, or code missing from the inventory. Overlapping source ranges can attribute the same site to more than one source range.

The outgoing `jal` report distinguishes exact DWARF entry targets, targets inside a mapped range, and targets outside the DWARF inventory. In the 34-range pilot it found 252 outgoing calls. Of those, 216 target named DWARF entries and 36 point to 15 distinct addresses outside the inventory. All 15 addresses are within the executable load segment. Their names and boundaries remain unclassified. Summary mode retains counts for each category.

Across the full DWARF inventory, the direct-call scan found 29,647 unique `jal` sites. Of those, 25,817 target exact DWARF entries and 3,830 target 189 distinct addresses outside the inventory. All 189 addresses map to file-backed executable bytes. The most frequently called are `0x103000` (491 sites), `0x103220` (360), and `0x103268` (320). These are candidates for boundary analysis. A call destination and executable mapping alone do not establish a function's identity or extent.

A separate scan checks aligned file-backed load-segment words outside the known DWARF ranges for exact matches to function entry addresses. It found 2,991 candidate words pointing to 2,111 distinct entries. Of the candidate storage addresses, 276 coincide with a named DWARF variable. For example, the first word at `pl00_move_tbl` equals the entry address for `Pl_move_wait`. No candidate matched `_CpCB_Null`. The mixed load segment includes unclassified code and data, so exact word equality alone is only pointer evidence. Computed addresses and words within DWARF function ranges are outside this scan.

```powershell
python decomp/tools/pointer_candidates.py SLES_529.50 > decomp/build/retail-pointer-candidates.json
```

The typed table scan uses DWARF variable locations and fixed one-dimensional array bounds. It selects arrays whose element record is a pointer to a subroutine type and reads the file-backed slots as 32-bit little-endian addresses. It found 277 tables with 1,723 nonzero slots, all pointing to exact DWARF function entries, and 1,071 zero slots. For example, `pl00_move_tbl` has 69 slots, with 48 exact targets and 21 zeros. This provides stronger evidence for those initial table contents than scanning for equal words alone. It does not establish which slots are used or changed at runtime and excludes tables with unsupported type descriptions or no file backing.

```powershell
python decomp/tools/typed_pointer_tables.py SLES_529.50 > decomp/build/retail-typed-pointer-tables.json
```

Cross-reference the typed tables with the direct-call inventory to find targets with no observed `jal` from the mapped DWARF ranges. The tables contain 1,335 distinct targets. Of those, 1,317 have no such direct call and account for 1,694 table slots. The most frequent example is `Salvo_check_ok_com`, present in 150 slots. This is evidence for a stored reference. Calls from code outside the inventory or through other transfer instructions are outside this comparison.

```powershell
python decomp/tools/typed_pointer_tables.py SLES_529.50 --calls decomp/build/retail-call-inventory.json > decomp/build/retail-typed-pointer-tables.json
```

The table-reference scan finds adjacent `lui` and `addiu` or `ori` instructions that construct an exact typed table address. It found 167 sites referencing 162 tables. At 78 sites across 75 tables, the next four instructions scale an index by four, add it to the table base, load the slot, and call through it with `jalr`. GNU objdump confirms this sequence for `pl00_move_tbl` in `Pl00_main`: the address pair starts at `0x16dc5c`, the slot load is at `0x16dc6c`, and the call is at `0x16dc70`. A bounded scan adds two cases with up to four intervening instructions between the address pair and the four-instruction dispatch. It stops at control transfers, writes to the table register, and unrecognized instructions. For example, `unit_move` sets up another argument between forming the address of `unit_task_jmp_tbl` and indexing the table. This is local dispatch evidence and does not determine the runtime index.

The scan also recognizes the standalone indexed probe's schedule with the index shift between the high and low address instructions. It requires the shift to preserve the high-address register and checks the register flow through the add, load, and call. This adds 13 address sites and one full dispatch to the retail report, for 180 sites across 170 tables and 81 dispatches. GNU objdump confirms the added dispatch in `ctrl26_move_main`, through `zedged_area_think_tbl`, at `0x3ab98c`.

```powershell
python decomp/tools/table_references.py SLES_529.50 --tables decomp/build/retail-typed-pointer-tables.json > decomp/build/retail-table-references.json
```

The function context command can join either report through `--typed-tables` or `--table-references`. Full output includes incoming slot addresses and outgoing dispatch sites. Summary mode includes the counts. Each evidence report must have the same executable SHA-256. For example, the combined report shows two typed dispatches in `Pl00_main` and 150 incoming typed table slots for `Salvo_check_ok_com`.

```powershell
python decomp/tools/function_context.py SLES_529.50 --summary --address 0x16dc20 --address 0x3b0fe0 --typed-tables decomp/build/retail-typed-pointer-tables.json --table-references decomp/build/retail-table-references.json
```

Use `--gp-references` and `--absolute-references` to include data evidence in the same lookup. Full mode provides instruction and target addresses, backing, and available variable names. The `gp` entries keep their base assumption. Summary mode gives counts by method and the number with names. The full refresh supplies both reports to the 40-function pilot. An example query found 18 `gp` sites in `pad_vib`, ten with names, and six named sites in `resource_set_core`, five from adjacent `lui` pairs and one `gp`-relative.

```powershell
python decomp/tools/call_inventory.py SLES_529.50 > decomp/build/retail-call-inventory.json
```

The bounded leaf scan starts at the 189 untracked direct-call destinations. It looks for `jr ra` and its delay slot before another recognized control transfer, known entry, or the 64-word limit. It found 38 straight-line candidates totaling 1,532 bytes. Nineteen contain COP2 instructions. The four most frequently called destinations have candidate sizes of 44, 20, 24, and 20 bytes respectively and all use COP2. R5900 objdump confirms VU0 operations and returns in those examples. These are inferred ranges. They are kept out of the DWARF inventory and verified-match denominator. Branching entries such as `0x125d58` need a control-flow analysis.

```powershell
python decomp/tools/leaf_candidates.py SLES_529.50 --calls decomp/build/retail-call-inventory.json > decomp/build/retail-leaf-candidates.json
```

The bounded control-flow trace handles direct jumps and calls, standard conditional and branch-likely instructions, and returns with their delay slots. It follows the continuation of a direct call and leaves the callee outside the trace. Unsupported transfers and reachable addresses outside the supplied window are reported as unresolved. At `0x125d58` the trace found 48 contiguous reachable words (192 bytes), eight branch edges, and a return at `0x125e10` with its delay slot at `0x125e14`. A deliberately truncated window omitted the delay slot and produced no candidate size. The 192-byte extent is a control-flow candidate. It stays outside the DWARF and verified-match counts.

```powershell
python decomp/tools/trace_range.py SLES_529.50 0x125d58 0x125e40 > decomp/build/retail-trace-125d58.json
```

The batch trace caps each window at the next known or called entry, the executable segment end, or 512 words, whichever comes first. It handles signed-zero REGIMM branches, classic coprocessor condition branches, and indirect calls that link through `ra`; the indirect call continuation is traced with the callee unresolved. The first batch found 105 candidates (13,192 bytes). With the additional control-flow cases it traced all 189 untracked call targets and found 138 candidates (24,136 bytes), preserving the earlier candidate extents. The remaining 51 have no proposed extent. Unsupported instructions, including system calls and non-return indirect jumps, stay visible in the report with their encoded words. A successful trace remains a candidate, and the DWARF inventory and verified-match denominator remain the same.

A separate pattern check recognizes 21 syscall wrapper candidates (336 bytes) among the 51 unclassified targets. Each loads a signed immediate into `v1`, executes `syscall`, then ends with `jr ra` and a NOP delay slot. The general trace still stops at the syscall. The pattern report records the selector immediate and observed extent without assigning a service name or assuming the syscall returns. The longer syscall sequence at `0x10fba8` does not match this shape. Thirty call targets now have neither an ordinary candidate extent nor a wrapper pattern.

The batch trace also records an out-of-window direct jump as a possible tail transfer when its destination exactly matches a DWARF or independently indexed direct-call entry. Three contiguous ranges totaling 480 bytes meet this criterion and have no other trace blockers: `0x10f5d8`, `0x112e68`, and `0x112f00`. All jump to `0x118df0`, itself a directly called entry. The report leaves other out-of-window jumps unresolved and keeps these three separate from ordinary candidates and syscall wrappers. Twenty-seven targets remain outside all three categories. Entry evidence does not prove that a transfer follows a tail-call ABI.

Eleven more targets have observed returns and no unresolved edges but contain gaps between reachable words. The report records each reachable span separately. These eleven traces reach 4,168 bytes, with 76 intervening bytes skipped. For example, `0x11f6b0` has four spans separated by three zero words. The skipped bytes are excluded from reachable coverage, and the report gives no contiguous candidate size for these traces. Sixteen targets remain outside all four categories.

Three of those sixteen have a normal return path and a `break` in a branch-likely delay slot. The trace records the exceptional path at the instruction and follows the fall-through when the branch can be skipped. It does not infer what the exception handler does. These three targets reach 1,908 bytes and are reported separately. Thirteen remain outside all five categories.

Five of those thirteen share an exact 20-byte wrapper pattern. They allocate 16 stack bytes, save and reload `ra`, then jump directly and restore `sp` in the delay slot. The wrappers account for 94 incoming call sites. Their destinations map to file-backed executable bytes but lack exact DWARF or direct-call entry evidence, so the report identifies the wrapper pattern and leaves the jump destinations unresolved. Eight of the original 189 targets now remain outside the six reported categories.

At `0x113318`, the trace reaches 60 bytes in two spans and finds back edges, direct calls, and no observed return or unresolved continuation. The report marks this as a closed cycle under the tracer's model, which follows the instruction after each call and leaves callee behaviour unexamined. This is not a runtime no-return guarantee. The seven remaining targets comprise four out-of-window direct jumps, two indirect jumps whose destinations are unresolved, and one longer syscall sequence.

One of the two indirect jumps was resolved in an individual trace. At `0x1014e0`, a bounds check at `0x101524` limits the taken table path to indices below 59. The following code scales the index by four, loads from table base `0x00496740`, and jumps through the value at `0x101544`. The 59 file-backed entries yield six distinct targets inside the scan window. With those reviewed inputs, the trace reaches a contiguous 484-byte candidate range and a return at `0x1016bc`. The batch report retains its unattended result. The other indirect jump, at `0x1003bc`, loads its destination from runtime data and remains unresolved.

For the runtime jump, the trace from `0x100390` covers 52 contiguous bytes through `jr t9` at `0x1003bc` and its delay slot at `0x1003c0`. Both routes reach that transfer. The report records this as an indirect-exit candidate with the destination unresolved. It is excluded from the ordinary boundary count. With the reviewed jump table and this classification, five targets remain outside all reported categories.

Two of those five have out-of-window jumps to the exact 16-byte syscall-wrapper pattern. The trace from `0x1003c8` reaches a 400-byte possible extent and has jumps to the wrapper at `0x10e8e0` (selector 2). The trace from `0x1122a0` reaches 412 bytes and jumps to `0x10f0e0` (selector 121), alongside its already indexed external target. These are possible tail-transfer extents, with no inference about syscall behaviour. There are now five tail-transfer candidates covering 1,292 bytes and three original call targets outside all reviewed categories.

```powershell
python decomp/tools/trace_range.py SLES_529.50 0x1014e0 0x1016c8 --jump-table 0x101544 0x496740 59
```

The reviewed table evidence is also recorded in `decomp/config/retail-jump-tables.json`. The optional batch input checks the executable SHA-256, requires each table to correspond to an untracked target, and validates its file mapping, targets, and reachable jump instruction. The reviewed batch adds the 484-byte range for a total of 139 ordinary candidates covering 24,620 bytes. The batch without this input still reports 138 ordinary candidates. Both reports leave inferred ranges outside the verified-match denominator.

The reviewed input also records two external jump destinations that begin immediately after a neighbouring `jr ra` and its stack-restore delay slot. The batch validates those predecessor words and requires a reachable out-of-window jump to each destination. The trace from `0x10f658` then proposes 20 bytes before jumping to `0x10f530`. The trace from `0x119058` proposes 84 bytes before jumping to `0x11ad70`. The reviewed report has seven possible tail-transfer extents (1,396 bytes).

The final target, `0x10fba8`, has a 148-byte conditional extent through the return at `0x10fc34` and its delay slot, assuming the syscall at `0x10fbb8` resumes at the next instruction. The reviewed input pins the syscall site and selector `-47`, and the batch checks the immediate load and reachable instruction. This case has its own category. All 189 original untracked direct-call targets now appear in exactly one reviewed category. Candidate extents and conditional traces stay outside the verified-match denominator.

```powershell
python decomp/tools/trace_candidates.py SLES_529.50 --calls decomp/build/retail-call-inventory.json --reviewed-jump-tables decomp/config/retail-jump-tables.json > decomp/build/retail-trace-reviewed.json
```

```powershell
python decomp/tools/trace_candidates.py SLES_529.50 --calls decomp/build/retail-call-inventory.json > decomp/build/retail-trace-candidates.json
```

Select exact addresses with repeatable `--address` arguments or load the complete sample with `--pilot`. The latter checks the executable hash and each requested address and size. The combined pilot report covers 34 ranges and 8,423 disassembled words, with 110 direct incoming reference records.

The context report also reads legacy `.line` tables at the offsets recorded in each compilation unit. It exposes source basenames and the line rows whose addresses fall inside the requested function range. All 34 pilot ranges have rows, for a total of 2,202. A separate inventory check found at least one in-range row for each of the 5,456 mapped functions. Line rows can repeat or move backwards in optimized code. They are debug metadata and cannot recover source text or provide a reliable source line count. [DWARF 1.1 line table format, section 3.10](https://ftp.linuxfoundation.org/pub/dwarf/dwarf_1_1_0.pdf).

Full context includes each subprogram's recorded return type, direct formal-parameter children, and the vendor string attribute `0x2008`, which contains mangled names. The scan decoded all 5,456 subprogram records and found 5,437 mangled-name strings and 9,253 formal-parameter records. The return and parameter records contain 5,959 user-defined type reference occurrences. All point to readable records and 5,862 point to records with names. For example, `set_draw_page` records a `void` return, a `this` pointer to `classPRINT`, and an unsigned-char parameter named `page`. The report preserves the raw type encodings and exposes recorded modifiers and the referenced record's name and tag. An empty parameter list means no direct parameter records were present. It does not establish that the function takes no parameters. [DWARF 1.1 type attributes, sections 2.5, 4.8 and 4.9](https://ftp.linuxfoundation.org/pub/dwarf/dwarf_1_1_0.pdf).

Formal-parameter locations are preserved as raw bytes and decoded for simple register, register-relative and absolute forms. Across the retail inventory, 8,839 describe registers, 289 are register-relative, and 125 use the CodeWarrior floating-register operation observed as `0x80`. A standalone debug build that keeps three floats live across a call emits `0x80` with operands 22, 21 and 20. Its disassembly moves the corresponding arguments into `f22`, `f21` and `f20`. The report applies this interpretation to unmodified float parameters in CodeWarrior units and preserves the raw bytes. Optimized debug locations do not establish which registers held the original arguments on entry. [DWARF 1.1 location descriptions, sections 2.4 and 4.7](https://ftp.linuxfoundation.org/pub/dwarf/dwarf_1_1_0.pdf).

Full context also includes local variable records found by walking each subprogram's lexical blocks. The inventory contains 13,852 such records, of which 155 appear in the 40-function pilot. The report retains each variable's type, location, and enclosing block chain, including PC bounds where present. The full inventory has 9,905 register, 2,530 register-relative, 817 floating-register, and 600 absolute locations in these blocks. These are recorded debug locations and scope ranges, with no inference about the variable's runtime value or lifetime outside the available metadata.

For an instruction-level lookup, `pc_context.py` returns all enclosing DWARF function ranges, nearest recorded line rows and locals whose recorded lexical scopes include the address. It marks exact source-line entries and keeps earlier rows as approximate context. Scope bounds are end-exclusive. No objdump is required. For example, `0x328bd8` maps exactly to line 73 of `c_avoid_obj.cpp`; the local `pWork` is in recorded scope at `0x157920` and falls outside that scope at `0x1579b8`.

```powershell
python decomp/tools/pc_context.py SLES_529.50 0x328bd8 0x157920 0x1579b8
```

Use the type record offset from the full context report to inspect the recorded byte size and direct members of a class, structure or union. The tool decodes constant-plus-base member locations and preserves other location expressions as raw bytes. Layouts of base classes, nested aggregates and arrays need separate interpretation. For example, `classADJ_SCR_MAN` records `mpModel_work_tag` at offset 88, consistent with the load from `88(a0)` in `model_valid_check`. [DWARF 1.1 location descriptions, sections 2.4 and 4.7](https://ftp.linuxfoundation.org/pub/dwarf/dwarf_1_1_0.pdf).

```powershell
python decomp/tools/type_layout.py SLES_529.50 0x6e667 0xd9cb4
```

Use `--member-offset` to resolve an exact byte displacement through embedded aggregate members with recorded sizes. The lookup follows embedded class, struct and union records and preserves multiple paths when they share an offset. It stops at pointers and unrecognized location expressions. For `classPRINT`, displacement 4,137 resolves to the unsigned-char field `mMoji.Set_page_no`, which corresponds to the byte store in the return delay slot of `set_draw_page`.

```powershell
python decomp/tools/type_layout.py SLES_529.50 0x6e667 --member-offset 4137
```

Pass an array's DWARF record offset to inspect its recorded constant bounds and element type. Within `PRINT_WK`, the metadata describes `Moji_buff` as 4,096 unsigned chars and `pTex_handle` as six pointers to `classTEX_HANDLE`. The decoder keeps bounds as recorded and leaves the element count unset for inverted bounds. Aggregate member lookup resolves exact element starts for one-dimensional arrays with a recorded byte-aligned stride or an unmodified character element type. For example, `classPRINT` offset 4,095 resolves to `mMoji.Moji_buff[4095]` and offset 4,096 resolves to the next member, `mMoji.pBuff_ptr`. Dynamic bounds and unrecognized encodings remain raw. [DWARF 1.1 array format, sections 3.8.3 and 4.12](https://ftp.linuxfoundation.org/pub/dwarf/dwarf_1_1_0.pdf).

```powershell
python decomp/tools/type_layout.py SLES_529.50 0x711d3 0x713d5
```

Each selected range also lists its linking `jalr` instructions, source and link register numbers, and up to two preceding instructions. The pilot has 15 such sites in six ranges. Fourteen load `t9` from offset zero of `a0`, then load a second pointer from offset 12 or 16 and call through it. This is consistent with the standalone probe's virtual-dispatch shape. The comparison does not establish the retail types or targets. The remaining site calls through `v0` after a stack-relative pointer load.

The full DWARF scan observed 3,170 unique linking `jalr` sites. Of those, 2,801 follow the contiguous two-load pattern: load a pointer from `0(a0)`, reload the same destination register through that pointer, then call through that register. Offset 12 accounts for 888 of those sites and offset 16 for 1,886. This is an instruction-pattern inventory. It does not identify virtual methods or resolve their call targets, and it omits equivalent sequences with intervening instructions.

```powershell
python decomp/tools/indirect_inventory.py SLES_529.50 > decomp/build/retail-indirect-calls.json
```

```powershell
python decomp/tools/function_context.py SLES_529.50 --objdump $objdump --pilot decomp/build/retail-pilot-with-gp.json > decomp/build/retail-pilot-context.json
```

For triage, use `--summary` to keep range boundaries, compilation units, call counts, and source-line bounds without invoking objdump. For the 34-range pilot the summary was 22,137 bytes versus 709,469 bytes for full context. A local run took 0.83 seconds versus 2.65 seconds for full context. These are output bytes and elapsed time, with no model token measurement. Request full context by exact address when reviewing an individual function.

```powershell
python decomp/tools/function_context.py SLES_529.50 --summary --pilot decomp/build/retail-pilot-with-gp.json > decomp/build/retail-pilot-summary.json
```

| Retail range | Direct references observed | Return delay slot |
| --- | --- | --- |
| `set_draw_page`, `0x13d0c0` | One, from `ctrl01_mode_change_check` at `0x29bc2c` | `sb` |
| `model_valid_check`, `0x145f00` | Six, including `Adj_scr_floor_height_check_main` and `wall_adj` | `sltu` |
| `_CpCB_Null`, `0x1480e0` | Zero in the direct scan | `ei` |

The first two ranges provide context for observing argument register usage and return delay slots at known call sites. The third needs a separate investigation of references to its address and the use of interrupt control.

## Decompilation effort estimate

These are planning assumptions for a hypothetical authorised matching effort, with zero retail matches available to calibrate throughput. The ranges and byte counts are measured. The engineering hours are assumptions per range, including routine analysis, source work, and match iteration once a working toolchain is established.

| Function size | Ranges | Bytes | Assumed hours per range |
| --- | ---: | ---: | ---: |
| 1–32 bytes | 593 | 11,540 | 0.25–1 |
| 33–128 bytes | 1,118 | 89,900 | 0.5–2 |
| 129–512 bytes | 2,108 | 629,880 | 1–4 |
| 513–2,048 bytes | 1,386 | 1,306,104 | 3–12 |
| Over 2,048 bytes | 251 | 940,472 | 8–40 |

The median range is 284 bytes. Ranges of at most 128 bytes make up 31% of functions and 3.4% of inventoried bytes. Ranges above 512 bytes make up 30% of functions and 75% of bytes.

Budget two to six engineer-weeks for toolchain identification and a representative 20–30 function pilot once usable compiler and linker candidates are available. Use the pilot to measure time per size band, source complexity, and the fraction blocked by tooling. The illustrative size-band model totals roughly 9,000–38,000 engineering hours, or about 5–21 full-time engineer-years at 1,800 hours per year. It excludes whole-executable reconstruction, data and assets, untracked code, and exceptional compiler or linker problems. There is no defensible calendar forecast for exact executable parity until the toolchain and representative matches are established.

Generate a read-only pilot baseline with five ranges per size band. The sampler sorts by size and address and selects the midpoint of each equal-sized slice through that ordering.

```powershell
python decomp/tools/pilot_sample.py SLES_529.50 > decomp/build/retail-pilot.json
```

The 25 sampled ranges had no `jal` or linking `jalr` sites in the ten ranges up to 128 bytes. Thirteen of fifteen larger ranges had at least one such site. The counts come from instruction-word encodings. They do not capture all transfers or dependencies, and they do not measure engineer time. The equal allocation across size bands is for comparing bands. Use each band's population when extrapolating any future timed results.

Use the `gp` reference report to add a dependency-focused supplement without changing the 25-range sample. The sampler checks the input report's executable hash, excludes baseline addresses, and selects three ranges per storage group. The eligible pools contain 75 file-backed-only ranges, 365 zero-fill-only ranges, and four ranges with both. Keep these nine supplemental cases out of the size-band throughput calculation because they were selected for a specific dependency.

```powershell
python decomp/tools/pilot_sample.py SLES_529.50 --gp-report decomp/build/retail-gp.json > decomp/build/retail-pilot-with-gp.json
```

### Comparisons with other PS2 projects

- Shadow of the Colossus reports 6,531 of 7,869 game-module functions as matching C. Its whole-file assembly rebuild and matching-C progress are separate checks, and its game-module denominator excludes identified SDK routines and handwritten assembly. It reports Sony EE-GCC 2.96 with `-O2 -G0`, which differs from our Metrowerks evidence. [Project status and counting rules](https://github.com/TheRealestNwah/sotc-decomp).
- Tourist Trophy reports 22,501 of 31,593 functions matched (71.2%) and 32.3% of code bytes at its October 2026 snapshot. Its full-build figure is 21,432 C/C++ functions linked at their original addresses. The project credits AI agents for much of the matching and identifies 3,232 functions shared with already matched Gran Turismo 4 functions. Its tooling groups duplicates, keeps a history of failed hypotheses, and ranks work using likely byte yield and cost. [Project status](https://github.com/gustavocanepa/tt-decomp) · [Tooling](https://github.com/gustavocanepa/tt-decomp/blob/master/TOOLS.md).

The published progress counts give useful precedent but no transferable tokens-per-function benchmark. For a timed pilot, report first-attempt and eventual match rates, compiler attempts, wall time, human review time, verified bytes, and model tokens where available. Include unsuccessful work in the cost totals and report by size band. This makes it possible to compare deterministic analysis, repeated builds and model-assisted work without attributing shared-code throughput to the model.

The local duplicate scan groups exact bytes in the mapped retail ranges. Use one representative for initial analysis and retain every original address for independent verification. Encoded bytes can have different meanings at different addresses or with different runtime register values, so the groups only measure repeated input.

```powershell
python decomp/tools/duplicate_ranges.py SLES_529.50 > decomp/build/retail-duplicates.json
```

The scan found 46 groups containing 293 ranges. Choosing one representative per group removes 247 redundant initial reads (4.5% of the inventory), covering 7,684 bytes (0.26%). This modest byte share gives no basis for applying Tourist Trophy's cross-title reuse rate or reducing the existing project estimate.

## Build, compare, and rebuild a local source corpus

Create a JSON manifest for a reference ELF and independently authored probes. Paths are relative to the manifest directory. Replace the example hash and supply a local build adapter that compiles the source, links its function at the given address, and writes a fresh ELF with a sized function symbol.

```json
{
  "original": "reference.elf",
  "sha256": "REPLACE_WITH_REFERENCE_SHA256",
  "functions": [
    {
      "address": "0x100000",
      "size": 8,
      "symbol": "probe",
      "variants": [
        {
          "source": "src/probe.c",
          "command": ["python", "build_probe.py", "{source}", "{output}", "0x100000"],
          "inputs": ["build_probe.py"]
        }
      ]
    }
  ]
}
```

```powershell
python decomp/tools/run_matches.py decomp/build/probes.json --attempts 5 --seconds 120
python decomp/tools/run_matches.py decomp/build/probes.json --rebuild --seconds 120
```

Use a manifest you trust, since its commands run locally. The runner tries up to the specified number of variants per range within a shared build time budget. Each subprocess receives at most the total seconds divided by the attempt limit. It ranks successful comparisons by differing word count, stops on exact equality, and records coverage and the best observed result in `probes.results.json`. Subsequent runs try the previous best first and record fresh results. Rebuild mode checks recorded exact matches against the current manifest and source hash, recompiles them, and leaves the discovery ledger intact. A nonzero exit indicates incomplete verification or an input error. Keep the adapter, compiler, linker scripts and other dependencies pinned separately. The runner hashes the named source and reference, and it checks the resulting machine bytes.

If a discovery run fails or produces a worse comparison, the ledger keeps the stronger historical result under `retained_best` while its source hash, symbol, range, command and declared build inputs still agree. Current coverage counts only results verified in that run. Rebuild mode can retry a retained exact match and still requires a fresh byte comparison.

The optional variant `inputs` list names build dependencies to hash, such as the adapter, compiler, linker, libraries or linker scripts. Relative paths are resolved from the manifest. The runner records the hashes, checks them again after each subprocess build, and uses them to decide whether a cached build or previous result is eligible. Dependencies outside this list are outside the hash check. Existing manifests without `inputs` remain usable.

The checked-in `decomp/config/basic-probes.json` manifest pins the two-function reference ELF and declares the adapter, both executables, and three runtime DLLs as inputs. Generate `decomp/build/probe-reference.elf` with the linked probe command above. Then run discovery and rebuild with `--state` to keep the results in the ignored build directory. The runner rejects a ledger path that would replace the manifest, a candidate input, or the reference ELF.

```powershell
python decomp/tools/run_matches.py decomp/config/basic-probes.json --state decomp/build/basic-probes.results.json
python decomp/tools/run_matches.py decomp/config/basic-probes.json --state decomp/build/basic-probes.results.json --rebuild
```

Each discovery run writes a compact results ledger: per range it stores only the current verdict (`best`, `retained_best`, `error`) plus the source hash, dependency hashes, variant and differing-word count needed to re-verify. Full attempt records are not embedded. Pass `--history PATH` to append compact attempt records to a separate JSONL file; routine runs never read that file, so ledger loading stays proportional to the manifest rather than to accumulated history. Rebuild mode leaves both files intact. The history does not skip a build automatically, since toolchain dependencies can change without a command change.

Within a single run, functions with the same resolved source path, source hash, build arguments, and declared dependency hashes share the linked ELF. Keep build dependencies fixed during the run and include any per-function link settings in the argument list. Each comparison still checks its own symbol, address, size and bytes. Reports include `builds_started` and `builds_reused`. The two-function probe benchmark required two subprocess builds for four variant comparisons on a cold run and one build for two comparisons on a separate rebuild.

Attempt records also include `build_seconds` and, when comparison runs, `comparison_seconds`. A reused build contributes zero build seconds. The report totals both and records `verification_elapsed_seconds` for the attempt loop after input validation. In one local two-function rebuild, the shared build took about 270 ms and both comparisons together took about 0.08 ms. These timings measure standalone probe verification on this machine. They do not include authoring or review time.
