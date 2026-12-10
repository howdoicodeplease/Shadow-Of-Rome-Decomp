# Local decompilation worker, glass console and legacy dashboard

`local_decomp.py` asks a local Ollama model for a complete C++ file, compiles the target
function with the pinned CodeWarrior toolchain, and scores it against the retail bytes.
`decomp/glass` is the primary Rust + Tauri glass console. The Tkinter
`local_decomp_dashboard.py` remains as a legacy progress view; both front ends use
`decomp/tools/worker_control.py` to start and stop the worker.

The model is a draft generator, not the matcher. Near misses go through
`decomp/tools/MATCHING_TOOLKIT.md`: `near_queue.py` ranks expected return,
`regsearch.py`/a permuter searches byte-neutral source shapes, `attempts.py`
records hypotheses, and `compiler_audit.py` checks the CodeWarrior matrix. The
worker now stops a function after a duplicate, unchanged, or inline-asm-changing
draft instead of burning the remaining attempts.

## Open

Glass console:

```powershell
decomp\glass\src-tauri\target\release\sor-decomp-glass.exe
```

or double-click `decomp/Open Decomp Dashboard.cmd`. Build and preview notes are in
`decomp/glass/README.md`.

Legacy Tkinter dashboard, double-click `decomp/Open Tkinter Dashboard.cmd`, or run:

```powershell
pythonw -B decomp/tools/local_decomp_dashboard.py
```

Set `LOCAL_DECOMP_RUN` to point the dashboard at a different run directory. The default is
`build/local-decomp-sweep`; `build/local-decomp-14b` keeps the 14B run's history.

The worker defaults to `qwen3-coder:30b` (18.6GB, ~88 tok/s with the ~2.5GB CPU
split on a 16GB card) and uses 10,240 context tokens.

## How a sweep works

1. **Pass 1** visits every eligible function, cheapest first (fewest words off), one model
   call per attempt. Even attempts use temperature 0.3, odd attempts 0.7, so each function
   gets one conservative and one exploratory rewrite. Functions already in `retail-functions.json` or `asm-functions.json`
   are dropped from the queue.
2. **Pass 2+** by default only revisits functions that produced a compiling build
   (`--retry-scope built`). Use `near` to revisit only builds within 50 words, or `all` to
   repeat the full queue.
3. The prompt states the exact retail byte size; builds that change the function length are
   ranked below exact-size ones and marked `model*` in the dashboard.
4. The model returns the whole file. The worker splices only the target function back into
   the pristine seed file, so preprocessor directives, externs and class layouts cannot
   drift. A function-only reply is accepted too.
5. Each attempt is compiled and scored; `review.json` keeps the best build per function and
   `handoff.json` / `handoff.md` list the closest builds with their source paths.

`--seed-from DIR` starts each function from the best compiling build in an earlier run
(the dashboard passes `local-decomp-14b` automatically), so a second sweep refines old
near-misses instead of starting from the raw decompiler seed.

Useful options:

```powershell
python -B decomp/tools/local_decomp.py --output build/local-decomp-sweep \
  --model qwen3-coder:30b --passes 2 --attempts 2 --retry-scope built
```

## Legacy Tkinter views

- **Progress bars** — C-only functions, C-only bytes, C + assembly (deduplicated), and how
  much of the worker queue has been swept.
- **Donut** — mutually exclusive states across all 5,456 functions: verified C, assembly,
  ready for review, tried, and remaining.
- **Unit bars** - the ten translation units with the most remaining work.
- **Map tab** - a treemap of every translation unit, weighted by bytes and coloured by exact
  ratio. Click a tile to open that file's function treemap: one cell per function, sized by
  bytes, green exact, blue building, grey assembly, red no-source. Cells fade in on entry,
  the worker's current function gets a pulsing outline, hover shows size/status, and
  double-click opens the recovered source.
- **Files tab** - every translation unit with totals for C-exact, compiling builds,
  builds within 20 words (`Near`), assembly, no-source functions, exact percentage and
  uncovered bytes. Units sort by any
  column; the default is fewest uncovered functions first, so the units closest to done
  surface at the top. Selecting a unit lists all its functions with status and words-off;
  double-click opens the recovered source. `Show completed units` includes the fully
  covered ones. Data comes from `build/build-coverage.json`, refreshed when it changes.
- **Function map** — one square per function in address order. Hover shows the symbol, unit,
  size and status; click a verified function to open its recovered source. The function the
  worker is currently on has a red outline.
- **Working on** — live symbol, address, unit, phase, attempt, queue position, pass and the
  best word count so far.
- **Sweep tab** — compiling-build funnel, a histogram of words-from-exact, and the 80 closest
  builds. Double-click a row to open the C++ that produced it. Buttons open `handoff.md` and
  `review.json`.
- **Worker tab** — highest byte matches and the activity log.

## Live worker state

`local_decomp.py` writes `current.json` in the run directory when it starts proposing,
starts compiling, finishes scoring, and when a function is done, including `queue` position.
The dashboard falls back to the newest `draft-*.cpp`, `proposal-*.json` or `trial-*.json`
file if the state is stale.

Create `STOP` in the run directory to pause after the current attempt. `worker.pid`,
`worker.out.log` and `worker.err.log` live beside it.


## Worker prompt

`local_decomp.py` builds the prompt from the current build, the retail disassembly, the
DWARF parameters/locals, and the exact mismatching addresses. It also carries:

- the MWCC R5900 playbook (addiu vs li, delay-slot stores, fixed-register lq/sq copies,
  saved-register pinning, int locals for byte constants, negated float compares, data-address
  rules);
- one verified source from the same translation unit, chosen by closest size, as a layout
  reference (truncated to keep the context bounded);
- an explicit allowance for a small fixed-register inline-asm block, but not a whole-function
  assembly rewrite.

## Frontier drafts

For unregistered functions that have no decompiler draft, generate one with the local
Ghidra project and feed it to the worker:

1. Start from `source_sweep.inventory(retail, [])` and drop every address present in
   `config/retail-functions.json` or `config/asm-functions.json`.
2. Call `source_sweep.generate_drafts(backlog, output, count, min_size, max_size)` with an
   **absolute** `output` path (Ghidra rejects a relative `XDG_CACHE_HOME`).
3. Build a queue row per generated `.cpp`: `words=999`, `elf=""`, `retail_size=size`,
   `defsyms` from the sidecar, and empty `parameters`/`locals` so the worker skips debug
   enrichment.
4. Run `local_decomp.py --queue <frontier.json> --output <new run>`.

The first builds are typically 80-120 words off; they are compilable starting points for a
later pass, not near-matches.

## Grunt work: a compiling build for every function

The exact-match worker is not the only use for the model. `build_all.py` and
`draft_all.py` turn the model into a coverage engine: the goal is a *compiling*
translation unit for every unverified function, not a byte match.

```text
python -B decomp/tools/build_all.py coverage
python -B decomp/tools/draft_all.py --chunk 60 --min-size 40 --max-size 300
python -B decomp/tools/draft_all.py --diagnose --jobs 12
python -B decomp/tools/build_all.py run --hours 6 --batch 6
```

`draft_all.py` batches addresses through the local Ghidra project
(`BatchDecompile.java`), translates each body with `call_draft.py`, compiles it
across the toolchain matrix, and records `compiles / words / error_detail` in
`build/draft-coverage.json`. Bands get their own `band-<min>-<max>` folder so
retries cannot collide. `--reuse` recompiles an existing dump without Ghidra;
`--diagnose` regroups the remaining compiler errors.

`build_all.py coverage` merges those results with the triage drafts and the
model builds into `build/build-coverage.json` with kinds `triage`, `model`,
`draft`, `missing`. That file is the backlog for `build_all.py run`, which
feeds only missing functions to the worker and asks it to make the seed compile.

### Translator fixes that produce most builds

These are the differences between a 24% and a 75% compile rate on drafted
functions; they are implemented in `call_draft.py` / `ghidra_pipeline.py`:

- `SQRT(x)` becomes `__sqrt((float)(x), 0.0f)`; the two-argument form is
  MWCC's `sqrt.s` intrinsic.
- `void *` returned from a `T *` function is cast to `T *`; return types are
  not part of the Itanium mangling, so the linkage name still matches.
- Pointer/integer mismatches are cast using the local declaration types.
- C fallback (`-lang c`) compiles free functions that C++ rejects; a method is
  converted to a free function with an explicit `this` parameter.
- `pvRam`/`psGp`/`_DAT_`/`LAB_` symbolic operands are rewritten to absolute
  loads or addresses, and CodeWarrior runtime helpers (`dpdiv`, `fptodp`, ...)
  are defined with `--defsym` so soft-float calls link.
- Register/vector artifacts (`_lqc2`, `register0x...`) are not translated yet;
  those functions stay in the missing set.

## Near-miss finisher

`near_finisher.py` attacks the large middle of the build pool: functions whose
best build is already close, but not exact. It applies the source-transform
library in `match_lab.py` (address symbols, add/or swap, narrow-type changes,
float literals, struct members, ...) plus the asm fixes (`li` to `addiu`,
dropping an explicit `jr`), then recompiles across the compiler/opt/flag/gp
matrix and verifies.

```text
python -B decomp/tools/near_finisher.py --max-words 60 --kind draft --jobs 6
python -B decomp/tools/near_finisher.py --max-words 200 --kind draft --jobs 8 --apply
python -B decomp/tools/near_finisher.py --max-words 25 --jobs 6
python -B decomp/tools/near_finisher.py --max-words 100 --pairs --jobs 6
```

`--pairs` also tries `addr-symbols` combined with every other transform; address
form plus a type change is what closes several of the larger near misses.

The search is coarse-to-fine: every changed source gets one fast build
(`3.0b38 -O3`, sweep flag order); the three closest are then retried across
all compilers and flag combinations.  The matrix currently includes
`mwcps2-3.0.3-020716`: most of the other toolchain folders are license-dead,
but 3.0.3 works and schedules differently from 3.0b38 (for example
`vsync_callback` drops from 20 words to 2). A result counts only when the ELF symbol
length equals the retail size and every byte matches, because the gate compares
the whole symbol and a trailing epilogue would fail as partial.

`--apply` registers winners through `register_function.py`, which re-verifies
independently. The transformed source is kept next to the original as
`<stem>.nearfin-<transform>.cpp`, so the manifest records exactly what was
built. Results are written to `build/near-finisher.json`.

First run on the 62 drafts within 60 words produced three exacts, all via
`addr-symbols`: `Virtual_wall_set` (0x2ef830), `Virtual_wall_set_ex`
(0x2ef740) and `ctrl26_init` (0x3aba10) — 684 bytes. Triage sources have
already been through the same transforms in `source_sweep`, so the draft and
model pools are the useful targets.

The report also lists **near** results (≤3 differing words) with the transform
that produced them. Those are the best manual finishing targets: the
`ctrl1b_move_init` near (3 words, 652 bytes) was closed by turning its numeric
dispatch table into an indexed array symbol.
