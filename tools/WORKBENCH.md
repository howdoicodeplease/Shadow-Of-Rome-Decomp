# Recovery workbench

The six tools that wrap the repetitive parts of a match. They share
`workbench.py` for manifest lookup, DWARF signatures, class layouts, gp/absolute
data references, build/compare and instruction decoding.

None of them modify `SLES_529.50`. Only `finalize.py` writes a manifest entry,
and only after its own byte-for-byte check passes.

## Quick start

```powershell
# 1. start a function from DWARF + retail code
python decomp/tools/scaffold.py 0x381b80

# 2. when the diff is small, search source shapes in parallel
python decomp/tools/mutate.py --address 0x381b80 `
    --source decomp/build/scaffold/381b80_emf2_normal_stand_up/emf2_normal_stand_up.cpp `
    --like 0x381b80 --depth 2 --jobs 8

# 3. or clone a verified sibling and auto-substitute constants/symbols
python decomp/tools/family_clone.py --seed 0x3818f0 --target 0x3aed20

# 4. inspect any remaining words
python decomp/tools/diffclass.py --address 0x391370 `
    --candidate decomp/build/clones/391370/build/candidate.elf

# 5. close out: verify, install, register, gate, sync docs
python decomp/tools/finalize.py --address 0x381b80 `
    --source decomp/build/mutate/381b80/best.cpp `
    --symbol emf2_normal_stand_up__FP15classEMNPC_CORE `
    --defsym DAT_004b1ee8=0x4b1ee8 --gp 0x4b8a70 `
    --note "state 0 stores +8 before the call"

# 6. choose the next target
python decomp/tools/work_queue.py --bucket small --exclude-known
```

## Tools

| tool | what it does | writes |
| --- | --- | --- |
| `scaffold.py` | DWARF signature/locals, class views at the offsets the function actually touches, call prototypes + defsyms, gp/absolute globals, line/disassembly listing, build driver | `decomp/build/scaffold/<addr>_<name>/` |
| `mutate.py` | BFS over the lever catalogue (ternary polarity, `|`/`+`, signedness, section placement, case/declaration order, store-before-call, match_lab transforms), parallel builds, diff ranking, `--apply` | `decomp/build/mutate/<addr>/` |
| `family_clone.py` | aligns seed and target instructions; maps gp globals, `lui/addiu` addresses, jal targets and immediates; substitutes them into the seed source and defsyms | `decomp/build/clones/<addr>/`; `--apply` writes `decomp/src/` |
| `diffclass.py` | buckets each differing word (allocation, member offset, frame, gp, delay slot, ternary, boolean, ...) and prints the lever that usually fixes it | stdout / JSON |
| `finalize.py` | requires an exact build, installs a guarded source, registers it, runs the full gate, recomputes headline coverage in `STATUS.md`/`README.md` | `decomp/src/`, manifest, docs |
| `work_queue.py` | ranks family targets by seed similarity, unit seed count, size, tractability, assembly status and known blockers | stdout / JSON |

`work_queue.py` is not named `queue.py` because that shadows Python's standard
library `queue` module and breaks `run_matches.py`.

## Standard loop

1. `work_queue.py` picks a target.
2. `scaffold.py` emits the declarations and a compilable body with direct calls.
3. Fill in control flow from `disassembly.txt`, keeping the emitted signature,
   class offsets and defsyms.
4. Run the generated `build.py`; when the diff is small, run `mutate.py`.
5. If a verified sibling exists, `family_clone.py` may produce the target in one
   shot; otherwise `diffclass.py` names the remaining mismatch class.
6. `finalize.py` performs the close-out. Never edit the manifest by hand.

## Build configuration

`--like 0xADDR` copies the compiler, optimisation, flags, defsyms, gp, rodata and
sdata settings of a verified manifest entry. Use it for family work. Without it
the tools use the session default: CodeWarrior 3.0b38, `-O3`,
`-Cpp_exceptions=off -sdatathreshold=0 -opt full`.

Common options accepted by `mutate.py`, `family_clone.py`, `diffclass.py` and
`finalize.py`:

```text
--opt -O3            optimisation
--compiler PATH      alternate mwccps2.exe
--flag VALUE         repeatable compiler flag
--defsym NAME=0xADDR repeatable linker definition
--gp 0x4b8a70        pin _gp for .sdata accesses
--rodata 0xADDR      pin compiler jump tables
--sdata 0xADDR       pin constant pools
```

## Lever catalogue

`mutate.py` currently applies these source rewrites:

```text
ternary-swap  ternary-eq0  ternary-ne0  compare-zero
swap-add  or-to-add  add-to-or
unsigned-to-signed  signed-to-unsigned  uchar-to-int  int-to-uchar
section-sdata  section-data
array-to-pointer  pointer-to-array
cast-int  cast-uint  store-before-call
case-order-reverse  case-order-sorted
decl-order-reverse  decl-order-sorted
const-or-merge  float-literals  stack-arrays  long-to-int
```

Add a lever by writing `fn(source) -> str | list[str]` and registering it in
`LEVERS`. The search treats a returned list as alternative variants.

## Examples that validated the tools

* `mutate.py --address 0x381b80 --source ... --depth 2` found the missing
  `store-before-call` rewrite for `emf2_normal_stand_up` at diff 0 (236 B). The
  previous manual session had recorded it as a seven-word scheduling blocker.
* `family_clone.py --seed 0x3818f0 --target 0x3aed20` reproduced
  `emf6_normal_walk` exactly (364 B) by substituting only the state pointer, the
  frame table and the condition bit.
* `finalize.py` took that stand-up source through registration and the full gate:
  2,225 C functions / 226,844 bytes, combined 3,236 / 1,358,048, zero failures.

## Known limits

* The scaffold body emits direct calls in instruction order and a TODO; it is not
  a decompilation and will not be exact without control-flow work.
* `family_clone.py` substitutions are heuristic. Treat a non-zero diff as a
  starting point, not a failure.
* `finalize.py` refuses to register anything that is not byte-identical. It also
  skips registration if the address is already configured, but still gates.
* The docs sync assumes the table/paragraph shapes currently in `STATUS.md` and
  `README.md`. `--no-docs` disables it.
