# Matching toolkit

This is the middle of the workflow that the model-only sweep was missing. The
model writes a draft; the compiler and the retail bytes decide. Near misses go
to a source-shape search (and, if that fails, a permuter), not back to the same
prompt six times.

The loop is the one used by the PS2 projects that get to high coverage:

1. **Seed** the function from Ghidra/m2c or an existing build.
2. **Give it context**: assembly, types/prototypes, globals, and the closest
   solved functions in the same unit.
3. **Try one hypothesis** and compile with the recorded compiler/contract.
4. **Diff words**, not vibes. Stop after a few forms without progress.
5. **When only registers/scheduling remain**, use `regsearch` or
   `decomp-permuter`; when the function is large or hand-written, route it to
   assembly.
6. **Prove the unit** with the full build, not just the isolated function.

## `near_queue.py` — expected-return queue

```powershell
python -B decomp/tools/near_queue.py --max-words 50 --limit 40
python -B decomp/tools/near_queue.py --action regsearch
```

It reads the verified/asm manifests, `build-coverage.json`, the per-function
trials and the retail ranges. Score is:

```
expected bytes = size x p(words)
cost           = 1 + 0.5*attempts + size/2048
score          = expected bytes / cost
```

`p` is conservative: 0.5 at 1–3 words, 0.12 at 6–10, 0.04 at 11–20, 0.008 at
21–50. It is only an ordering aid. The full JSON is
`decomp/build/near-queue.json`; rows carry the best source, attempts, action and
the `regsearch` config path when one exists.

Current top near rows:

| score | bytes | words | action | address | function |
|---:|---:|---:|---|---|---|
| 843.5 | 9,568 | 3 | permute | `0x2a13c0` | `decompress__FP6DState` |
| 78.8 | 256 | 3 | permute | `0x2aa590` | `ev_work_pull_id__10classEVENTFv` |
| 7.7 | 320 | 18 | permute | `0x3c7190` | `calc_2n__Fi` |
| 6.8 | 276 | 20 | permute | `0x3206f0` | `Set_body_oil` |

The 9.5 KB bzip2 build is the manual Codex result, not an automated match. All
21 mwccps2 releases, `-O3`/`-O4`, optimizer subsets and the tested source shapes
still leave the same 3 words. That is the boundary between a near miss and an
assembly entry (the function is also well over the 1,500-instruction threshold
where PS2 projects normally stop writing C).

## `unit_queue.py` — unit-first coverage

```powershell
python -B decomp/tools/unit_queue.py --limit 30
```

Aggregates the same evidence by translation unit and ranks by near bytes first,
then remaining bytes. Current leaders:

| score | near bytes | near funcs | remaining | unit |
|---:|---:|---:|---:|---|
| 19,614 | 9,568 | 1 | 9,568 | `decompress.cpp` |
| 6,332 | 0 | 0 | 126,644 | `c_screfc.cpp` |
| 2,731 | 0 | 0 | 54,620 | `pl_common.cpp` |
| 2,235 | 260 | 1 | 34,304 | `em22.cpp` |
| 1,865 | 324 | 1 | 24,428 | `salvo_check_opt.cpp` |

The first row is the whole bzip2 unit; the rest are unit-first byte targets
where a single coherent pass is worth more than scattered tail functions.

## `regsearch.py` — byte-neutral source-shape search

```powershell
python -B decomp/tools/regsearch.py --target decomp/config/regsearch/0x2aa590.json --auto all --rounds 3 --minutes 6 --jobs 6
python -B decomp/tools/regsearch.py --target decomp/config/regsearch/0x2a13c0.json --auto none --combine 4 --minutes 10 --jobs 6
```

The target JSON records address, symbol, size, source, include, compiler, opt,
extra flags and defsyms. The tool:

- generates manual variants from `*.variants.json` (`{"name", "edits": [[old,new]]}`);
- optionally generates declaration swaps, commutative operand swaps, scope
  blocks, adjacent statement swaps and line swaps;
- compiles every variant with `build_function.build`, links it at the retail
  address, and compares words against `SLES_529.50`;
- writes `report.json`, `best.cpp`, `best.elf` under
  `decomp/build/regsearch/<address>/`.

Starting points already configured:

- `decomp/config/regsearch/0x2aa590.json` — 256 B, 3 words. Automatic search
  bottomed out at 3; the remaining diff is one commutative `addu` plus the
  two-instruction epilogue restore order.
- `decomp/config/regsearch/0x2a13c0.json` — 9,568 B bzip2, 3 words. Single and
  combined manual forms (54 compiled) bottomed out at 3; the remaining diff is
  `addu` operand order and `at` vs `v1` for `sltiu`/`bnez`. The 256 B case also
  bottomed out at 3 after 268 forms across three beam rounds. The next tool for both is a
  permuter; if that fails, assembly is the honest entry for the 2,392-instruction
  bzip2 function.

Useful manual forms:

```json
[
  {
    "name": "table-pointer",
    "edits": [["s->tt[nblock] = (UInt32)uc;", "((UInt32 *)s->tt)[nblock] = (UInt32)uc;"]]
  }
]
```

An exact result is only a proposal until it is placed in the unit and
`register_function.py` independently re-verifies it. The search never edits a
manifest.

## `permute.py` — decomp-permuter with the retail gate

The real `decomp-permuter` is vendored at
`decomp/tools/ext/decomp-permuter`. `permute.py` prepares its work directory,
compiles a target object, patches the near-miss words with retail, runs the
permuter through Git Bash, then re-verifies every better output with
`build_function` against `SLES_529.50`.

```powershell
python -B decomp/tools/permute.py --target decomp/config/permuter/0x2aa590.json --minutes 3 --rounds 2 --jobs 8
python -B decomp/tools/permute.py --target decomp/config/permuter/0x2a13c0.json --minutes 10 --rounds 1 --jobs 8
```

Results:

- `0x2aa590`: base 3 words; permuter score 60 produced a **2-word** source,
  verified by the retail gate. Round 2 did not improve it. The remaining diff
  is only the two-instruction epilogue restore order (`lq s3` vs `li v0,1`).
- `0x2a13c0`: faithful C++ base verifies at 3 words (9,568/9,568); permuter base
  score 20, but 10 minutes of randomized search produced no zero. It remains
  open — not banked as assembly.
- `perm_strip.py` expands `PERM_IGNORE(...)` around the CodeWarrior asm hints
  for the compiler while keeping them parseable by the permuter.

## `attempts.py` — stop repeating failed ideas

```powershell
python -B decomp/tools/attempts.py log --address 0x2aa590 --tool regsearch `
  --hypothesis "swap the table-index operand order" --result CLOSER --diff 2 --of 256
python -B decomp/tools/attempts.py show --address 0x2aa590
python -B decomp/tools/attempts.py summary
```

Records live in `decomp/build/attempts.jsonl`. `log` warns when the normalized
hypothesis has already been tried on that address, which is the cheap version of
the no-progress stop used by the CodeWarrior and GT4 playbooks.

## `compiler_audit.py` — contract, not just flags

```powershell
python -B decomp/tools/compiler_audit.py --smoke --jobs 6
```

Canonical PS2 CodeWarrior list: `decomp/config/ps2-compilers.json`. It is the
21-release `decompme/compilers` mwcps2 archive; the local tree matches it and
all 21 smoke-compile successfully. (The 26 figure in decomp-kit includes PS1 and
non-CodeWarrior toolchains; the PS2 CodeWarrior archive itself is 21.)

Compiler release still matters more than a single flag: the CodeWarrior
playbook records loop/delay-slot changes between 3.0 build 38 and the 3.0.1
line. The worker’s `source_sweep.PROFILES` should be treated as a starting
matrix, not the contract; per-function searches should sweep releases when the
diff is scheduling-shaped.

## Model policy

- The model is a **draft generator**. One evidence card, one function, a small
  form budget, no six-pass retry carousel.
- `local_decomp.py` now stops a function after a duplicate draft, an unchanged
  draft or a draft that changes inline assembly; those were 1,446 + 752 of the
  last run’s attempts.
- Feed it types/prototypes, the current best diff and the nearest solved
  functions. Do not ask it to re-derive a near miss that is already at 3 words.
- Every exact result must pass the full gate before it counts.

## Large functions and assembly

PS2 projects commonly leave functions over ~1,500 instructions as assembly
because the C search cost dominates. `0x2a13c0` is 2,392 instructions and has
already consumed a manual Codex pass; if a permuter cannot close the final
three words, an assembly entry is the honest path and raises combined coverage.

## References

- `kira-502/decomp-kit` — m2c seeds, near-first picking, permuter, GPT helpers,
  full-build accept; PS2 compiler matrix.
- `gustavocanepa/gt4-decomp` → `TOOLS.md` — model draft → compile/judge → near
  fix/regsearch/permuter; expected-return queue; attempt diary.
- `LinuxJessi/decomp-compat-kit` — one-function evidence loop, compiler release
  contract, no-progress stop, anti-cheat gate; Wild Arms 4, Xenosaga.
- `encounter/objdiff` and `decomp.dev` — object/function diff and progress.
- `simonlindholm/decomp-permuter` — randomization/manual variants for the
  register-allocation endgame.
