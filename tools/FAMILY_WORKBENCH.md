# Family workbench

The remaining backlog is now 2,220 family targets / 1,619,848 bytes, averaging
about 730 bytes; a large fraction of the remaining bytes sits in functions
larger than 1 KiB. Nearly all of them call other functions. Matching them one at
a time is the wrong shape of work.  The newer one-command tools are documented
in `WORKBENCH.md`.

The family workbench answers three questions:

1. **Which remaining functions look like an already-verified function?**
2. **Which functions share a unit, class layout, call neighbourhood or codegen
   shape, so one discovery unlocks several?**
3. **What should be attempted next, and what is blocking it?**

It is a prioritisation and reconnaissance tool. It never edits the manifest
and never claims a match. The only acceptance test remains:

```powershell
python decomp/tools/metrics.py SLES_529.50 --verify --jobs 8 --output decomp/build/retail-metrics.json
```

## Tools

### `family_scan.py`

Builds features for every retail range, groups remaining functions by unit and
similarity, and ranks targets.

```powershell
python decomp/tools/family_scan.py scan --refresh
python decomp/tools/family_scan.py next --limit 25
python decomp/tools/family_scan.py next --unit c_emnpc_core --exclude-blocked
python decomp/tools/family_scan.py unit c_emnpc_core.cpp
```

Outputs:

| File | Contents |
|---|---|
| `decomp/build/family-cache.json` | static disassembly features + MinHash signatures |
| `decomp/build/family-report.json` | units, clusters, seeds, scores, next list |
| `decomp/build/FAMILIES.md` | human-readable report |

The cache is keyed by the retail ELF hash and the address/size/unit table. Use
`--refresh` after changing `family_lib.py` feature extraction.

### `template_scan.py`

Groups remaining functions by known source/codegen families and explains a
single function.

```powershell
python decomp/tools/template_scan.py scan
python decomp/tools/template_scan.py explain 0x291fe0 --instructions 40
```

Outputs `decomp/build/template-report.json` and
`decomp/build/TEMPLATES.md`. The registry is
`decomp/config/templates.json`; built-in fallbacks live in
`family_lib.py`.

`explain` prints:

- the unit, symbol, size and shape counts;
- detector labels and blockers;
- the nearest verified seeds with their source files;
- class offsets, gp offsets, direct calls and absolute constants;
- verified functions that share the same detector;
- the full disassembly.

### `unit_report.py`

Per-unit ladder, class-offset hints and callee readiness.

```powershell
python decomp/tools/unit_report.py --list
python decomp/tools/unit_report.py --unit c_emnpc_core.cpp --top 40
python decomp/tools/unit_report.py --unit c_motion_spline.cpp --json
```

It prints:

- verified seeds and their source files;
- offsets seen in verified functions, with access width and examples;
- a ladder ordered by score, preferring functions whose in-unit callees are
  already recovered;
- a **Start here** list when every in-unit callee is recovered;
- cluster summary;
- optional JSON.

## What is measured

For every range the cache stores:

- size, unit, symbol, instruction count;
- branch / call / load / store / FPU / COP2 / `lq` / `sq` / tail-jump counts;
- direct call targets and branch targets;
- memory offsets, separated into class, stack and gp-relative offsets;
- absolute constants reconstructed from `lui` + `addiu`/`ori` pairs;
- flags such as `has_lq_data`, `has_fpu_accum`, `has_cop2`, `has_tail`;
- a 32-hash MinHash signature over opcode/funct 3-grams.

Similarity blends:

| Component | Weight | Purpose |
|---|---:|---|
| MinHash opcode n-grams | 0.58 | same code shape |
| direct-call Jaccard | 0.16 | same helpers |
| class-offset Jaccard | 0.12 | same struct layout |
| constant Jaccard | 0.07 | same tables / field values |
| access-mix similarity | 0.07 | same control-flow/access profile |

A missing component returns its weight to the n-gram score. Size ratio below
0.5 is penalised. Tiny functions (<6 instructions) are not clustered.

## Detectors and blockers

`decomp/config/templates.json` is a list of matchers. A matcher supports:

```json
{
  "id": "example",
  "description": "...",
  "blocked": false,
  "match": {
    "unit": "c_emnpc_core.cpp",
    "size_min": 32, "size_max": 192,
    "min_branches": 2, "max_branches": 6,
    "max_calls": 0, "min_stores": 2,
    "has_lq_data": true, "has_sq_data": true,
    "has_fpu": false, "has_cop2": false, "has_tail": false,
    "offsets_any": ["0x63c", "0x740"],
    "constants_any": ["0x4bd318"],
    "mnemonics_any": ["lq", "sq"],
    "min_fpu": 4, "min_gp_refs": 1
  }
}
```

Built-in labels include:

- `emc_env_state` — Emc_env state getter/setter shape;
- `emf3_work` — EMF3 work block references;
- `copy16_lq_sq` — non-stack `lq`/`sq` 16-byte data copy;
- `fpu_accum` / `fpu_math` — FPU accumulator and math sequences;
- `gp_table_lookup` / `gp_dispatcher` — gp-relative data and dispatch;
- `tail_call`, `state_leaf`, `wide_init`, `cop2`.

Blocked labels carry lower tractability:

| Label | Weight |
|---|---:|
| `copy16_lq_sq` | 0.15 |
| `cop2` | 0.10 |
| `gp_dispatcher` | 0.20 |
| `tail_call` | 0.60 |
| `fpu_accum` | 0.45 |
| `fpu_math` | 0.65 |

A high score is not a promise. The hard blockers from the main status file
still apply: 16-byte address materialisation, COP2 packing, GP dispatchers,
and scheduler-only near misses.

## Recommended workflow

1. `family_scan.py scan` once per manifest change.
2. `unit_report.py --list` and pick a unit by **opportunity**, not raw bytes.
   Units with many verified seeds and medium functions come first.
3. `unit_report.py --unit <unit>` and read the **Start here** list.
4. `template_scan.py explain <address>` for the chosen function. Read the
   nearest seed and the verified functions sharing its family.
5. Draft with the normal pipeline (`ghidra_pipeline.py`, `call_draft.py`,
   `inspect_diff.py`, `match_lab.py`), using the seed's source as the template.
6. Register only after byte equality, then rescan. The seed count and
   opportunity ranking update automatically.

## Shape-search helpers

The last mile is usually a source-shape problem, not a logic problem. These
tools automate the recurring cases:

### `decl_scan.py`

Tries every order of the top-level local declarations in one function, and can
also hoist `for (TYPE i = ...)` variables to function scope. This is the fix for
the many "counter in `a1` vs `a2`" near misses.

```powershell
python decomp/tools/decl_scan.py --address 0x201480 `
  --source decomp/build/tco-test/decl-scan/npc-wrong.cpp `
  --symbol NPC_Gauge_on__FUc --size 88 `
  --defsym g_base=0x4ff610 --defsym g_flags=0x5039e5 --jobs 8
```

It prints `MATCH` and the winning order, or the closest diff. Add `--apply` to
write the winner back to `--source` and print the exact `register_function.py`
command. `--hoist-for` extends the search to draft sources that declare the
loop variable inside the `for` header.

Add `--try-shapes` to try every single `shape_lab` transform on the base source
before the declaration permutations, or `--shape NAME` to apply one named
transform. `--shape-depth 2` includes pairs of transforms; raise
`--max-variants` accordingly. The combined search found a `pad-arms` variant of
`bgm_play_end` (0x2f78b0) that reduced its diff from six words to five, and it
finds the counter-first `NPC_Gauge_on` order automatically. `--max-variants`
caps the combined search; raise it when the draft has four or fewer
declarations.

`--symbolize` rewrites `(TYPE *)0xADDR` literals into generated extern symbols
and supplies their addresses as defsyms. This is the automatic cure for the
`lui 0x4f; ori 0xf610` vs `lui 0x50; addiu -0x9f0` materialisation difference.
A literal-address `NPC_Gauge_on` draft with the pointer declared first is
recovered exactly with:

```powershell
python decomp/tools/decl_scan.py --address 0x201480 `
  --source decomp/build/tco-test/decl-scan/npc-literal.cpp `
  --symbol NPC_Gauge_on__FUc --size 88 --symbolize --jobs 4
```

The scanner is deliberately limited to declarations at the function-body top
level. Declarations inside loops or branches are left alone, because moving them
changes lifetimes; use `shape_lab.py` for control-flow shapes.

### `shape_lab.py`

Broader control-flow/spelling search: early return vs local result, swapped
arms, signed/unsigned casts, add order, alignment pads, and condition spellings.
It works on manifest entries and composes single transforms and pairs.

```powershell
python decomp/tools/shape_lab.py decomp/config/retail-functions.json `
  --address 0x2f78b0 --depth 2 --jobs 8
```

### Symbol gate

`register_function.py` now refuses to register when the compiled ELF does not
define the exact recorded symbol. This catches signatures that look byte-exact
but mangle differently, e.g. an omitted unused `unsigned char` parameter
(`Ff` vs `FUcf`). The failure prints the expected and actual symbols and points
at the mangled parameter list. `run_matches` performs the same check at the full
gate, but catching it at registration avoids a long round trip.

## Current example (first run)

The first scan of 4,274 remaining functions produced:

- top opportunity units: `emc_env_func.cpp`, `c_emnpc_core.cpp`,
  `c_motion_spline.cpp`, `pl_common.cpp`, `salvo_check_opt.cpp`;
- top next targets: `0x247210` (`om_search_opt02`, sim 0.78 to
  `om_search_opt01`), `0x3af620`, `0x23e400`, `0x23e590`, `0x3af6a0`, and
  three 80-byte `pl_common` neighbours of `Pl_check_damage_hide`;
- strong existing families: 58 `emc_env_state`, 58 `emf3_work`, 47
  `wide_init`, 39 `state_leaf`, 185 `fpu_accum`, 129 `cop2`, and 25
  `gp_dispatcher` functions.

Those are hints for the next attempt. The manifest remains the source of truth.

## Worked example: the `c_mdr_man.cpp` family

The nine functions in `c_mdr_man.cpp` were finished as one unit. The verified
`search` seed supplied the struct (`MDR_MAN_INFO`: `mNext` 0, `m4` 4,
`m8`/`m9`/`m10` 8/9/10) and the loop shape. The four accessors are not separate
search implementations: each contains an inlined copy of `search`, so the
source must declare the member `inline` (or the TU must be built with
`-inline all`). Without that, MWCC emits a call and every accessor collapses to
a 56-byte wrapper.

Two source-shape rules came out of the family and are worth trying on other
inlined-getter clusters:

- **Statement-form null return.** `if (pInfo == 0) return 0; return pInfo->m4;`
  keeps retail's explicit `move <ptr>,zero` join and the extra `nop` before
  `jr ra`. The equivalent ternary merges the null branch into the epilogue and
  loses four words.
- **`switch` for two-format stores.** In `entry`, `switch (group) { case 0xc0:
  ... default: ... }` produces retail's branch-to-case / jump-to-default
  triangle. Writing it as `if (group == 0xc0) ... else ...` lays the arms out
  the other way round and loses sixteen bytes.

Declaration order inside a function can also be a byte-level lever:
`info_delete` needs `pInfo` declared before `prev`, otherwise `prev` moves into
the `beqz` delay slot and sixteen words change. Test the order before reaching
for `decl_scan.py` on a small family.

A second worked cluster is `emf0.cpp`. Six `Em0N_chopXY_init` functions came
from one parameterised template (rotate, RNG jitter, `Dir_base_get`,
`com_damage_init`, blood-neck seeding), with two real source differences: Em00
omits the `m11 == 0` guard, and the `chop00` four call `Dir_get` first and use a
`<<5` jitter. The four `Em0N_chop03_move` state machines must be written as
`switch (state) { case 0: ... case 1: ... }`; an early-return if/else lays the
state-1 arm first and is sixteen bytes short. The `chop00` four are parked in
the status blocker table: retail keeps `p` in `s2` and `dir` in `s1`, while
3.0b38 swaps them for every local spelling tried. Stop at a stable register
tie and move to another cluster rather than permuting source indefinitely.

## Limits

- Similarity is instruction/feature based, not semantic. A low score does not
  mean a function is hard, and a high score does not mean it is correct.
- The cache stores only static features; it does not read source text. The
  nearest seed's source path is the starting point for a human draft.
- The tool does not infer class definitions automatically. `unit_report.py`
  only reports offsets seen in verified functions.
- Blockers are heuristics. `copy16_lq_sq` in particular marks the whole
  non-stack `lq`/`sq` family, although only a subset needs the `addiu`
  materialisation workaround.
