# Handoff: how to keep moving functions to C

The project is not stuck at 10%. About 950 functions are still only in
assembly. Most of them can be written in C with the tools below.

## Workflow for one function

1. **Pick a function.** Choose an asm-only function from your group in
   `config/parallel-groups.json`, smallest first. For the rules on shared
   files, see `PARALLEL.md`.
2. **Make a typed draft:** `python decomp/tools/scaffold.py 0xADDRESS`.
   - It writes the DWARF signature, the local variables and their types, the
     calls, and the defsyms.
   - It suggests `--data` when it sees a local initializer.
3. **Write the body from `disassembly.txt`** in the draft folder.
   - Run `python <draft>/build.py` after every edit. It prints the
     differing words.
4. **Register the match** once the diff is 0:
   - copy the source to `src/_staging_<group>/`;
   - run `python decomp/tools/finalize.py --address 0x... --source ... --symbol <mangled> --flag=-Cpp_exceptions=off --flag=-sdatathreshold=0 --flag=-opt --flag=full [--defsym NAME=0xADDR] [--gp 0x4b8a70] [--data 0x...] [--rodata 0x...] --no-gate --no-docs`;
   - delete the staged file.
   - Only the lead session runs the full gate, updates the docs and
     commits.

## Patterns that unlock the "impossible" lq/sq functions

- **16-byte vector copies.** `lq rX,0(a); sq rX,0(b)` is a vector copy. Use
  `sceVu0CopyVector(dst, src)` from `src/include/vu0.h`.
  - If the address and temp registers come out swapped, use
    `Vu0CopyVector`.
  - Other helpers: `Vu0AddVector`, `Vu0SubVector`, `sceVu0CopyMatrix`.
  - New helpers may be added, each with a `VU0_PORTABLE` C fallback.
    Existing helpers must never be changed.
- **Local initializers.** `lui/addiu` of a `.data` address followed by `lq`
  is a local aggregate initializer, such as a constant vector, a matrix or a
  table of function pointers. Write the initializer in C and pass
  `--data <first address>`.
- **libvu0 calls** at 0x103000 to 0x103b98 are declared in `vu0.h`
  (ApplyMatrix, AddVector, ...). Pass `--defsym sceVu0X=0xADDR`.
- **Square root.** `extern "C" float sqrtf(float);` compiles to `sqrt.s`.
  `x*x+y*y+z*z` gives retail's `mul/adda/madd`.
- **Switch statements** emit their compares in reverse source order. Write
  the cases in ascending order to get retail's descending compares.
- **Preset functions.** `em*_emc_preset_func` uses a one-case `switch (id)`.
- **gp-relative globals.** Declare them
  `extern T name __attribute__((section(".sdata")));` and pass
  `--gp 0x4b8a70`.
- **64-bit fields.** A `ld` from an object is an `unsigned long long` field.
- **Same-file builds.** For functions that `tools/ipa_candidates.py` lists,
  put the static helper in the same source and register with
  `register_function.py --callee MANGLED=0xADDR`.

## When stuck

See `TOOLS.md` for every tool and the matching tricks by symptom. First try
`tools/siblings.py find 0xADDR` (a matched twin to clone), then
`tools/shuffle.py run <draft dir>` for register/order diffs and
`tools/asm_probe.py <draft dir>` for blocks with redundant sign-extends.

- Try 2 or 3 source shapes:
  - the order of statements;
  - an extra local variable;
  - `if` versus a ternary;
  - early return versus a single return.
- If none closes it, save the source to `build/near-miss-vu0/<addr>.cpp`
  and move on. Do not spend long on one function.
