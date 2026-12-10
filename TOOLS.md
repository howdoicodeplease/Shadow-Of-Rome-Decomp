# Tools and matching tricks

Everything an agent needs to match Shadow of Rome functions byte for byte:
the workflow, every tool in `tools/`, the group helper scripts, and the
codegen tricks the groups found (symptom first, then the fix). Read this
before starting a function. `HANDOFF.md` has the short version of the
workflow and `PARALLEL.md` the rules for working beside other sessions.

All commands run from `decomp/` (the git root). Python is run with `-B`.

Contents

1. [The loop for one function](#1-the-loop-for-one-function)
2. [New power tools](#2-new-power-tools): flywheel, unregistered, helper_scan, regalloc, flag_sweep, shuffle, siblings, blame, asm_probe, types_harvest
3. [Core workflow tools](#3-core-workflow-tools): scaffold, build.py, finalize, register, same-file builds, the gate
4. [Group helper scripts](#4-group-helper-scripts)
5. [Every tool in tools/](#5-every-tool-in-tools)
6. [Matching tricks by symptom](#6-matching-tricks-by-symptom)
7. [Rules that keep the corpus safe](#7-rules-that-keep-the-corpus-safe)

---

## 1. The loop for one function

```powershell
# 0. is there a matched twin?  (a clone is often exact or close)
python -B tools/families.py show 0xADDR          # structural template (same source shape)
python -B tools/siblings.py find 0xADDR
python -B tools/siblings.py emit 0xADDR            # -> build/siblings/<addr>/

# 0a. C lines that produced the same code elsewhere, and donor clones
python -B tools/inline_miner.py show 0xADDR

# 0b. a compiling Ghidra draft may already exist (every unmatched function)
#    build/autodraft/<addr>/  (see autodraft below; start from it or the scaffold)

# 1. otherwise a typed scaffold from DWARF + retail code
python -B tools/scaffold.py 0xADDR                  # -> build/scaffold/<addr>_<name>/
#    (groups copy it to build/<group>/<addr>/)

# 2. write the body from disassembly.txt, rebuild after every edit
python build/<group>/<addr>/build.py                # prints "diff N words" + the differing words

# 2a. what to work on: build/rank/RANK.md (python -B tools/rank.py report)
#     a few words off?  try pass pragmas and declaration order first (cheap)
python -B tools/pragma_sweep.py run build/<group>/<addr>
python -B tools/declorder.py run build/<group>/<addr>

# 3. a few words left (registers, order)?  let the shuffler search
python -B tools/shuffle.py run build/<group>/<addr> --minutes 10

# 3a'. big function: compare with the original line layout
python -B tools/skeleton.py check build/<group>/<addr>

# 3a. big function, code right but out of order?  exhaustive line moves
python -B tools/climb.py build/<group>/<addr> --minutes 30

# 3b. big function or many words off?  find the lines that are wrong
python -B tools/blame.py build/<group>/<addr>           # -> build/blame/<addr>/report.md

# 4. a block with redundant sign-extends / repeated loads?  probe for asm poisoning
python -B tools/asm_probe.py build/<group>/<addr>

# 5. register (never by hand): stage + finalize, or the group wrapper
python -B build/group2/fin2.py 0xADDR "note"        # or build/group3/reg.py ADDR
```

Stop after a handful of source shapes without progress, write the function
into your group's near-miss ledger (`build/<group>/near*miss*.txt`, one line:
`0xADDR name N words: what is left. Source build/...`), and move on. The
shuffler batch picks those lines up.

The compiler is pinned: CodeWarrior `build/toolchains/mwcps2-3.0b50-030527/mwccps2.exe`
with `-O3 -Cpp_exceptions=off -sdatathreshold=0 -opt full`, linked with GNU ld
at the retail address. Retail was built with 3.0b50 (switched 2026-12-06 with
saeid's approval): all 3,591 registry functions built with 3.0b38 rebuild
byte-identically with 3.0b50, and 3.0b50 also matches functions 3.0b38 folds
away (make_parts_tag, shadowmap_init). Older registry commands still name
3.0b38; that is fine. Build new drafts with 3.0b50 (finalize's default). DWARF gives every function's boundary, signature and
locals.

---

## 2. New power tools

### `tools/autodraft.py` - a compiling Ghidra draft for every unmatched function

Decompiles every unmatched function with Ghidra headless, translates the dump
into a CodeWarrior-compilable draft (calls become `extern "C"` declarations at
the retail address, Ghidra types and macros such as `CONCAT44`/`SUB84`/`SEXT48`
get typedefs and inline definitions, runtime helpers get defsyms), then
repairs the compile errors automatically (undefined globals -> `extern int` +
defsym, illegal implicit conversions -> casts, calls through `void *` ->
function-pointer casts, C fallback with `-lang c`). Each draft gets a
`build.py` like a scaffold, so blame/shuffle/helper_scan/flywheel all accept it.

```powershell
python -B tools/autodraft.py status                  # counts by state
python -B tools/autodraft.py decompile               # Ghidra dumps for functions with none -> build/autodraft/ghidra/
python -B tools/autodraft.py draft --jobs 8          # translate + build + repair -> build/autodraft/<addr>/
python -B tools/autodraft.py draft --retry-failed    # retry refused / failing drafts after a rule change
python -B tools/autodraft.py report                  # ranked list -> build/autodraft/REPORT.md
python -B tools/autodraft.py polish --max-aligned 20 # shuffle the closest drafts (all rewrites + helper + copy swaps)
```

State is in `build/autodraft/state.json`; each draft's README says the last
error or the next commands. Drafts that already have a group or sibling draft
are skipped unless `--all` is given.

First run (2026-12-05): Ghidra dumps for 1,907 of 1,908 unmatched functions;
1,668 drafted, 1,268 build (861 KB, about half the unmatched bytes), 194 still
fail to compile, 206 refused (Ghidra `__int128`, unmapped parameters, calls it
could not rewrite). None was exact out of the box: 33 are within 20 aligned
words and 81 are already the right size (closest: 0x16fc40 enable_check 6,
0x2ad140 Pl03_attack_ck 10, 0x212490 obstruct_check_sub 14). Use them as a
starting point instead of writing a body from the disassembly: run
`blame.py` on the draft to see which lines are wrong.

### `tools/semdiff.py` - what a draft does differently, in source terms (start every near miss here)

The word diff says where bytes differ; semdiff says what to change. It builds
the draft once, turns retail and the build into facts and compares them:

- **calls** in order, with arguments read back from the argument registers
  (constants, globals by name, `a0+0x90`, `[s1+0x21c]` loads, float args),
  virtual calls as `vcall+0x10` (slot n is +8+4n). It lists missing and extra
  calls with the call they follow, and per-argument differences;
- **cases / compares** (switch case values, slti limits), **globals**
  (absolute and gp-relative, by name), **fields** (load/store offsets per
  width, plus "several fields off by +4: a pad or base offset is wrong"),
  **floats** (mtc1 constants), **consts**, and the **frame** (stack size,
  saved registers);
- **hints**: TOOLS.md section-6 symptoms recognised in the facts, such as a
  short sign-extension, the `& A | B` precedence slip, andi 0xff char/int,
  an extra or missing saved register, permuted s-registers (declaration order,
  fable PATTERNS part 3), register-only diffs (shuffle/regalloc), and a few
  bytes of size from return placement.

```powershell
python -B tools/semdiff.py build/families/port/34da40/build.py
python -B tools/semdiff.py 0x34da40                 # finds build/*/<addr>/build.py
python -B tools/semdiff.py 0x34da40 --retail        # retail calls/cases/fields only, no draft needed
python -B tools/semdiff.py --batch build/group2/near-misses.txt   # one summary line per ledger entry
```

On the pre-fix em03_atck_breakdance draft it prints `com_wep_ex_motion_set:
arg1 retail 4, draft -1`, `missing se_call(0x903090c, a0, a0+0x90, 0, 0, 0)`,
`retail lbu/sb +0x71d`, which is the whole fix. Register tracking is simple
(caller-saved registers are dropped at each call), so `?` means "not a
constant". The tool only reads; it never edits the draft.

### `tools/rank.py` - what to work on next (every draft of every unmatched function)

Drafts live all over `build/` (group dirs, families ports, autodraft,
siblings, scaffold, big10, fable...). rank.py indexes every draft `build.py`
(about 5,300), takes the best known diff per unmatched function, drops the
registered and READY-queued ones, marks `build/families/claimed.txt`, and
ranks fewest words first (bigger function first on ties).

```powershell
python -B tools/rank.py scan --refresh          # index drafts (90 s on this disk)
python -B tools/rank.py measure --unknown       # build every draft nobody scored (one at a time)
python -B tools/rank.py hints --top 60          # semdiff the top 60 -> labels
python -B tools/rank.py report --top 300        # build/rank/RANK.md (+ rank.json)
```

Labels: `regs` (same calls, fields, compares and frame: declorder.py,
shuffle --preset regalloc), `frame`, `calls`, `cases`, `fields` (layout),
`data` (globals, floats, immediates). Scores are cached per draft path and
mtime in `build/rank/scores.json` / `hints.json`. First run: 900 functions,
the unscored drafts held 2 words or less for move00_normal_gauge 0x211b60,
Audience000 0x1fad50, weapon_blow_auto_set 0x1b7ba0 (group drafts not in any
ledger).

### `tools/pragma_sweep.py` - per-function `#pragma <pass> off` in the source

flag_sweep switches a pass off for the whole file; registered sources use
per-function pragmas instead. pragma_sweep wraps only the target function
in `#pragma X off` / `#pragma X reset` (12 passes incl.
opt_rebuildlogicals/opt_rebuildconditionals, inline_depth(0..4), always_inline
on; `--pairs` for every pair) with the draft's own config.

```powershell
python -B tools/pragma_sweep.py run build/group2/38ed60 [--pairs]
python -B tools/pragma_sweep.py batch --top 40          # rows of build/rank/rank.json
```

First batch: em42_turn_check 0x38ed60 6 -> 0 with `#pragma opt_dead_assignments
off` (group2 had left it at 6 words). `scheduling off` changed nothing on the
drafts tried. Output build/pragma_sweep/<addr>/ (report.md, best source, build.py).

**Hidden pragmas (`--hidden`).** The 3.0b50 binary's pragma table holds about
60 undocumented `opt_*` and back-end switches. A probe over 15 near drafts
found 15 that change code (list `HIDDEN` in the tool): `opt_unpromotetypes on`,
`opt_serializeassignments on`, `opt_returnloopdepthinstatementvalue on`,
`opt_generateconditionalassignments on`, `opt_pointer_analysis on`, and off for
`conditional_move`, `global_optimizer`, `opt_arithtransformation`,
`opt_addtogetherconstantpartsoftreeexpressions`, `opt_foldconstants`,
`opt_prelinearize`, `opt_rotateloops`, `opt_treetransformation`, `usefloatacc`,
`padloop`. The rest (opt_defineargorder, opt_pulloutconstants, opt_movepostops,
opt_marknonregtemps, ...) are accepted and do nothing here. The compiler's own
dump pragmas (`dumpir`, `debug_listing`, `opt_alwaysdumpopts`) write nothing:
the dumps are compiled out of this build.

```powershell
python -B tools/pragma_sweep.py batch --top 120 --max-words 40 --hidden [--labels regs]
```

First hidden batch (29 drafts): replace_malloc 0x3b9ee0 10 -> 0 with
`#pragma opt_unpromotetypes on` (short/char arithmetic kept narrow).

### `tools/declorder.py` - declaration order and "local at first use" (register numbering)

Fable measured MWCC's colouring order (build/fable/PATTERNS.md, "Shared values
get registers shifted by one"): CSE temps first (latest first use gets the
lowest register), then user locals in reverse declaration order, a 64-bit OR
result last. declorder tries, greedily and deterministically: every
function-scope declaration order (first use, reverse first use, last use,
rotations, adjacent swaps, all permutations up to 5), and for each literal or
member read used twice or more, a new local declared last and assigned inside
the expression at its first use (`p->a = (_u1 = 0x4c); ... p->b = _u1;`;
literal types int / unsigned int / unsigned long).

```powershell
python -B tools/declorder.py run build/group3/289a50 [--rounds 4] [--no-use-local]
python -B tools/declorder.py batch --top 40     # `regs` rows of build/rank/hints.json
```

First batch over 20 register-only group drafts: world_route_area_get 60 -> 58,
nothing else (those drafts were already permuted by hand). Output
build/declorder/<addr>/.

**Dead initialisers** (Fable's first-appearance rule, build/fable/PATTERNS.md,
level_disp_trans): the allocator colours locals in the order they first
APPEAR, so a dead `= 0` at the declaration of the right locals rotates the
saved registers without generating code. declorder now also tries `= 0` on
each scalar local alone and on two DWARF-guided subsets (locals whose retail
s-register rank is earlier, or later, than their draft first-use rank); the
greedy rounds combine them. Initialising every local is usually worse.
Check: big10's level_disp_trans draft goes 33 -> 0 by itself in 75 builds
(str_pos_x, total_size, number, i). First batch (34 register-only rank drafts and 30 ledger near misses): no other draft moved; most declare few plain scalar locals at function scope, or already initialise them. `--dead-init-only` skips the order and
use_local candidates and writes build/deadinit/<addr>/:

```powershell
python -B tools/declorder.py run build/big10/207490 --dead-init-only
python -B tools/declorder.py batch --top 80 --dead-init-only
```

### `tools/propagate.py` - replay a family fix on the other ports of the same seed

When a families port is hand-fixed, `<name>.cpp.bak` keeps the template
clone. `run` maps identifiers between donor .bak and the recipient (token
alignment), replays each edit hunk that anchors uniquely, and keeps all hunks
or the greedy subset that lowers the diff. `reseed` re-ports the recipient from
the fixed donor itself through siblings.clone_one (calls, globals, immediates
re-mapped from aligned retail; clone_one now takes an unregistered exact
draft as seed via `source_path` + `config`).

```powershell
python -B tools/propagate.py list
python -B tools/propagate.py run | reseed [--donor 0xA] [--target 0xB]
python -B tools/propagate.py pair DONOR_DIR RECIPIENT_DIR
```

First run (11 pairs): hunks gave om18_box_explode 165 -> 163; reseed gave
om18_box_explode 165 -> 109 and omc3_explode 166 -> 148. Family fixes here
are mostly target-specific (case values, call lists), so expect closer
starting points, not matches. Output build/propagate/<addr>/.

Big functions region by region: `climb.py DIR --regions N` already splits a
draft by the retail line table (skeleton.py) and climbs the worst region
first; blame.py says which lines are wrong. No separate splitter was added.

### `tools/dwarfregs.py` - the draft's variables and registers against the retail DWARF

Retail DWARF lists each function's parameters and locals with a register
(first use) or a stack slot. dwarfregs compiles the draft with `-g`, reads
the draft's own records and compares them by name: `missing` (retail local
not declared), `extra` (draft local not in the retail list), `moved`,
`swapped` (two variables in each other's registers) and `role` (an extra
draft local sits where a missing retail one lives: same variable, other name).

```powershell
python -B tools/dwarfregs.py build/group2/2b2100        # one draft
python -B tools/dwarfregs.py 0x20eed0                   # retail list only
python -B tools/dwarfregs.py batch --max-words 60 [--labels regs]   # -> build/dwarfregs/REPORT.md
python -B tools/dwarfregs.py parks [--all-shapes] [--rebuild]  # -> build/dwarfregs/PARKS.md
```

`parks` builds every near-miss ledger draft (shapes cached in
`build/ipa_parks/shapes.json`), keeps the register-only diffs (`--all-shapes`
adds register+slots) and flags drafts that declare more locals than DWARF
lists. Fable's rule from classCONFIG::main: the extra locals lived in an
inlined function, whose locals are not in the caller's DWARF record; moving
that block into an inline fixed the saved-register swaps.

Read it as evidence, not as a rule. The retail list is not always complete:
the matched entry01_boss_life_gauge declares len/disp/org, which its DWARF
does not list. `swapped` is the same thing as a register swap; renaming does
not change code, the fix is still which value each variable carries. The
useful signals are a `missing` retail local (a counter or pointer the original
kept as a variable, Fable's trans 0x3ec7a0 case) and a `role` pairing.
First batch: 75 ranked drafts up to 60 words, 13 agree with DWARF.

### `tools/twopass.py` - how many long-lived int values is a draft missing (saved-register order)

Fable's two-pass rule (build/fable/PATTERNS.md): when parameters and a
long-lived local sit in rotated s-registers and declaration order does not
help, retail has N more long-lived integer values than the draft. twopass adds
N = 0..6 dummy locals (`_zK = (int)<first param> + K;` at the first statement,
`if (_zK == ...) DUMMY_SINK = _zK;` at the last), compiles each with -g and
scores the ORDER of the retail s-register variables (DWARF, tools/dwarfregs.py)
in the draft. The N with full agreement is the number of values to supply
(Fable: an inline whose int argument is passed by value and modified).

```powershell
python -B tools/twopass.py run build/<group>/<addr> [--max 6] [--mode top|stretch]
python -B tools/twopass.py batch --max-words 80      # `regs` rows of build/rank -> build/twopass/REPORT.md
```

Check: Fable's move_type1f base draft gives agreement 1/3 for N=0,1,2,4,5 and
3/3 for exactly N=3, as found by hand. First batch (40 register-only drafts):
no other draft flips to full agreement for any N; most already agree on the
order or keep no variable in s-registers, so their words come from elsewhere.

### `tools/kit.py` - rewrite starter kit (write the function clean from retail)

Rewriting small functions from retail, their DWARF variables and the types of
matched code matched 7 functions in an hour, faster than permuting Ghidra
drafts (group3: RANK rows 50+ have poor sibling drafts). kit.py gathers the
context into `build/kit/<addr>_<name>/KIT.md` next to a scaffold
(`<name>.cpp`, b50 `build.py`, from scaffold.py):

1. signature; DWARF parameters (with their EABI entry register) and locals
   with their retail first-use register
2. the setting of the registered functions of the same source file (unitflags)
3. annotated disassembly: branch labels, callee names, gp and %hi/%lo globals,
   `this->member?` on loads/stores through a typed parameter or local
4. matched code to copy from: for each callee and global, registered lines
   that use it (same source file first: shows `pEm->damage_quit(1)` method
   spelling, argument types, how a global is declared), and the registered
   files of each class in the signature
5. existing drafts with their scores

```powershell
python -B tools/kit.py 0xADDR [--no-scaffold]
python -B tools/kit.py top --from 50 --count 20      # kits for rank rows 50+
```

### `tools/unitflags.py` - compiler setting per original source file

Registered functions of one DWARF compilation unit should share a command
line, so unitflags reports each unit's settings (`summary`), the prediction
for one function (`show 0xADDR`), and drafts whose `-opt full` / plain -O3
disagrees with their file (`drafts`). Finding: 3,990 registered functions use
`-O3 -opt full`, 840 plain -O3, and 242 of 499 units mix the two; `verify`
rebuilt 30 minority functions with their unit's majority setting and 27 still
matched, so for most functions the setting does not matter and the file is only
a hint. `drafts --fix` therefore tries the other setting on every near draft
(one build each) and keeps `build_unitflags.py` next to a draft only when it is closer. First run (33 drafts at 40 words or less): none closer; the setting is not what holds these drafts.

```powershell
python -B tools/unitflags.py summary | show 0xADDR | verify --sample 30
python -B tools/unitflags.py drafts --max-words 40 --fix  # -> build/unitflags/REPORT.md
```

### `tools/families.py` - structural family finder (template per unmatched function)

siblings.py pairs functions whose opcodes are close; families such as the
enemy damage_set / mot_set / fall functions drift further at byte level but
keep the same source shape. families.py compares that shape from retail
alone (no compiling, about 12 s for everything): instructions per original
line from the retail line table (skeleton.py), the callee sequence with
digits masked (em02_x = em31_x), jump-table case counts, and opcode n-grams.

```powershell
python -B tools/families.py scan              # -> build/families/families.md / .json
python -B tools/families.py show 0x3e83e0     # candidates for one function
python -B tools/families.py port --limit 40   # clone the best template (siblings.py), one build at a time
```

Score = 0.35 lines + 0.35 calls + 0.15 switch + 0.15 opcodes. Ported
drafts land in `build/families/port/<addr>/` with a build.py; `port.json`
lists positional and aligned words. First scan (2026-12-06): 564 unmatched
functions (316 KB) have a template scoring >= 0.55.

### `tools/skeleton.py` - the original source's line layout, from retail (big functions)

The retail ELF still has its DWARF 1 `.line` section: for every instruction of
every function, matched or not, the line of the original source file that
emitted it (199,591 rows, 5,454 tables). So before writing any C we know how
many lines a function had, their order, how many declaration lines sit before
the first statement (lines with no code), where loops close (line numbers go
back), and which statements MWCC scheduled into each other.

```powershell
python -B tools/skeleton.py show 0x1fe3c0           # retail code grouped by original line
python -B tools/skeleton.py emit 0x1fe3c0           # -> build/skeleton/<addr>/skeleton.cpp
python -B tools/skeleton.py check build/big10/1fe3c0 # draft vs retail, statement by statement
python -B tools/skeleton.py stats --min-size 2000   # big unmatched functions: lines, loops
```

* `emit` writes a body with one comment slot per original line at the same
  relative line (`/* L+16: 1fe3d8 lui a0,0x4e | ... jal 0x16e300 ... */`).
  Empty lines between the opening line and the first slot are the original
  declarations.
* `check` compiles the draft with `-g`, aligns it with retail and maps each
  retail line to the draft line that emits its code: retail lines out of
  order relative to the draft, retail lines split over several draft lines,
  draft lines that emit several retail lines (retail wrote the statement over
  more lines: `if (x & 0x80)` and `test_x--;` on separate lines, or a macro
  such as SCORE_DISP that retail had written out), and unaligned code.
  Report: `build/skeleton/<addr>/check.md`.

First look (Colosseum_Ext_Cockpit): 427 original lines over 786; 15 lines of
locals before the first statement; the draft maps them onto 254 lines with
9 out of order, and SCORE_DISP was 50 separate lines in the original.

### `tools/climb.py` - exhaustive line-move hill-climb (big functions)

Generalised from the big-10 thread's `build/big10/133960/hc.py`, which took
draw_tag_make (0x133960) from about 300 aligned edits to byte-identical.
shuffle.py samples a few hundred rewrites per step and moves statements only
inside one straight run; climb tries *every* move of every line in a region
to every other position (across blocks too), builds them all in parallel,
takes the best and repeats until nothing improves.

```powershell
python -B tools/climb.py build/<group>/<addr>                       # whole body
python -B tools/climb.py DIR --mark-a "case 4:" --mark-b "break;"   # region by markers
python -B tools/climb.py DIR --lines 120 180                         # region by source lines
python -B tools/climb.py DIR --range 0x134100 0x134400               # score one retail range
python -B tools/climb.py DIR --max-dist 20 --jobs 12 --minutes 60 --write
```

Score: aligned edits (registers count, branch fields masked), limited to
`--range` when given, ties broken by the whole function. A step costs
(lines x positions) builds; for bodies over 80 lines it limits moves to 20
lines unless `--max-dist` says otherwise. Output `build/climb/<addr>/best.cpp`;
`--write` updates the draft (original kept as `<name>.pre-climb`).
Warning: climb moves any line, including braces, `if (...)` and `case`
lines, so a "better" best.cpp can change what the code does. Diff best.cpp
against the draft and reject any move that changes control flow (group2:
0x2fdf00 went 200 -> 58 that way, all of it invalid).
Benchmark (2026-12-06, 3 registered 1.3-2.3 KB functions broken by 3 statement
moves, 5 min each): shuffle.py repaired all 3 (5-116 s); climb.py repaired 1,
and on the other two it stopped at 4 and 20 because one broken move sat in a
static inline outside the function body (climb only moves lines in one
region). The test favours shuffle (it was broken with shuffle's own moves);
climb's win on 0x133960 came from long cross-block moves. On 20 near donor
clones (inline_miner) shuffle gained nothing while climb matched area072_main
and cut 12 others (area037_init 24 -> 12). Run both: shuffle for small
rewrites, climb for statement order.
When to use which: shuffle.py for small drafts and for rewrites other than
order (commute, temps, casts, helpers); climb.py when the code is right but
in the wrong order, especially in big functions.

### `tools/inline_miner.py` - phrasebook of C lines from every matched function

Every matched function teaches which C line produced which instructions: a
`-g` compile of its source maps each retail word to a line (inlined helpers
are attributed to the calling line). The miner cuts all matched functions into
*phrases* (the code of one to four neighbouring lines), keyed exactly (opcode
+ immediates: struct offsets, constants, callee) and by shape (opcodes only),
and finds them in the retail code of every unmatched function.

```powershell
python -B tools/inline_miner.py index              # ~1 min: build/inline_miner/phrases.json
python -B tools/inline_miner.py scan               # hints for every unmatched function
python -B tools/inline_miner.py show 0x16fc40      # print one function's hints
python -B tools/inline_miner.py donors             # clone from the best donor, then prune
python -B tools/inline_miner.py inlines            # which inline helpers occur where
```

* `scan` writes `build/inline_miner/hints/<addr>.md` (and `hints.md` next to
  each auto-draft): for each retail range, the C line that produced exactly
  those instructions elsewhere, with the function it came from.
  `blame.py` reports print the hint under every wrong hunk.
* `donors`: for functions where one matched function explains >= 40% of the
  code, clone from that donor (siblings.py) and then *prune*: greedily delete
  statements and blocks the target does not have, scored by aligned words.
  This catches the case siblings.py misses: the target is a cut-down copy of
  a bigger matched function (emf5_fall is em03_fall without the knockdown
  branch). Drafts: `build/inline_miner/donor/<donor>/<addr>/`; summary
  `build/inline_miner/donors.json`.

First run (2026-12-05): 3,604 matched functions, 347k phrases; 1,840 unmatched
functions have hits, and 31% of their words are covered by an exact phrase.
Donor trial: em31_unarmed_wait 8, emf5_fall 9, npc11_fall 9, area101_prog 4
aligned words straight from the tool.

### `tools/unregistered.py` — finished matches nobody registered

Reads every `build/group*/*.txt|*.md` ledger line that starts with an address
and says MATCHED / matched / exact match / 0 words, for addresses the manifest
does not have. For each one it builds the group's draft (`build.py`) and every
source the line names (with the default flags, with and without gp) and runs
`finalize.py --dry-run` on an exact build. `--build` also builds every
unregistered draft dir and lists the exact ones.

```powershell
python -B tools/unregistered.py            # ledgers (a few minutes)
python -B tools/unregistered.py --build    # plus every draft dir
```

Report: `build/unregistered/report.md`, with the evidence line and the
command to register each byte-identical one. It never registers. First run
(2026-12-05) found 4 byte-identical matches in `src/calc/` that group2's
ledger marked "MATCHED ... NOT registered": 0x130c60, 0x132bb0, 0x132c10,
0x132d50.

### `tools/helper_scan.py` — conversion helpers (Vu0IntToFloat / Vu0FloatToInt)

Group 3's trick (section 6, "field loaded twice / redundant andi / mtc1
zero"): some retail conversions are asm volatile helpers, not C casts.

```powershell
python -B tools/helper_scan.py scan               # rank unmatched functions -> build/helper_scan/scan.md
python -B tools/helper_scan.py try DIR            # rewrite casts to helpers, search -> build/helper_scan/try/<addr>/
python -B tools/helper_scan.py batch              # `try` on every unregistered draft with in-place conversions
python -B tools/helper_scan.py selftest 0x3ef920  # strip a matched source's helpers, check `try` restores them
python -B tools/helper_scan.py validate           # how well the fingerprint predicts helpers in matched code
```

`try` adds `#include "include/vu0.h"` when it is missing and lets the
shuffler's hill climb pick which casts become helpers (`--all-rewrites` adds
the other rewrites). It also swaps vu0.h copy helpers per call site
(`copy_swap`: sceVu0CopyVector / Vu0CopyVector / ...Move / ...MoveW /
...MoveI / ...Sched, and the matrix family), because group 3's
efc1805_blood_earth2 (0x2f42e0) matched only with a helper and a copy swap
together; after the search it tries every pair of helper/copy edits on the
best text. On group 3's pre-helper draft of 0x2f42e0 it went 16 -> 1 word.
`batch` takes every unregistered draft whose retail has an in-place
conversion or whose source calls a copy helper, at any distance. Scaffolds
have no body, so functions without a real draft cannot be tried: `scan`
lists them (200 unmatched functions with a helper-style conversion, 41 with
a draft) so a drafter knows to use the helpers from the start. Self-tests: efc2301_splash 64 -> 0 words (4 helpers),
efc2303_dead_blood_init 25 -> 0 (3 helpers). First batch (19 drafts):
density_check_init 0x1d2130, a group2 near miss "195 words off, 32 bytes
short", matched exactly with two `Vu0IntToFloat` in 8 builds; the other 18
did not move.

The retail fingerprint is only a hint: helper conversions are always in place
(`mtc1 rX,$fN; cvt.s.w $fN,$fN`, `cvt.w.s $fN,$fN; mfc1 rX,$fN`), but plain C
casts often are too (validate: 12 of 17 helper users flagged, plus 118 matched
functions flagged that use plain casts). An out-of-place conversion is the
only reliable "no helper" sign. So the scan ranks, and the build decides.
Use a helper only where the byte match needs it; never add filler asm.

### `tools/regtrace.py` - why a register lands where it does (allocator trace)

Runs a draft's `build.py` with mwccps2.exe under a tiny debugger
(`tools/dbg32.py`) that stops inside the compiler's graph-colouring register
allocator (the same code as doldecomp/mweppc `Coloring.c`). No guessing: it
reads the compiler's own interference graph, colouring order and result.

```powershell
python -B tools/regtrace.py build/<group>/<addr>/build.py          # report
python -B tools/regtrace.py build/<group>/<addr>/build.py --all    # every vreg
python -B tools/regtrace.py build/<group>/<addr>/build.py --force pOm=s1,pMod=s2
```

The report lists, per register class, every virtual register in colouring
order with its variable name (`@NN` = compiler temp or inline parameter),
interference degree, simplify pass, our register and the register retail
gives that same vreg. "Retail register" is exact per vreg: the tool rebuilds
once per suspect vreg with only that vreg recoloured to k0 (f31 for floats)
inside the compiler, so it knows which words are that vreg. For temps it
prints the addresses that use them. The "why" lines say which pair is
coloured in the wrong order and what decides it.

How 3.0b50 colours (verified by the replay, which reproduces the compiler's
order exactly):

- vregs are numbered in creation order: arguments, then named locals, then
  temps; an inline's parameters get vregs in parameter order when it is
  expanded, before its body locals.
- simplify walks vregs in ascending number and pushes every node whose
  degree is below K (K = available registers, printed), in passes; when none
  is pushable it picks min spill cost / degree (marked `*`). Colouring pops
  the stack: a later pass is coloured first, and within one pass the
  HIGHER vreg is coloured first.
- each node takes the lowest free volatile register (v0, v1, a0, ...), else
  the next callee-saved one (s0, s1, ...) in colouring order. So the vreg
  that should get the lower register must be coloured first.

`--force NAME=REG,...` recolours vregs inside the compiler and prints the
resulting diff: 0 words means the function is pure allocation away from a
match; anything left is scheduling or code shape, not registers.

First result: classSCR::entry (0x223ac0) went from 10 to 2 words. The trace
showed the inline light_hit_check's parameters coloured in reverse; giving
the inline `(j, num, pLv, pLc, pSph)` with `j` as a parameter (vreg order
j < num < pLv < pLc < pSph) fixed all five registers. The 2 left are the
order of the two loads. Source `build/regtrace/223ac0/entry.cpp`.

`fix` tries rewrites automatically and keeps the ones that lower the diff:

```powershell
python -B tools/regtrace.py fix build/<group>/<addr>/build.py --minutes 10 [--class gpr] [--jobs 2]
```

Each round it traces the draft, takes the source lines of the vregs that are
coloured wrong (plus the bodies of inlines called on those lines), and
builds the shuffle.py rewrites that touch those lines, every reorder of an
inline's parameters (with all call sites), and "local to parameter": an
inline local set from a constant becomes the inline's first parameter and
each call passes the constant (also combined with a parameter reorder). It
accepts the best improvement, then tries pairs of the best non-worse edits,
and stops when nothing helps. The draft is left alone: rounds go to
`<stem>.regfix.cpp`, the best to `<stem>.regbest.cpp`, next to the source.
On group2's original 10-word draft of 0x223ac0 it finds the hand fix by
itself (local_to_param j=0 + moving pSph last, 10 -> 2).

### `tools/schedtrace.py` - why an instruction lands where it does (scheduler trace)

Same debugger as regtrace.py, with breakpoints in 3.0b50's list scheduler
(Scheduler.c). For each word that differs it names our instruction and
retail's (with their source lines and text), the cycle, and the rule that
decided, then sums the causes:

```powershell
python -B tools/schedtrace.py build/<group>/<addr>/build.py            # last pass (after allocation)
python -B tools/schedtrace.py build/<group>/<addr>/build.py --pass 0   # pass before allocation
python -B tools/schedtrace.py build/<group>/<addr>/build.py --all      # ready list at every word
```

How 3.0b50 picks the next instruction of a block (the trace reproduces
98-100% of its picks; the rest are the R5900 issue-slot check):

- the ready list is in source order; an instruction is ready when all its
  DAG predecessors are placed and its earliest cycle has come.
- when some register class is at its limit (live >= limit), it picks the
  ready instruction that lowers register pressure most; ties keep source order.
- otherwise: an urgent one (latest start <= cycle) first, then the one that
  frees more successors, then the longer critical path, then source order.

Causes it reports: "source order" (move the statement retail places first
above the other; the tool prints `try: put line A before line B`),
"dependency/latency" (retail's instruction waits on an input; `waits on:`
lists the predecessors and when they were placed, often a prologue store or
a volatile asm that orders memory), "register pressure", "priority" and
"issue slot". Line 65535 is compiler-made (prologue, argument copies). In
the pass after allocation, register reuse adds dependencies, so a register
difference shows up here too: fix registers with regtrace.py first.

### `tools/regalloc.py` — register-only near misses

Builds every unregistered draft and classifies its diff: `regs` (every
differing word differs only in register fields), `mixed`, `size`, `error`.
Then runs the shuffler with `--preset regalloc` on the `regs` ones.

```powershell
python -B tools/regalloc.py scan                     # -> build/regalloc/scan.md
python -B tools/regalloc.py run DIR --minutes 8
python -B tools/regalloc.py batch --max-words 40 --minutes 4 [--mixed]
```

First scan (2026-12-05): 17 register-only drafts (0x211b60 1 word, 0x216150 3,
0x1d80b0 4, 0x23fce0 5, ...), 30 mixed, 119 wrong size, 92 that no longer
build. The first batch (3 min each, about 6,000 builds per draft) improved
none of the 16: these were already hand-shuffled, so what is left is likely a
missing construct (an inline, a struct shape, a helper). Use it on fresh
register-only drafts, before parking them.

### `tools/flag_sweep.py` — compiler build and optimiser-pass sweep

Builds one draft with its own CONFIG under every distinct `mwccps2.exe` in
`build/toolchains` and a grid of settings: -O0..-O4, `-opt full|speed|space`,
`-inline off|noauto`, and `-opt full` with one optimiser pass switched off by
`-pragma "<pass> off"` (peephole, scheduling, opt_common_subs,
opt_propagation, opt_dead_code, opt_lifetimes, opt_loop_invariants,
opt_strength_reduction, opt_unroll_loops, opt_dead_assignments). Ranks by
aligned diff and counts delay-slot differences separately.

```powershell
python -B tools/flag_sweep.py build/group2/2042f0                 # all compilers x all settings
python -B tools/flag_sweep.py DIR --flags-only                    # 3.0b38 only (fast)
python -B tools/flag_sweep.py DIR --compilers-only                # default flags, every compiler
```

3.0b38 has no `-opt` keyword for scheduling or peephole; the pragmas work.
`-opt full` overrides the -O level (O2/O3/O4 full build the same). Report:
`build/flag_sweep/<addr>/report.md`. A matching pragma can go in the source as
`#pragma <pass> off` before the function and `#pragma <pass> reset` after;
tell group1 before registering a non-default setting.

Rudis_search_all_disp (0x2042f0): no compiler (22 distinct builds, 5 fail their
licence check) and no setting leaves retail's empty delay slots. `peephole off`
gives the exact size (904) but adds `andi 0xff` that retail does not have, so
retail had peephole on. The empty slots most likely come from the source
(see section 6, "Compares and branches").

### `tools/flywheel.py` — the compounding loop (run this in the background)

Every match makes its unmatched twins cheaper. The flywheel automates that:
each cycle it

1. reloads the manifest and takes the C matches it has not used as seeds yet
   (all of them on the first cycle);
2. scores every unmatched function against the new seeds (siblings.py opcode
   shape + name family) and keeps pairs at or above `--min-score`;
3. clones each pair with `siblings.emit` (rename, pins, literals, .data check)
   into `build/siblings/<addr>/`, keeping an older draft that is better;
4. shuffles clones that are a few words off (`--shuffle-max`, aligned words
   when the size is wrong) into `build/shuffle/<addr>/`;
5. sweeps every draft dir `build/*/*/build.py` that is not registered:
   exact ones are queued, near ones (<= `--shuffle-max` words) are shuffled;
6. checks each exact draft with `finalize.py --dry-run` and the pinned-data
   check, and lists it in `build/flywheel/READY.md` with the command to
   register it.

```powershell
python -B tools/flywheel.py --once                       # one cycle
python -B tools/flywheel.py --loop --interval 20         # forever, a cycle every 20 min
python -B tools/flywheel.py --once --min-score 0.6 --max-clones 150 --shuffle-minutes 1.5
python -B tools/flywheel.py --once --no-sweep            # clones only
python -B tools/flywheel.py --loop --register            # also register (finalize --no-gate --no-docs)
```

Without `--register` it never writes outside `build/flywheel/`,
`build/siblings/` and `build/shuffle/`; group1 (or whoever owns the gate)
registers from READY.md. With `--register` it skips any address whose group
draft dir was edited in the last 2 hours, so it does not race a group. State
(`build/flywheel/state.json`) remembers seeds used, pairs tried and drafts
shuffled, so a later cycle only works on what is new. Log:
`build/flywheel/log.txt`.

### `tools/blame.py` — which source lines are wrong (big functions)

Aligns the draft's code with retail (difflib, branch offsets masked) and maps
every draft instruction to the source line that emitted it, from the line
table of a `-g` object compile of the same source (same code; checked by
instruction count).

```powershell
python -B tools/blame.py build/group2/37da60          # draft dir or its build.py
python -B tools/blame.py 0xADDR --source x.cpp --defs x.defs [--gp none]
python -B tools/blame.py DIR --top 20 --context 2
```

Prints the percentage of words right in place, the positional diff and the
aligned edit count, and the worst lines. `build/blame/<addr>/report.md` shows
each bad line with its retail and draft instructions side by side
(objdump syntax; `insert` = draft-only, `missing` = retail-only, `replace`,
`branch target`). `annotated.cpp` is the source with `/* ok N | bad M */` on
every line that emits code: leave the clean lines alone, work on the rest.
Example: weapon_supply_main00 (0x37da60, 4 words) -> line 51, the copy loop,
where retail increments the pointer (`addiu a1,a1,4` then `lh 0(a1)`) and the
draft uses `lh 4(a1)`.

### `tools/shuffle.py` — near-miss shuffler (permuter)

**Known bug (group3, 2026-12-07, for the tools thread):** shuffle.py takes the target's symbol from `wb.resolve()` (the plain name, e.g. `emfa_move_guard`) and ignores a `function['symbol'] = 'mangled'` override in build.py. When that name is not in the ELF it falls back to `image.functions_at(address)[0]`. In a same-file draft (a static copy of a callee defined above the target, for IPA), that first function is the callee, so the score is wrong: emfa_move_guard 0x4017c0 scored 639 words in shuffle while build.py scored 8. Until it is fixed, don't shuffle drafts that define a static callee. A fix would read the symbol from build.py, or from the README `DWARF:` line, the way `build/group3/tub.py` does.

Rewrite `split_assign` (2026-12-06): `x = A + B;` -> `x = A; x += B;` and, for + | ^ &, `x = B; x += A;`. Building a DWARF local in steps moves it to another register (centering 0x213bb0 12 -> 0 words; the self-test re-finds it). Part of `--preset regalloc`.
Rewrite `barrier` (2026-12-07): MWCC forwards a member store to a read of the same lvalue in the very next statement (`volatile` does not stop it), so retail's reload after `this->farz = DAT; f(..., this->farz)` needs a statement in between. For `LV = e;` followed by a read of `LV`, it moves an independent neighbouring statement between the two; when they are already apart it pulls the read up or pushes the store down (to get the forwarding back). Multi-line calls count as one statement. make_view_matF 0x1465b0 went 30 -> 8 words on this fix. Part of `--preset regalloc`.

A decomp-permuter-style search that works on our CodeWarrior C++ drafts
(classes, inline members, asm blocks, `extern "C"`), which pycparser-based
decomp-permuter cannot parse. It finds the target function and the static
inline helpers in the source, applies semantics-preserving rewrites, builds
every candidate with the draft's own `build.py` CONFIG and keeps whatever
lowers the retail word diff (about 10-20 builds a second with 8 jobs).

Rewrites (each one has closed a real function here):

| kind | rewrite |
|---|---|
| `stmt_move` | move a simple statement within its run (schedule, FPU constant order) |
| `decl_move` | move a local declaration (s-register and FPU colouring follow declaration order) |
| `commute` | swap operands of `+ * & \| == !=` (only where precedence makes it safe) |
| `cmp_const` | `x > 5` <-> `x >= 6`, `x < 5` <-> `x <= 4` (picks `at` vs `v0` for slti) |
| `truth` | `if (x)` <-> `if (x != 0)`, `if (x == 0)` <-> `if (!x)` |
| `incdec` | `x++` <-> `++x` <-> `x += 1` |
| `sign` | `int` <-> `unsigned int`, `char` <-> `unsigned char`, `short` <-> `unsigned short` |
| `temp` | hoist a member/array read into a `__typeof__` temporary |
| `temp_expr` | hoist `a OP b` into a temporary, in place or declared at the top |
| `split_init` | `T x = e;` -> `T x;` ... `x = e;` |
| `if_swap` | `if (c) {A} else {B}` -> `if (!(c)) {B} else {A}` |
| `ternary` | `x = c ? a : b;` <-> if/else |
| `scope` | wrap 1-3 statements in their own `{ }` block |
| `index_cast` | `a[i]` -> `a[(int)i]` (stops index folding) |
| `barrier` | put an independent statement between a member store and its reread (forces the reload), or pull them together (forwards the store) |
| `decl_sink` | move a top-level local into the innermost block that holds all its uses (block-local register) |
| `compound` | `x = x + y` <-> `x += y` (all binary operators) |
| `for_while` | `for (a; b; c) {...}` -> `a; while (b) {... c;}` (skipped when the body has `continue`) |
| `reread` | drop a local that caches a member read and read the member at each use |
| `cse_local` | read a member the function reads several times into one local first |
| `temp_inline` | fold a local assigned once and read once back into its use |
| `split_var` | give a re-assigned local a new name from its next top-level assignment (one variable per DWARF local) |
| `helper` | `(float)x` -> `Vu0IntToFloat(x)`, `(int)f` -> `Vu0FloatToInt(f)` (registered by helper_scan.py; not in the default set unless helper_scan is imported) |
| `inline_operand` | in an `a \| call() \| b` chain, move a call-free operand (optionally with the constant after it, or a `(u_long)(x << n)` shift) into a tiny `static inline unsigned long si_opN(unsigned long v)`; selftest: screfc_after_image 14 -> 0 words in 3 s |
| `dup_local` | give a local a twin with the same value (`w_b = <same expr>`) and move some uses to it, then single uses back and forth (Fable: one value in two locals fixes an s0/s1 swap). In the default set and `--preset regalloc`. Untested win: on the undone screfc_procedural_mist example it did not find the w/h split in 4 min (39 words), because the right subset of uses is not among the first guesses |

`--preset regalloc` restricts the search to the rewrites that only move
values between registers (decl_move, decl_sink, split_init, temp, temp_expr,
temp_inline, reread, cse_local, split_var, scope, stmt_move, commute). The
random walk stops early when 2000 candidates in a row were already built
(the search space is used up).

Search: every single rewrite of the base first (hill climb, repeated from each
gain), then a random walk stacking 1-3 rewrites on the best and its
equal-score plateau. A region between `//@PERM` and `//@ENDPERM` lines is also
tried in every order (the old `build/group2/perm.py`).

```powershell
python -B tools/shuffle.py run build/group3/1d80b0 --minutes 10 --jobs 8
python -B tools/shuffle.py run 0x1d80b0                     # finds build/*/1d80b0/build.py
python -B tools/shuffle.py run build/group3/1d80b0 --list   # show the candidate rewrites
python -B tools/shuffle.py run --source x.cpp --defs x.defs --address 0x12de60
python -B tools/shuffle.py run DIR --only decl_move --only stmt_move   # restrict kinds
python -B tools/shuffle.py batch --max-words 40 --minutes 5 --jobs 8  # every ledger near miss
python -B tools/shuffle.py selftest 0x3846e0 --perturb 2    # break a match, check it repairs
```

Output: `build/shuffle/<addr>/best.cpp`, `best.diff` (unified diff from your
source: read it to learn what changed), `result.json` (trail of rewrites) and
`log.txt`; the batch writes `build/shuffle/summary.md`. Nothing in `src/` or
`config/` is touched. A 0-word `best.cpp` is registered the usual way with
the same CONFIG.

Batch input: every line in `build/group*/near*miss*.txt` that starts with an
address and says `N words`, skipping lines that say MATCHED/DEFERRED and
addresses already registered. The source is the path the line names (also
relative to the ledger's folder); the CONFIG comes from the `build.py` next to
it or from `build/*/<addr>/build.py`; `near-miss-group1` style `.defs` files
work too.

Proof: `selftest` broke `check_blood` (0x3846e0) with two declaration moves
(34 words) and the search restored it to 0 in 21 s; `pl10_move_hang`
(0x283c60) broken by three rewrites (42 words) came back to 0 in 92 s. The
first ledger batch did not close any of the parked near misses (those were
already brute-forced by hand); `set_parts_base_color` 0x2216c0 went 26 -> 25.

Scoring: when the draft's size differs from retail the search switches to
*aligned* scoring (`--aligned auto`, the default; `on`/`off` to force): retail
and draft are aligned with difflib over words with branch offsets masked, and
the score is the edit count, so one extra instruction costs 1, not every word
after it. A wrong-size draft can therefore climb toward the right size.
`result.json` records `"scoring"`. Self-test with `--aligned on`: check_blood
24 -> 0 in 25 s.

Limits: line-based parsing assumes one statement per line (scaffold style).
It does not invent new code (missing inlines, volatile, asm, struct changes);
it only reorders and respells.

### `tools/siblings.py` — sibling finder and cloner

Compares the register-free opcode shape of every function that is not yet in
C with every C-matched function (difflib ratio on opcode keys, plus a bonus
when the names agree after digits are masked, e.g. `move_type19 ~
move_type20`, `em2e_camera_ctrl ~ em22_camera_ctrl`) and clones the closest
one onto the target with `family_clone.py`'s alignment (callees, gp and
absolute addresses, immediates), then:

- renames the function and, from the mangled names, the class
  (`classEMNPC_CORE` -> `classEMNPC_UNIT`);
- **re-reads cloned function-pointer tables from the target's retail data**
  (`fix_tables`): an initializer of function names and zeros is matched to the
  built table the clone's `lui/addiu` addresses; the retail table at the same
  code offset is read up to the next address any retail code refers to
  (`build/siblings/data_refs.json`). The rewrite is tried with trailing zeros
  dropped (alignment padding) and then kept (NULL terminator). New entries get
  a declaration and a defsym, the `.data` pin moves with the table, and the
  change is kept only if the diff drops. This made em2e_battle_wep_pole
  (3-entry table, seed has 6) come out exact with no hand edits;
- shifts a pinned `data`/`rodata`/`sdata` by the address delta the clone shows,
  including gp-relative loads (`lwc1 f0,-0x73ec(gp)` vs `-0x73f0`: `.sdata` pin +4);
- repairs literals that produce a wrong immediate (float constants from
  lui/ori pairs, ints, `x++` -> `x += 40`);
- **checks the pinned .data/.rodata contents against retail** and re-points
  function-pointer table entries at the retail table's functions. The gate
  compares code only, so a cloned table can "match" while naming the seed's
  functions; siblings.py reports `DATA TABLE DIFFERS` when it cannot fix it.

```powershell
python -B tools/siblings.py scan --min 0.8          # build/siblings/report.md (all unmatched, ~7 min)
python -B tools/siblings.py scan --group group3     # only your group's units
python -B tools/siblings.py find 0x2619e0           # closest matched functions for one target
python -B tools/siblings.py emit 0x2619e0 [--seed 0x262d70] [--top 3]
python -B tools/siblings.py batch --min 0.9 --limit 40
```

`emit` writes `build/siblings/<addr>/<name>.cpp`, a scaffold-style `build.py`
(so `shuffle.py run build/siblings/<addr>` works), and `README.md` with the
seed, the fixes applied, the data check and every substitution. Check the
substitutions before trusting names.

Proof (first batch, 2026-12-05): 32 unmatched functions had a sibling with
score >= 0.8; seven clones came out exact in code and data:
`ctrl09_move_init` 0x324100, `efc1200_pckt_move` 0x298900, `unit_main`
0x28d9e0, `om_main` 0x199010, `player_main` 0x14d1e0, `ctrl_main` 0x2990c0,
`actor_main` 0x2acf20. The rest are starting drafts (3-170 words).

### `tools/asm_probe.py` — inline-asm block probe

MWCC 3.0b38 switches off sign-extension elimination, load CSE and zero-register
sharing for a whole basic block that contains non-empty inline asm (found by
group 3 on Om0a_jnt_calc). Retail shows it as redundant `dsll32/dsra32` after
`lh`/before `sh`, a field loaded twice, mul/mul/add instead of mula/madd and a
separate `mtc1 zero` per constant. The probe inserts `asm("nop");` (or your
`--spell`) before every statement, builds each variant and ranks the spots by
an aligned diff minus the probe's own nop.

**Diagnostic only (rule from 2026-12-05):** inline asm outside `src/include/vu0.h`,
`asm("nop")` filler included, is refused at registration
(`python -B tools/asm_check.py --file F`). Use the probe to find *which* block
retail compiled that way, then reproduce it with a vu0.h helper that a real
byte match needs, or park the function. flywheel.py skips exact results with
inline asm and autodraft.py marks them `exact-asm`.

```powershell
python -B tools/asm_probe.py build/group3/293900 [--inlines] [--jobs 6]
python -B tools/asm_probe.py 0x29c150 --spell 'asm("nop");' --spell 'Vu0IntToFloat(0);' --nop-words 0
python -B tools/asm_probe.py DIR --volatile     # also probe with __asm__ volatile("nop") (whole-function CSE off)
python -B tools/asm_probe.py DIR --toggle       # flip volatile on each asm already in the draft
```

Output `build/asm_probe/<addr>/report.md` and `best.cpp`. Proof: on
Om0a_jnt_calc (0x293900) it ranked the `rad_wheel_r[0]` statement first
(175 -> 149 aligned words) out of 198 spots in 21 s, the block group 3 found
by hand. Which invisible asm the original had is still open; `vu0.h` helpers
(`sceVu0CopyVector`, `Vu0IntToFloat`) poison their block too, so a real
VU0 copy or conversion in that block is the first thing to try.

### `tools/types_harvest.py` — shared types catalogue

Collects every struct/class, `extern` global (with its defsym address),
recurring `#define` and inline helper from the matched sources.

```powershell
python -B tools/types_harvest.py scan [--drafts]    # build/shared_types/{known_types.h,catalog.md}
python -B tools/types_harvest.py lookup GAME_FLAG   # every variant + where it is used
python -B tools/types_harvest.py lookup 0x552230
python -B tools/types_harvest.py lookup RAND_STEP
python -B tools/types_harvest.py lookup FLAG_CHK
```

`known_types.h` holds the richest variant of each shared struct, extern decls
with addresses, the most common form of each macro and (under `#if 0`, to copy)
each inline helper, each behind its own `#ifndef KT_<NAME>` guard. It is a
catalogue to copy from, not a shared header; nothing in `src/include` changes.
First scan: 3,522 sources, 852 structs, 1,322 globals, 140 macros, 252 inline
helpers. For full DWARF class layouts use `emit_types.py` (below).

---

## 3. Core workflow tools

| tool | use |
|---|---|
| `scaffold.py 0xADDR` | DWARF signature, locals (float[4] -> sceVu0FVECTOR, matrices, fn-pointer tables), class views at the offsets the code touches, call prototypes + defsyms, gp/absolute globals, `disassembly.txt`, `build.py`, `register.txt`. Suggests `--data` when it sees an initializer. `--like 0xSEED` copies a seed's settings. |
| `build.py` (per draft) | `python build/<g>/<addr>/build.py`: builds `SOURCE` with `CONFIG` through `workbench.build_score` and prints `size N (retail M) diff K words` plus each differing word. CONFIG keys: compiler, opt, flags, defsyms, gp (`'0x4b8a70'` for gp-relative globals), rodata (jump table address), sdata (gp constant pool), data (local initializer / PTMF table). |
| `workbench.py` | library: `resolve`, `build_score`, `instruction_text`, `retail_code`, `signature`, `entry_variant`, `manifest_by_address`, `default_config`. All new tools build through it. |
| `finalize.py` | close-out: exact build required, writes the guarded source to `src/<unit>/`, registers it, then (group1 only) the gate and docs. Groups use `--no-gate --no-docs`. `--dry-run` verifies only. Both also compare every pinned `--rodata/--data/--sdata` section with retail (data_audit check) and refuse with exit 5 on any data diff. No `--callee`. |
| `register_function.py` | lower-level registration with a file lock on the manifest; supports `--callee SYM=ADDR` for same-file builds. |
| `tu_build_function.py` | builds one function from a source that also defines its static callee(s) (`--callee mangled=addr`), so CodeWarrior's cross-call register allocation (IPA) matches retail. |
| `ipa_candidates.py` | lists callers that keep a caller-saved register across a same-unit call: those need `tu_build_function.py`. `--parks` builds every near miss in `build/*/near*miss*.txt` and flags (`*`) the ones that call a registered function lower in the same file and whose diff is register names and nops only (or 1-2 instructions more): try those with `build/fable/tub.py` (area206_prog, Em2e_damage_com_damage). `--no-build` lists the callees only. |
| `emit_types.py ../SLES_529.50 --name T --out X.h` | full DWARF layouts of named types (`build/recovered-types-regen.h` has them all). |
| `diffclass.py` | buckets each differing word (allocation, offset, frame, gp, delay slot, ternary...) and names the usual lever. |
| `family_clone.py --seed A --target B` | the alignment/substitution engine siblings.py uses; run directly when you already know the seed. |
| `check_vu0.py` | lint for `src/include/vu0.h` (asm strings must be one line with `\n\t`). Run after any vu0.h change; the gate runs it. |
| the gate | `finalize.gate()`: check_vu0, `run_matches.py` over the whole manifest, `metrics.py --verify`, `compile_all.py`, `asm_verify.py`, `remaining.py status`. Only group1 runs it, then `update_docs` and commits. |

Same-file (IPA) symptom: a caller-saved register (a0-a3, v1, t*) read after a
`jal` before anything writes it, a call whose `a0` is never set, or a frame
16 bytes smaller than yours. Define the callee `static` in the same source
(copy its matched body) and build/register with `--callee`
(`build/group2/tub.py`, `build/group3/regtu.py`).

---

## 4. Group helper scripts

Per-function drafts live in `build/<group>/<addr>/` (`build.py`, the source,
`disassembly.txt`, `README.md` with the DWARF name, `register.txt`).

| script | use |
|---|---|
| `build/group2/fin2.py ADDR "note" [args]` | stage `build/group2/ADDR`'s source and run `finalize.py --no-gate --no-docs` with its build.py CONFIG and the DWARF symbol from README.md |
| `build/group3/reg.py ADDR` | the same for group3 drafts |
| `build/group2/fin.sh ADDR SRC SYMBOL NOTE` | older shell form of the above |
| `build/group2/tub.py 0xADDR SYM=0xCALLEE`, `build/group3/tub.py` | same-file (IPA) build and compare |
| `build/group3/regtu.py ADDR SRC DEST CALLEE=ADDR` | register a same-file build via `register_function.py --callee` |
| `build/big10/opdiff.py ADDR DIR` | mnemonic-aligned diff of retail `DIR/dis.txt` against `DIR/build/candidate.elf`: shows inserted/missing instructions instead of a shifted word diff |
| `build/big10/v5.py DIR DIR/wN.py` | variant runner: `wN.py` sets `RANGE=('0xSTART','0xEND')` and `V={name: [(old, new), ...]}`; each variant is applied to `DIR/base.cpp`, built, and reported as diff words plus aligned-edit stars (writes `DIR/v_NAME.cpp`; leaves the last variant in `DIR/src.cpp`, so copy base.cpp back afterwards) |
| `sh build/big10/greedy.sh DIR 0xSTART 0xEND PASSES SIZE` | greedy single-line moves, alternating declarations (`brute2.py`) and the statement run between the locals and the first `pPrim->mTag`/`if` (`brute.py`); keeps the best move while it lowers the diff and only accepts builds of SIZE bytes (`"[0-9]*"` for any). Start from `DIR/base.cpp`. Matched img_entry_09 0x2e9ad0 and took img_entry_02 from 43 to 36 words once bag.py was clean |
| `sh build/big10/greedy3.sh DIR 0xSTART 0xEND PASSES SIZE "START LINE" "END LINE"` | the same for any line run between two text markers (`brute3.py`), e.g. the packet stores: `"    pPrim->mTw = " "    DAT_004f07f0.entry"`. Lighter than `tools/climb.py` (one region, one move per pass) |
| `build/group2/perm.py DIR ADDR` | every order of the `//@PERM` region (now part of shuffle.py) |
| `build/group2/sbs.py`, `sbsop.py`, `cmp.sh ADDR LEN`, `build/group3/sbs.sh ADDR LEN` | side-by-side retail vs build disassembly (sbsop masks registers to show structure) |
| `build/group3/dis.sh`, `disb.sh DIR ADDR SIZE` | disassemble retail / candidate |
| `build/group3/err.py ADDR` | rebuild with full compiler diagnostics |
| `build/group3/names.sh ADDR...` | mangled defsym names used in the manifest for those addresses |
| `build/group2/fam.py SRCDIR DSTADDR SUFFIX SEEDHEX` | efc `_event`/`_area` twin of a matched efc_set function |
| `build/group2/seedblock.py`, `userand.py` | rewrite PRNG blocks into the one-expression `RAND_STEP()` macro |
| `build/group2/pcktfix.py` | rewrite the open-coded efc packet step into the `pckt_move` inline |
| `build/group2/torch_gen.py`, `build/group3/gen_torch.py`, `build/group1/torch/torch_gen.py` | Torch_SE_Controler_* generator |

---

## 5. Every tool in tools/

Grouped by job. Older bulk-pipeline tools (Ghidra/LLM drafting, compiler
matrices) are kept for reference; the per-function loop above is what works.

**Start a function**
`rank.py` next targets: best draft of every unmatched function, ranked, with semdiff labels · `semdiff.py` calls, args, cases, fields and section-6 hints, draft vs retail · `pragma_sweep.py` per-function pass pragmas in the source · `dwarfregs.py` draft variables/registers vs retail DWARF · `twopass.py` dummy-local probe for the saved-register order · `kit.py` rewrite starter kit (annotated asm, DWARF variables, matched usage of callees and globals) · `unitflags.py` compiler setting per original source file · `declorder.py` declaration order and local-at-first-use permuter · `propagate.py` replay a family fix on sibling ports · `families.py` structural template for each unmatched function · `skeleton.py` original line layout from the retail line table (big functions) · `autodraft.py` compiling Ghidra draft for every unmatched function · `inline_miner.py` C-line hints from matched code, donor clone + prune · `climb.py` exhaustive line-move hill-climb for big functions · `unregistered.py` finished matches nobody registered · `helper_scan.py`
conversion-helper candidates · `flywheel.py` background loop: clone twins of every new match, shuffle, queue
exact ones · `scaffold.py` typed draft · `siblings.py` clone from a matched twin ·
`family_clone.py` seed->target clone · `clone_synth.py` clone with explicit
substitutions · `family_batch.py` batch clones · `call_draft.py` Ghidra draft
with calls to a TU · `vu_draft.py` VU operands Ghidra misses ·
`fix_draft_addresses.py` raw addresses -> symbols · `retype_locals.py` DWARF
local types · `type_repair_batch.py` global load/store types ·
`derive_stores.py` / `derive_trivial.py` / `recover_thunks.py` /
`recover_dispatchers.py` template recovery of trivial functions ·
`remaining.py` worklist + scaffold for remaining ranges. · `data_audit.py`
pinned jump tables and data of registered entries vs retail (gate step)

**Choose what to work on**
`work_queue.py` rank backlog by expected cost · `near_queue.py` rank near
misses by expected bytes · `unit_queue.py` unit-first ranking ·
`family_scan.py` cluster remaining functions · `template_scan.py` known
families for one function · `unit_report.py` per-unit ladder and callee
readiness · `ipa_candidates.py` same-file build candidates ·
`leaf_candidates.py`, `survey_leaves.py`, `survey_literals.py`,
`classify_leaves.py`, `trace_candidates.py`, `trace_range.py`,
`tail_classify.py` leaf/asm-track surveys · `pilot_sample.py` sample ranges.

**Build and compare**
`build_function.py` compile + link at the retail address (`--data/--rodata/
--sdata/--gp` pins) · `tu_build_function.py` same-file build · `tu_build.py`
rebuild a whole unit · `workbench.py` shared helpers · `match.py` ELF reader
and comparer · `live_diff.py`, `near_misses.py --diff`, `show_failures.py`,
`inspect_diff.py`, `register_diff.py`, `switch_diff.py`, `match_map.py`,
`diffclass.py`, `triage.py` diff views and classifiers · `r5900.py` objdump a
range · `metrics.py` matching metrics.

**Search source shapes**
`schedtrace.py` scheduler trace: why each instruction is where it is, per word · `regtrace.py` register allocator trace: per-vreg retail register, colouring order, why, --force what-if · `shuffle.py` permuter for C++ drafts (use this first) · `regalloc.py`
register-only near misses · `flag_sweep.py` compiler/pass sweep · `blame.py` which
source lines emit the wrong words (big functions) · `asm_probe.py`
asm-poisoned block finder · `mutate.py` lever catalogue BFS · `regsearch.py`
config-driven byte-neutral variants · `decl_scan.py` declaration order ·
`match_lab.py` / `match_batch.py` / `auto_match.py` / `beam_synth.py` /
`shape_lab.py` / `search_batch.py` / `source_trials.py` / `run_matches.py`
older variant searchers · `permute.py` + `perm_strip.py` wrapper for the real
decomp-permuter (plain C only) · `near_finisher.py` known mechanical fixes ·
`flag_probe.py`, `compiler_matrix.py`, `compiler_id.py`, `compiler_audit.py`,
`probe24.py`, `probe_all.py`, `check_compiler.py`, `optfull_batch.py`,
`compile_all.py`, `diff_batch.py` compiler/flag sweeps (the compiler is
settled; rarely useful now) · `decompme_probe.py` + `decompme_*.ps1`
decomp.me runs · `unit_repair.py` benchmark shared repairs ·
`matching_cc.py`, `test_matching_cc.py` scheduling experiments.

**Types, symbols, data**
`types_harvest.py` catalogue of what sources declare · `emit_types.py` DWARF
type declarations · `class_layouts.py`, `lookup_offset.py`, `type_layout.py`
member at an offset · `dwarf1.py`, `retail_symbols.py`, `function_context.py`,
`pc_context.py`, `variable_inventory.py`, `aggregate_signatures.py`,
`float_signatures.py`, `check_emitted_sizes.py` DWARF queries ·
`gp_references.py`, `absolute_references.py`, `table_references.py`,
`pointer_candidates.py`, `typed_pointer_tables.py`, `indirect_inventory.py`,
`call_inventory.py`, `document_symbols.py`, `reconcile_methods.py`
references and tables · `duplicate_ranges.py` identical ranges ·
`program_layout.py`, `refresh_analysis.py`, `verify_disc.py`,
`schedule_inventory.py` whole-program analysis.

**Register and verify**
`finalize.py` close-out · `register_function.py` lock-protected registration
(`--callee`) · `run_matches.py` gate runner · `check_vu0.py` vu0.h lint ·
`coverage.py`, `metrics.py` coverage · `link_program.py` whole-program link.

**Assembly track** (functions C cannot produce)
`asm_track.py`, `asm_transcribe.py`, `asm_bulk.py`, `asm_manifest.py`,
`asm_verify.py`. Moving an asm entry to C is the main source of new coverage.

**Bulk pipeline / LLM worker** (historical)
`pipeline.py`, `build_all.py`, `draft_all.py`, `ghidra_pipeline.py`,
`local_decomp.py`, `local_decomp_dashboard.py`, `worker_control.py`,
`source_sweep.py`, `match_triage.py`, `attempts.py`, `compact_ledger.py`,
`reset_stores.py`, `reset_trivial.py`. See `tools/LOCAL_WORKER.md`,
`tools/MATCHING_TOOLKIT.md`, `tools/FAMILY_WORKBENCH.md`, `tools/WORKBENCH.md`.

---

## 6. Matching tricks by symptom

Collected from the groups' notes (project memory, `build/*/near*miss*.txt`).
Function names in brackets are where the trick was found; grep `src/` for
them to see it in matched code. Before decoding a big function, grep `src/`
for a matched sibling with the same block, and run `siblings.py find`.

### Vector / VU0 code (`src/include/vu0.h`)

- `lq rX,0(a); sq rX,0(b)` = `sceVu0CopyVector(dst, src)`. Address and temp
  registers swapped: `Vu0CopyVector`. A dead `move v0,sN` (or `move vN,sN`)
  before the lq: `Vu0CopyVectorMove`; a dead `lw tN,OFF(sp)` before it:
  `Vu0CopyVectorMoveW` / `Vu0CopyVectorMoveI`. Matrix: `sceVu0CopyMatrix`,
  `Vu0CopyMatrixMove`.
- MWCC schedules the asm's instructions individually: an `lq ... addu ... sq`
  or `lq; b; sq`-in-delay-slot is still one copy helper. The asm is a barrier:
  read a member into a local before the copy if retail loads it first.
- `ld vN,-OFF(gp)` then `sd` to the stack = a local aggregate initializer
  of 8 bytes or less placed in .sdata: build with `-sdatathreshold=8`, pin
  `sdata` to 0x4b8a70-OFF, and give every extern
  `__attribute__((section(".data")))` so the other globals stay absolute
  (area210_main 0x40bd90). group2's fin2.py now passes build.py's flags and
  sdata through to finalize.
- `lui/addiu` of a .data address then `lq` = a local aggregate initializer:
  write it in C and pin `data`. Zero vector `sceVu0FVECTOR v = {0}` gives the
  16-iteration byte-clear loop. Two branches copying the same initializer =
  one inline called twice.
- libvu0 calls 0x103000-0x103b98 are declared in vu0.h (pass defsyms).
  View/sphere clip test (`vsub; vmula...; cfc2 vi17; andi 0xf0`) =
  `Vu0ViewClipFlag` / `Vu0ViewClipFlagNeg`. `sqc2 vf0` + float stores =
  `Vu0SetVectorXYZ1`.
- MMI ops (psubw...) need a CodeWarrior `asm { }` block, not `%N` operands;
  never name a C variable v0/v1/a0 inside it. Such a block belongs in a new
  vu0.h helper (see "Inline asm rule" in section 7), never in a draft.
- `mtc1 a; ...; li v0,K; mtc1 v0; nop; cvt.s.w; cvt.s.w; div.s` with a
  constant K converted at run time = a small `static inline float f(int a,
  int b) { return Vu0IntToFloat(a) / Vu0IntToFloat(b); }` called with `K`.
  Calling the helpers directly in the function, or using `(float)` casts,
  folds or reorders the constant (smooth_walk_blend_l/r).
- New helpers go only in vu0.h, with a `VU0_PORTABLE` C fallback, and existing
  helpers never change. Run `tools/check_vu0.py`; keep asm strings on one line.

### Register allocation (same instructions, registers differ)

- **Values before a call sit in a3 / t0 (or another argument register) for no
  visible reason, and the pre-allocation scheduler orders their uses "wrong"
  whatever the spelling:** the call takes more arguments than the draft's
  prototype. Loads that feed only an argument go straight into the argument
  register and stay live until the `jal`, which changes both the colouring
  and the pass-0 pressure order (an operand that is still needed by the call
  is not killed by its other use). Cms_MovieDemux 0x30f820 sat at 7 words for
  days: the callee at 0x10da80 is `sceMpegDemuxPssRing(mp, data, size, ring,
  ringSize)`, not the 3-argument `sceMpegDemuxPss`; passing
  `mstr->CmsStrBuffAdr, mstr->CmsStrBuffSize` as arguments 4 and 5 matched at
  once with the plain one-line expression. Check the callee's real argument
  count (SDK headers, or which of a0-a3/t0-t3 it reads) before fighting
  registers around a call.
- How the pass-0 (pre-allocation) scheduler scores an instruction, read from
  3.0b50 (0x4c34f0): 16, minus 2 for each register operand whose last pending
  use this is, plus 1 for each register it defines that has a use; lowest
  goes first, ties in source order, two picks per cycle, one load per cycle.
  A register that is live-out of the block (or still read by a later
  instruction such as the `jal`) is never "killed". `build/fdemux/ops.py`
  prints a block's pass-0 instructions with operands, vregs and live-in/out;
  `build/fdemux/sd.py` prints the picks with their scores.
- `#pragma opt_dead_assignments off` before a function keeps named locals as
  their own vregs in declaration order (normally single-use locals are
  renamed to temps), which gives direct control of colouring order without
  volatile casts. Not needed for 0x30f820 in the end, but it took that draft
  from 7 to 4 words.

- Two vregs swapped (or a rotation of s-registers) and shuffle/declorder do
  not move them: run `tools/regtrace.py` on the draft. It names the pair, says
  which one retail colours first, and whether vreg order (creation order) or
  the simplify pass decides it; `--force` confirms the fix before you write it.
  For inline parameters, the parameter order is the vreg order (0x223ac0).
- Two long-lived **CSE temps** swapped, both in pass 1: the later-created temp
  is coloured first. Creation order can be flipped by the *type* of a mask
  literal (adding `u` to the constant changes the IR and the temp order), but
  that can push the earlier temp into simplify pass 2, where it takes v0.
  Add a `volatile` local that **replaces an existing load** (same `lw`/`ld`,
  so the code is unchanged) to get a real low-vreg neighbour: it is pushed in
  pass 1 and decrements the stuck temp's degree, bringing it back into pass 1.
  Pl_check_crouch_stepwalk 0x169920 (10 -> 0): `& 0x20000u`/`& 0x40000u` on
  the two DAT_00552230 checks flips the DAT/mPad_on CSE order, then
  `unsigned long attr = *(volatile unsigned long *)&pPlayer->mAttribute;`
  (non-volatile is coalesced and does nothing) drops DAT's degree 25 -> 23;
  mPad_on (higher vreg) -> a0 and DAT -> a1. The volatile read is 32/64-bit
  memory-safe here; use the field's exact type.
- **A cheap computed value is rematerialised at the call and takes a0, while
  retail keeps it in a1**: the build's argument-constant temp (e.g. `256`) is
  created first (right-to-left argument evaluation) and gets the lower vreg,
  so the later colour temp is coloured first into a0. Passing a plain named
  local does not help - MWCC rebuilds the cheap expression at the call. Put
  the volatile read inside the local's initialiser instead, so it cannot be
  rebuilt: `unsigned int col = *(volatile unsigned char *)&p->mAlpha << 24 |
  0x808080;` then pass `col`. The value keeps its earlier low vreg, the
  `256` temp gets the higher vreg and is coloured first into a0. work_trans
  0x3f7850 (6 -> 0, all six words were this a0/a1 swap).
- **Saved registers rotated by one stuck named local** (all params/no_reset in
  pass 2, the straight-form assignment makes one local live too long): the
  same volatile-read trick works on saved registers. Read an existing load
  into a non-volatile local with a `volatile` *access*
  (`unsigned int mot_set = *(volatile unsigned int *)&pEm->mpMot_set;`) and
  **declare that local before the stuck local** so it gets the lower vreg.
  It is pushed in pass 1 and decrements the stuck local's degree, letting it
  (and the params) fall into the right pass. Human_motion_set 0x250fd0
  (30 -> 2) used this plus an inline `mask_attr(a) { return a & ~0x10; }` to
  materialise the `li -17` mask before the unconditional `andi 0x10`, and
  `masked_attr`/`masked_now` locals to fix the final `beq` operand order
  (2 -> 0). Declaration order of the volatile local is the lever; the access
  replaces an existing `lw`, so no instruction is added.
- One variable reused in several switch cases where retail keeps them apart
  (DWARF or regtrace shows a variable with "mixed" votes: most of it in one
  register, a few words in another): give that case its own block-local
  variable. Colosseum_Ext_Cockpit (0x1fe3c0) went from 97 to 15 words: case 4's
  loop got block-local x4/x3, case 9 uses x_hosei4 instead of y_hosei, and
  x_hosei4 was declared after x_hosei3 so it is coloured first (regtrace said
  so).
- DWARF lists several locals with the same name in different registers (for
  example 19 separate `i`s): give every loop its own block-local
  `unsigned int i` instead of one function-wide counter. screfc_edge_detect
  (0x2cb400) went from 462 aligned edits to 50 with this.
- A loop that tests a bit mask and a table entry with two counters
  (`sllv` on one register, the index on another): keep a separate `bit`
  counter (`for (i = 24, bit = 0; i < 48; i++, bit++)`), not `1 << (i - 24)`
  (search_free_vch 0x227050).
- First-declared local gets the highest s-register; float temps get FPU
  registers in reverse declaration order: permute declarations
  (`shuffle.py --only decl_move`).
- Hoisted float constants get registers in order of first use: permute
  independent statements (`stmt_move`).
- Use every DWARF local the scaffold lists, block-scoped where DWARF lists a
  name twice; DWARF register numbers tell you which local holds which value.
  Reusing one variable for two DWARF locals breaks colouring.
- A pointer re-derived mid-function, or an extra `move aN,sN`, = an inline
  helper with its own local (`pF = &pEm->mFree`); retail register-only diffs
  around a member pointer can need a tiny static inline taking it as a param.
- Operand order of a commutative `addu`: `(int)ofs` cast, `(T*)(i*16 + (char*)base)`
  for index-first, `tmp = p[i]; if (tmp == x)` for load-first `bne`.
- Two values in v0/v1 swapped across an if/else: assign the later-used one first.
- A local that retail keeps in its own register: declare it block-local
  (`short chg = 0;` inside the block).
- A small loop whose counter, base pointer and hoisted field come out in
  rotated a-registers: give the loop its own block-local counter
  (`{ int n; for (n = 0; ...) }`) instead of reusing a function-wide one.
  In a big switch function, a value that changes s-register between cases
  (s0 vs s3) wants a shared variable reused across those cases, not a fresh one
  (group2: resource_set_core 0x138ca0).
- Locals spilled to the stack: the slot each one gets (sw sN,192(sp) etc.)
  follows declaration order, so permute declarations to fix slot offsets.
  Spills at regular offsets (192/208/224) that DWARF does not list are
  strength-reduced `i*K` induction variables, not locals: do not invent
  variables for them (group2: classSTATUS::trans 0x2fdf00).
- A u8 flag byte toggled bit by bit (`andi/or` pairs): write explicit masks,
  `x = (x & ~2) | ((f == 0) << 1);`, not a bitfield struct.
- A result checked with `beq v0,2 / beq v0,1` chains: write `if (r == 2) ...
  else if (r == 1)`, not a switch.

**Commutative `or` operands still swapped after every operand order and inline helper** (selbgcursor_disp 0x215be0, found by DeepSeek 2026-12-07): wrap one operand in a comma expression with a variable it already uses, e.g. `X(...) | (y, ((y - 8) + 0xf20) << 19)`. The value is unchanged, but the operand is created later, so the `or` takes retail's operand order.

- **A compare constant (`li a2,1`) sits in an argument register with a lower
  one skipped (a1 free), and no source shape moves it** (area043_prog
  0x3153d0, 11 -> 0, parked by six threads): the constant is coalesced with a
  call argument that the draft's prototype is missing. Look for the next call
  on that path that does not load that register itself: retail's
  `bgm_play_end(&BGM, 0, 1, 2.0f)` has a `track` argument in a2 that Ghidra
  dropped because the callee's `li` was reused from the compare. Check the
  callee's matched source or DWARF for its real parameter list;
  `build/fable4/nb.py build.py VREG,...` prints a vreg's interference
  neighbours (a constant that IS a physical register shows as `PHYS a3`).

### Scheduling and load order
- Four `lwc1` then four `swc1` (ours interleaves load/store pairs): copy the
  vector as a struct whose only member is `float v[4]`
  (`pCtrl->mFree0 = pCtrl->mPos;`, ctrl13_init 0x353b20); separate float
  temps or an inline copy interleave.
- `slti at,v1,2; bnez at` (retail) vs ours `slti v1,v1,2; bnez v1`: write the
  test as `x > 1` instead of `x >= 2` (damage_start 0x24a400).
- A global stepped and tested at once (`sw v0,seed` then `andi v0,v0,1`, no
  reload): put the assignment inside the test,
  `if ((DAT_004ec270 = RAND_STEP_EXPR) & 1)` (0x2ad200).
- Retail reloads a global byte right after storing it, but your build reuses
  the stored value: declare the global as a member of a struct global. MWCC
  CSEs a plain global but not a struct member (group 3, task_init 0x3f6d30).
- Retail reloads a global after a store through an unrelated pointer
  (`sw v1,800(a0)` then `lhu a0,DAT_0053e326` again) but ours keeps it in a
  register: declare the global `volatile` (cut-frame counter `DAT_0053e326`,
  ctrl0d_move_main 0x329170).
- `for (p = f(0); p; p = f(p))` gives `move a2,v0; beqz a2`; retail
  `beqz v0` + `move a2,v0` in the delay slot is
  `if ((p = f(0)) != 0) do { ... } while ((p = f(p)) != 0);`
  (get_effect walks, 0x329170).
- Table scan `while (t[i].k != END && t[i].k < cut) i++;` compiled as a
  `b` to the bottom; retail tests END on top and jumps back to the second test:
  write `while (t[i].k != END) { if (t[i].k >= cut) break; i++; }`.
- One branch of an if/else ends `b X` where X is the other branch's final
  `b end` + delay-slot instruction (e.g. `li s1,-1`): the statement is common
  to both branches, so hoist it after the if/else (`ret = -1;` after the
  restart if/else took classPAUSE_MENU::main 0x349390 from 4 words to a match).
- `li v0,0xffff` where retail has `li v0,-1` before an `sh`: the global is a
  signed `short`; store `= -1` to it, not through `(unsigned short *)`.
- fin2/finalize reports `symbol mismatch ...Fv` vs `...Fi`: the method takes an
  unused `int` parameter; declare `main(int)`.

- Long runs of independent statements in a big function: the big10 thread's
  parallel statement-order hill-climber `build/big10/133960/hc.py` (moves one
  line at a time inside a marked snippet, scores aligned edits with
  `sbs.py`, keeps the best) took draw_tag_make (16 KB) from ~300 edits to 0.
  It is a candidate for promotion into `tools/`; until then copy it next to
  your draft (it expects `work.cpp` and `../sbs.py`).
- Statement order of independent assignments shows up in the prologue
  schedule: brute-force it (`shuffle.py`, `//@PERM` regions).
- Retail loads a global before a struct field in a compare: read the global
  into a local first (`unsigned int frame = DAT_004ecd34;`).
- A loop over one row of a global table where retail keeps a hoisted field
  pointer (`addiu s0,s1,4` before the loop, `lbu a1,0(s0)` inside) and the
  row address is computed before the `lui`: index the table directly each
  time (`DAT_00437ce0[type].num`, `.id`, `&DAT_00437ce0[type]`) instead of a
  local row pointer (Set_sandsmoke 0x1ce650).
- Fixed-address globals: `extern T DAT_xxx;` + defsym, never `*(T*)0xADDR`
  (a cast address aliases locals and blocks scheduling).
- A store that forces reloads of neighbouring fields: model the block as one
  struct (game-flag block 0x552230 as `GAME_FLAG`; `types_harvest.py lookup
  GAME_FLAG`). Repeated `lw/and/sw` on one global = `volatile`.
- An evaluation order you cannot force: an embedded assignment into a dead
  local (`(pGenv_p = x)`), or wrap the block in an inline and permute its
  parameter order.
- Retail loads a field early and stores it last (`lw v1,4(v1)` up front,
  `sw v1,...` in the final delay slot) while you get load+store together:
  pass the value as a parameter to a static inline that does the other
  assignments first and stores the parameter last (group2: `def_set(this,
  mpQueue_top->pMess)` in classMESSAGE::queue_move 0x217200).
- Retail stores a value and reuses the register (`sh v0,A; bltz v0; sh v0,B`)
  while you reload it: an inline with a `short` parameter
  (`sel_result_set(this, x)`: `mSelResult = res; if (res >= 0) keep = res;`).
- `and` operand order wrong (`and v0,v1,v0` vs `and v0,v0,v1`) and swapping
  the C operands changes nothing: wrap it in `static inline unsigned int
  trg_check(unsigned int key) { return key & DAT_GLOBAL; }`.
- `if (--x < 0)` stores in the delay slot of `bgez` (`addiu; bgez; sw`);
  `x--; if (x < 0)` gives `sw; lw; bgez`.

- **A store/load pointer that retail recomputes per element while MWCC
  strength-reduces it to a running `sN += 1`:** write the access through a
  tiny static inline whose index is `unsigned int`
  (`static inline void pix_set(unsigned char *p, unsigned int no,
  unsigned char v) { p[no] = v; }`). The unsigned parameter blocks the IV
  and the inlined body keeps the same per-element store. 0x12e3a0
  Injection_clut went 1116 -> 1188 bytes (exact) and 273 -> 158 words.
- **A per-element sum that is one add short of retail** (retail re-adds the
  `w` terms every element, the draft pre-adds them once): split the
  assignment into several statements,
  `clut = (pixcel + (w & 2) * 2 + (w & 4)) & 7;`
  `clut += ((w & 1) + ((w & 0x1c) >> 1)) << 4;`
  `clut += (pixcel & 0x10) >> 1;`
  The scheduler then re-materialises each term per element without changing
  the instruction count. 0x12e3a0 (same function as the IV trick).
- **Both of the above were detours for 0x12e3a0 Injection_clut; what matched
  it (2026-12-10) is plain C in DWARF-local order.** Symptom: an unrolled
  loop with the right instructions and registers whose schedule is off by a
  slot (142-147 words), after a helper inline or split statements were used
  to stop a pointer IV. The per-element body is three statements with the
  store index FIRST: `pixcel = p_width * h + w; clut = W + ((X & 7) + T);
  pPixcel[pixcel] = pClut[clut] >> shift;`. With `pixcel` assigned before
  `clut` MWCC keeps `w + row` as a per-element add (no pointer IV, no
  `pix_set` inline needed) and strength-reduces `p_width * h` to the row
  offset by itself; with `clut` first it is 255 words. Check the statement
  order of the DWARF locals (pixcel is declared before clut) before reaching
  for an inline.
- **One `addu` with its operands swapped (`addu a2,t2,a2` vs `a2,a2,t2`) where
  one operand is a hoisted invariant shared with another expression, and no
  commuted spelling moves it:** spell the invariant differently at this use.
  `(h & 2) * 2 + (w & 0x10)` always gives temp-first; `((h & 2) << 1) +
  (w & 0x10)` gives invariant-first (retail), while the other use keeps
  `(h & 2) * 2`. Both spellings still share one hoisted register. 0x12e3a0.
- **A `Vu0CopyVectorSched` copy whose lq temporary and destination registers
  come out swapped** (retail temp v1/dest a1, draft temp a1/dest v1):
  replace it with a plain 128-bit assignment through source-first pointer
  locals, `const __int128 *sp = ...; __int128 *dp = ...; *dp = *sp;`, or
  declare the source pointer local before the destination pointer local at
  the call. 0x2485f0 -> 0 words.

### Sign-extends, masks, conversions

- A loop over an array that retail does NOT strength-reduce (`addu base,i`
  every pass, then `addiu sN,vN,OFF` kept for a later store) with an
  `sltiu i,N` bound check: the array is read and written through member
  inlines with `unsigned int` parameters (`flag_get(unsigned no)`,
  `flag_set(unsigned no) { if (no < 32) f[no] = 1; }`). The unsigned index
  conversion blocks strength reduction (area0d1_prog 0x3e0260).
- A loop that keeps a plain index counter beside the loop counter and
  shifts it every iteration (`sll v1,t0,6; addu a3,base,v1; ...; addiu
  t0,t0,1` in the latch) where every `vch++` form becomes a moving pointer:
  step the index through a block-local copy at the end of the body,
  `{ int n = vch; n++; vch = n; }`. The counter is then not seen as an
  induction variable and the copy coalesces back into one register
  (Loop_SE_Manager 0x22c070, 311 words to exact). `vch = start++` at the
  top of the body also blocks the reduction but puts the increment first.
- Many locals (even `this`) in 16-byte stack slots, stored and reloaded on
  every use, with no asm helper and no FPU code in the function
  (classVRAM::alloc 0x12f1d0): plain register pressure. Write natural C
  with the DWARF locals; MWCC spills the same variables once the logic and
  the inlines are right. `build/fable4/adiff.py BUILD.py SRC` (aligned by
  mnemonic) shows the structural gaps of such a first draft.
- A masked `unsigned char` parameter that retail masks again later
  (`andi v1,a2,0xff` twice) instead of keeping the first copy: the first
  use sits in an inline whose parameter is `unsigned int`.
- `bne v0,zero,+8; <slot>; move v0,v1` with no alignment nop after it (a
  value replaced by 1 when zero): a ternary written inside the call
  argument, `(w >> 6) == 0 ? 1 : (w >> 6)`. An `if (!x) x = 1;` gives the
  same branch plus an alignment nop.
- Last block of a loop body scheduled differently (a load placed first in
  ours, late in retail) with the body statements in the right order: the
  loop increments are part of that block, and their order in the `for`
  header decides it. `for (...; Pix_num--, pPh++, pTi++)` matched where
  `pPh++` as the last body statement left 24 words (classVRAM::alloc).
- Function with `asm volatile` VU0 helpers (weak mode after the first one),
  registers of a block's named locals rotated against retail
  (classSHADOW::shadowpanel_draw 0x3c5dd0, 130 -> 2 words): in weak mode
  named locals keep vregs in declaration order and are not copy-propagated,
  so (a) declare the block's locals in the order that gives retail's
  colours (later declared = coloured first), (b) a value retail keeps in the
  lowest register across two uses is a reused block temporary
  (`o = a * 16; p = base; q = p + o; o = b * 16; p += o;`), (c) a dead
  `move v0,zero` is a real `x = 0;` on some local: find which one by its
  other use (a helper's reference parameter that must not merge with a
  spilled variable needs that second definition), (d) two `andi` where
  retail has one, split by another statement's `lui`: mask in a separate
  statement after it (`t = (unsigned int)f; fvec = ...; t &= 0xff;
  c = t << 24;`), (e) asm operands that are modified but never stored back
  are block locals passed by reference; their declaration order sets the
  registers and their assignment order the load order.
  `build/fable4/dag.py BUILD.py LINE [pass]` prints the scheduler DAG
  (latency, critical path, successors) of the blocks on a source line.

- Two instructions swapped right before a hand-written asm loop (a `lui`
  hoisted above a spill reload, shadowpanel_draw 0x3c61a0, 2 -> 0 words): the
  post-allocation scheduler puts the `lui` first because it alone has a true
  edge into the asm (critical path 7 against 6). Retail had a block boundary
  between the loads and the asm: then the two reloads are urgent, cannot pair
  in one cycle, and the `lui` fills the second slot (`lw; lui; lw`). A `.set`
  directive as the first line of the asm string (`".set reorder\n\t"`, also
  `.set noat` / `.set nomacro`) makes that boundary and emits nothing.
  `.set noreorder` turns scheduling off for the rest of the function. C-level
  boundaries (labels, `do {} while (0)`, dead gotos) are merged away. In a
  multi-literal asm string a label must start its own literal (`"1:\n\t"`),
  and one literal has a length limit, so keep one instruction per literal.
  `build/fable4/steps.py BUILD.py LINE [pass]` prints the ready list per step.

- `andi vN,zero,0xffff` then `sb vN` = a chained assignment through a
  `unsigned short` into a byte: `b = s = 0;` (classBGM_TASK::task_init
  0x2f7ef0: `ComFlag = ComMode = ComVol = 0`).

- Two registers swapped between a value and a field derived from it
  inside an inline (`id` vs `(id>>4)&0xf`), with regalloc.py stuck: pass
  the derived value as the inline's parameter (`f((id >> 4) & 0xf)`)
  instead of computing it inside (classSAVEDATA::pl_change 0x2f2190). An
  inline that returns a mid-way default reads best as
  `ret = 1; if (b) ret = 0; else ret = (g == 1) ? ret : 2;`.

- A switch default body that reloads a constant (`li a0,1`) that the
  other cases reuse from an earlier register: label it `case 1: default:`
  (a dead case label folded into default). The compare chain does not
  change, but constant reuse stops (classCONFIGDATA::init 0x2f2930).

- An `unsigned char` parameter tested with an extra `andi v0,a1,0xff` before
  `bnez` (retail tests the saved register directly): write `if (!mode)`
  instead of `if (mode == 0)` (classSALVO_LIST::init 0x3edbf0).

- Retail builds a 64-bit OR operand with `daddiu rX,zero,N` (or `li` used as
  a 64-bit value) where you get a different constant load: assign the
  constant to an `unsigned int` local right before the use
  (`unsigned int frame_buffer_addr = 0x700;`, draw_tag_make 0x133960).

- Redundant `dsll32/dsra32` after `lh`, repeated loads, mul/mul/add instead of
  mula/madd, separate `mtc1 zero` per constant in one block = that block had
  inline asm (`asm_probe.py`).
- A field loaded twice across blocks (no cross-block CSE), redundant `andi`
  after `lhu`, a separate `mtc1 zero` for each `0.0f` store: in 3.0b38 a
  non-empty `__asm__ volatile(...)` anywhere in the function, even inside an
  inlined helper, turns off cross-block load CSE for the whole function.
  Plain (non-volatile) asm and empty asm do not. The per-block effects (andi
  after lhu, mtc1 zero per store, dsll32/dsra32) stay in the block that holds
  the asm. MWCC schedules the asm's instructions one by one and inserts the
  mtc1 hazard nop itself. [group3: a volatile mtc1+cvt.s.w helper took
  draw_tag_make 0x133960 from 4249 diff lines to 1126 at exact size; tests in
  `build/group3/ptest/t38,t43-t46.cpp`.] Test it with
  `asm_probe.py DIR --volatile` (probe with `__asm__ volatile("nop")` too) and
  `--toggle` (flip volatile on each existing asm in the draft, then all).
  The asm in such a "no-CSE block" is usually an int/float conversion: try
  `Vu0IntToFloat` / `Vu0FloatToInt` there first (group3: efc splash/blood
  family, core_move 0x14b090, floor_hit_ctrl 0x1bb360).
- Double sign-extend of an index = an inline taking `short` called with a
  `(short)` cast; one more inline level adds one more pair.
- **The sign-extend temp for a `short` local in an inline lands in v1 while
  the local itself is t0** (move_type01 0x267440, DeepSeek 2026-12-07): the
  helper took `int dir` and did `short dir_x = dir;`, so the int→short
  conversion was a separate temp (vreg 108, coloured early at #79, v1); the
  `short dir_x` (vreg 40) was coloured later at #145 and got t0. Change the
  inline parameter to `short dir` and cast the call argument to int
  (`cam_dist_get(this, (int)mpCam->mDir_x, ...)`). The conversion then happens
  at the inline boundary and its temp coalesces with the short local (both
  t0), diff 0. The cast expression can be any int form (`(int)x`, `x + 0`,
  `x | 0`, `x & 0xffff`); the parameter must be `short` for the coalescing.
  With an `int` parameter none of those call spellings help.
- An int call result stored in a `signed char` local, then sign-extended
  once for `!= 0` and again (`dsll32 v1,v0,24`) for the next compare =
  `signed char ret = f(); if ((signed char)ret) { if (ret == 1) ...`, with
  `f` returning int (group1: area104_prog 0x3892a0, `move` of the colosseum).
- `andi 0xff` on a byte loaded early = passed as an `unsigned char` parameter
  to an inline. `andi 0xff` after a call = callee returns int, caller casts.
  `if (p->mode != 0)` vs `if (p->mode)` vs `if (!p->mode)` change the extra andi.
- `(float)uchar` = MWCC's unsigned conversion (bltz/srl/or/add.s); no
  explicit `(unsigned int)` cast. `lw; blez` on a float = `*(int*)&f > 0`.
- `li` = int expression; `daddiu rX,zero,N` = char-typed return or local.
  `unsigned long long` constant is 128-bit (pcpyld). `x + 0x8000L` gives the
  long sequence. `ld` from an object = an `unsigned long long` field.
- `u8 >> 4` with `dsll32/dsrl32` = 4-bit bitfields; `lbu; dsll32 24; dsrl32 27` =
  `unsigned char lo:3, hi:5`.

**Operands of a commutative or/addu swapped, and no rewrite of the C expression fixes it** (Fable thread, screfc_after_image 0x2d8b40): move the operand without the call into a tiny static inline that takes the value as a parameter, e.g. `static inline u_long tex0_work(unsigned int fbp) { return (u_long)(fbp << 5) | 0x1b10000; }` and `... | calc_2n(256) << 26 | tex0_work(ofs + 56)`. shuffle.py tries this automatically (`inline_operand`).
- Fix when the swapped operand is a loop-invariant shifted local: inline the expression at its use, e.g. `((dmg_dir & 1) ^ 1) * 0x800`, instead of keeping a shifted local (group 3, weapon_blow_auto_set 0x1b7ba0).

**Loop-preheader induction inits in the wrong order** (fade_trans02 0x21d520, DeepSeek 2026-12-07): the strength-reduced inductions are created in order of first use in the body. Hoist the one that must come first into a temporary assigned at the loop top (`t = i * 14;` before the first `i * 160` use), then use the temporary where the expression was. Moving the whole store instead reschedules the body.

**Two constants or-ed in folded into one `ori`/`lui`, while retail has `or` then `ori`** (menu_trans 0x349000, DeepSeek 2026-12-07): cast the inner or, `(unsigned int)(x | 0x2000000) | 0xc00`, so MWCC keeps the two steps. This match also needed only the retail DWARF locals, reused the way retail reuses them (one variable holding a colour, then a mask).

**Two argument loads in the wrong order at an inline call (a full tie broken by source order)** (classSCR::entry 0x223ac0, DeepSeek 2026-12-07): pass the owning objects to the static inline instead of the loaded fields, and do the loads as the inline's first lines in retail's order (`float (*pLc)[4] = pMod->mpLc; SPHERE *pSph = pPartsW->pSphere;`).

**Loop latch: counter increment lands in the wrong temp, or a load is scheduled between** (print_move 0x217130, DeepSeek 2026-12-07): write the for loop as `if (i < n) { p = base; do { ... i++; p += size; } while (i < n); }` with an explicit row pointer, so `i++` comes before the pointer's addiu.

**Reusing a dead variable moves its register and its setup** (Colosseum_Ext_Cockpit 0x1fe3c0, DeepSeek 2026-12-07): when a loop's base pointers or accumulator land in the wrong registers or after the constants, use an already-dead local of the same function (cast as needed) as the base or accumulator. Repeating an assigned expression inside a later call argument (`x = 256 - (d = d + s) / 2; f(..., (256 - d / 2) << 4, ...)`) can create a constant temp before a load.

**Preheader setup (stack addresses, pointers) hoisted above a loop-entry test, so the beqz delay slot is filled** (ctrl29_hit_check 0x3d1bb0, DeepSeek 2026-12-07): write the list loop as `p = head; if (p) { setup; do { ... } while ((p = p->pNext) != 0); }`. The setup then sits after the branch, leaving the delay slot as nop. Source line positions matter here, so re-check after reformatting.

**Extra dsll32/dsra32 before a float convert, or stores through a cached pointer upsetting the schedule** (om02_set_ready_check 0x1b04a0, DeepSeek 2026-12-07): a plain `(float)x` cast instead of `Vu0IntToFloat(x)` drops the sign-extend; writing the stores through the full member path (`pOm->mOm_free[1]`) instead of a local alias (`pOf->mReady`) fixed the surrounding cosf/div schedule.

**Hundreds of words of register colouring in a big function** (Cms_DvdMain 0x27fd80, 282 words to 0, DeepSeek 2026-12-07): give every call-result site its own named local (pData0..pData5), turn an inlined retry helper into a macro that uses a named counter of the caller (so it leaves the temporary set), declare the long-lived locals last, and assign a pointer at its first use inside the condition (`&& (p = ..., x != *p)`). `x += (unsigned int)y` loads y first.

**An argument copy (dmove) scheduled too early around an inlined RAND step** (efc_set_pckt_gen_polygon_init_area 0x185e80, DeepSeek 2026-12-07): split the RAND macro into statements and read the argument into a fresh local between them (`r = (S << 1) + (S >> 31) + 1; s2 = pData->seq0; r ^= 0x873ca9e5; S = r;`), then pass s2 twice. The copy then follows the add chain as in retail.

**A sign-extend temp in the wrong register next to a short variable** (move_type01 0x267440, DeepSeek 2026-12-07): narrow the inline parameter to `short` and pass an explicit `(int)` cast at the call; the conversion temp then shares the short variable's register.

**An inline wrap helper swaps two FP registers (`f2`/`f3`) and no expression spelling changes it** (efc1000_pckt_fog_move 0x276d60, DeepSeek 2026-12-08): the helper was `static inline void wrap512(float *p) { float f = *p - (float)((int)(*p / 512.0f) << 9); *p = f; if (f < 0.0f) *p += 512.0f; }`. The FP allocator coloured the `512.0f` temp `f2` and the wrap value `f3` (retail the reverse). Turning the computation into a value **macro** and assigning through the function's existing `f` local, with the `if` at the call site — `f = pHead->m20 = WRAP512(pHead->m20); if (f < 0.0f) pHead->m20 += 512.0f;` — creates the value temp first and flips them to value `f2`, constant `f3`. The caller-side `if` is also what keeps the `lwc1` reload before `add.s`; the direct `p->x -= ...` form lets the compiler forward the store and shrinks the function. The DWARF line table (wrap on one line, `if` on the next) pointed at the macro + caller-`if` shape.

**Float constant and value swap f-registers around an inlined wrap** (efc1000_pckt_fog_move 0x276d60, DeepSeek 2026-12-08): replace the static inline with a macro and write the chained assignment in the caller, `f = p->m20 = WRAP512(p->m20); if (f < 0.0f) p->m20 += 512.0f;`.

**A vu0 copy helper colours the lq temp and the destination address the wrong way round** (around_wall_pos_get_main 0x2485f0, DeepSeek 2026-12-08): use a plain 128-bit copy through two pointer locals, source first: `const __int128 *sp = (const __int128 *)&SRC; __int128 *dp = (__int128 *)dst; *dp = *sp;`. This needed no new vu0.h helper.

**Masked compare and a flag colour the wrong way round** (Human_motion_set 0x250fd0, DeepSeek 2026-12-09): compute the masked values through a small inline (`mask_attr(x)`) into named locals between the other statements (`masked_attr = mask_attr(attr); no_reset = attr & 0x10; masked_now = mask_attr(now_attr);`), and read a member through a `volatile` cast into a local when its load must stay where it is.

**A pointer member reloaded or CSE'd in the wrong place** (classSCR::entry 0x223e30, 74 words to 0, DeepSeek 2026-12-09): read it once through a volatile-qualified pointer cast, `T *p = *(T *volatile *)&obj->mpMember;`. The load then stays exactly where it is written. Human_motion_set used the same idea.

**An extra local the retail DWARF does not list holds a saved-register rotation** (trans_freq_select 0x32a5f0, 19 -> 0, DeepSeek 2026-12-09): the draft's `unsigned char *pLang` was not in retail's local list. Remove it, keep `lang_get()` in the existing `int` and index `DAT_0046ea50[lang]` at each use; the pointer then becomes a late CSE temp and the s0/s1/s2 rotation falls out. An extra local is as wrong as a missing one.

**Rematerialised constant or a/a-reg temps swapped** (work_trans 0x3f7850, DeepSeek 2026-12-09): put the volatile read inside the initializer of the value that is rematerialised (`unsigned int col = ... *(volatile T*)&x ...;`). This stops the remat and flips the a0/a1 colouring.

**Twin functions:** when a function is a near copy of a registered one (efc_set_pckt_gen_polygon_init 0x18d140 vs 0x17ebc0), copy the registered body and change only the globals and the name.

**Pin an address calculation by repeating its assignment** (classMAP::init 0x2fd770, 5 words to 0, DeepSeek 2026-12-09): with the member stores in retail order MWCC still hoisted the 512/448 constants. Repeating `pMsd = DAT_00467700;` just before the store that needs it (`m18 = 0`) makes the second use CSE into one `addiu` at exactly the retail spot.

### Compares and branches

- **if/else join kept (`b L2; nop; L1: li s0,1; L2: b exit`) where ours
  threads `b L2` straight to the exit** (opus, CpCheckEE_IOPComEnd 0x148130,
  50 -> 0): compute the arm into a block-local (`int r; if (..) r = 0; else
  r = 1; ret = r;`). The copy sits in L2 while jumps are threaded and is
  coalesced away afterwards, so L2 survives as a bare `b exit`. Add `#pragma
  opt_rebuildconditionals off` or the r=0/r=1 diamond becomes `sltu`.
- **struct field base kept as its own `tbl+8` constant with a second mult**
  (opus, Cms_SysInit 0x281870): write the store through a byte pointer,
  `*((unsigned char *)&tbl[0].mId + cnt * sizeof(tbl[0])) = cnt;`; the
  `(int)&tbl[0].mId + ...` spelling also keeps the base but colours it late.
- **char argument masked again for a second compare** (Cms_SysInit):
  `if (media == 1) ... if ((int)media == 0)`; plain `media == 0` reuses the
  first `andi`.

- A two-way pick that retail writes as `blez v0,+8; li s0,B; li s0,A` (the
  first `li` in the delay slot) or as `movz`, where your `x = B; if (c) x = A;`
  or `if/else` gives a separate branch, is a ternary: `x = (diff > 0) ? A : B;`
  (em09_action_look 0x303480). For `movz`, test the value itself and not
  `== 0`: `limit = type ? 10 : 9;` matches, `type == 0 ? 9 : 10` does not
  (em09_damage_high 0x3001b0). Same after a call: `li sN,7; li v1,6; movz
  sN,v1,v0` is `x = call() ? 7 : 6;` (big10, emfa_move family).
- A bit-count loop with an extra `andi v0,a0,0xffff` at the top: write
  `for (bits = X; bits != 0; bits >>= 1)` with an `unsigned short bits`,
  not `while (bits)` (command_check 0x213d30, 22 words at once).
- `if (*p > wait)` that fills the `bnez` delay slot where retail leaves a
  `nop` (and adds a `nop` at the block end): swap the operands,
  `if (wait < *p)` (entry_new_salvo_name 0x2064f0).
- An empty retail branch to the function end from an if-chain arm:
  `else if (cond) { return; }` (classITEM_DISP::entry 0x205440).
- A parameter passed without `andi` to a `unsigned char` callee: declare that
  prototype parameter (or the inline's) as `int`; an in-place `negu` without
  a re-extend is an inline with an `int` parameter (`item_sub_abs`).

- Retail leaves conditional-branch delay slots empty (`nop`) where the draft
  fills them from the fall-through: no 3.0b38 flag or pass pragma reproduces
  it (`flag_sweep.py` on Rudis_search_all_disp 0x2042f0; `peephole off`
  leaves the slots alone but adds `andi`). It is a source construct: in
  key_search_all_disp, removing the `mId & 0x10` switch makes MWCC start
  filling. Try `asm_probe.py --volatile` too (asm volatile changes what MWCC
  may move across blocks).
  **Solved for Rudis (0x2042f0):** write the list walk as a `switch` whose
  `default:` advances and continues: `switch (k) { case ...: ...;
  default: { pList = pList->next; continue; } }`. A switch in the loop
  body stops MWCC filling the branch slots function-wide.
  **General rule (Emnpc_damage_result_check 0x24b590, 6 KB, 238 -> 0):**
  any `switch` that has an EMPTY case (`case K: break;`, the case label is
  the switch end) AND a `default:` turns off fall-through filling for the
  whole function. Look in retail for `li K; beq x,K,END; [li; beq ...]`
  guarding one statement, e.g. `if (id != 27 && id != 21) flag = 1;` written
  `switch (id) { case 21: case 27: break; default: flag = 1; break; }`.
  Tested in isolation: no default, or a non-empty case, keeps filling on. A
  switch whose default label is a separate block gets an 8-byte align `nop`
  that an `if` chain does not, so put the trigger on a switch whose default
  is fall-through code.
- `slti at` comes from `x > 5` / `x <= 3`; `slti v0` from `x >= 6` / `x < 4`
  (`cmp_const`). Same for `sltiu`. `x > -1` gives `slti at,x,0; bnez`;
  `x >= 0` gives `bltz`.
- Float: `c.le; bc1t skip` = `if (!(a <= b))`; `if (b < a)` gives c.lt+bc1f;
  `c.eq.s rate,zero` order: `if (!f)` or `float zero = 0.0f; if (rate != zero)`.
  Materialised bool (`li 1 / move 0 / xori`) = `x > y` on floats.
- `if (a == b) X else Y` emits X first; invert the test or swap arms
  (`if_swap`). movz vs movn with right registers: swap the arms.
- Ternary vs if: a ternary fills the `b` delay slot and leaves no join nop;
  an if/else leaves `b; nop`. Clamp `x = x < 0 ? 0 : x` vs `if (x < 0) x = 0`.
  ABS with `b L; neg.s` = ternary macro `((x) < 0 ? -(x) : (x))`.
- An extra `nop` before an 8-byte aligned block = a switch case label (or
  an inline's end). `default: case 0:` makes a label without a compare.
- Empty retail branches (`beq; b END`) = dead assignments to an unused local
  (`if (x) grav = 0.5f; else grav = 1.0f;`); MWCC keeps dead stores to named locals.
- Early `return 0`s that retail merges into one block: nest in
  `if (!(x < 0)) {...} return 0;`, use `break` in loops, or `else if` chains.
- Loop guard and preheader at the function END (entry `b G`, where G sits
  after the last block and holds the guard, the hoisted invariants and a `b`
  back to the bottom test; retail ~10 instructions bigger than the usual
  rotated loop). The real trigger (fable thread, thermography 0x2daeb0): the
  loop body assigns a loop-invariant value to something MWCC treats as a
  variable, either a call to an inline whose result is invariant
  (`uv_pair((w << 4) + 9)`, `z_zn(zmax, n)`) or a local holding an invariant
  expression that is read more than once (`float d = f - n;` read twice). Not
  triggers: an invariant expression written twice and merged by CSE, an inline
  with a constant argument, an inline that only returns a global, a single-use
  local, an assignment inside an expression `(d = f - n)`. Where the inline
  boundary sits also decides the ORDER and registers of the hoisted ops
  (statement order inside the inline does not): when the layout is right and
  only that order is off, move the inline boundary across sub-expressions one
  at a time (build/fable/2daeb0/exp_extra.py, ops.py). Also: `if (t <=
  a[j])` gives `slt at`, `if (a[j] >= t)` gives `slt a0`. A third trigger
  (category_trans 0x2f88d0): a block-local pointer that copies an invariant
  pointer through a cast and is read twice, `T *p = (T *)&pCmt->menu_id;`.

### Switch statements

- Default of a switch that leaves a void function jumps straight to the
  epilogue (`b end` right after the compares) but ours routes `return;`
  through a trampoline `b` placed after the cases: write `default: goto end;`
  with `end: ;` as the last statement (Pl_damage_result_check_sub 0x15a2d0).
- Also: build/group2/sbs.sh only disassembles the last candidate.elf; after
  vt.py (which restores the source) rebuild with score.sh before reading a diff.
- An extra `addi` before a switch's compare chain or jump table: write
  `switch (id - 80)` with every label shifted down by 80. Write compare-chain
  cases in ascending order (big10, Em_parameter_read 0x235860).

- Early `return p;` inside a big switch, where retail jumps straight to the
  shared `move v0,sN` before the epilogue (with `nop` delay slots, while ours puts
  `move v0,sN` in the delay slot): write `goto end;` with `end: return p;`
  after the switch. This took resource_set_core 0x138ca0 from 85% to 96%.

- Compare chains come out in REVERSE source case order: write cases ascending
  to get descending compares. Default jumped-to = `default:` last; default
  inline right after the compares = `default:` first.
- A jump table (`lui/addiu; jr`) needs `rodata` = the table address. Missing
  jump table: list every case label explicitly. `addiu v0,v0,-N; sltiu` =
  `switch (x - N)` with labels shifted down.
- One-case `switch (id)` for `em*_emc_preset_func`; `beq x,K,+12; b end` =
  single-case switch, not an if.
- Empty delay slots (`nop`) in a list-walking loop that flag_sweep cannot
  reproduce: write the loop body as a switch whose
  `default: { pList = pList->next; continue; }` advances the list (group2:
  Rudis_search_all_disp 0x2042f0).

### Calls, inlines, classes
- Retail reloads a table entry (`lw` again, base re-added) that ours CSEs,
  or adds index and base in the other order on the first use: route the
  first use through a tiny static inline taking the base pointer,
  `seq_top(mpEfd, seq_no)` returning `(T *)((int *)p + p->mSeq_ofs[seq])`
  (seq_pat_no_calc 0x1f9410, 1 -> 0 after 80 cast forms).
- Unfolded byte-table index adds (`addiu v1,k,1; addu v1,v1,sp; lbu 48(v1)`):
  read a flat `unsigned char[]` through `static inline unsigned char
  tbl_get(unsigned char *t, unsigned int n) { return t[n]; }` with
  `tbl_get(tbl, k + 1)` (area0f5_event_check 0x3fd7f0, 75 -> 55).
- Two identical loops that take different saved registers in retail
  only for the second copy, or locals absent from DWARF: the loop is a
  static inline with its own locals, called twice (set_parts_disp_control
  0x14df60, 42 -> 16).
- Use real class fields rather than `char *` casts: casts change scheduling
  and register choice. A v0/v1 swap that nothing else fixed went away with a
  block-local pointer plus a `goto` (big10, Em_parameter_read 0x235860).
- Cut-scene effect tables (`ctrlXX_move_main`, `switch (DAT_0053e30f)` on the
  cut with `if (DAT_0053e326 == frame)` blocks of `Set_single_package_effect`
  and `DAT_004e7490.quit`): convert the autodraft mechanically (regex over
  `build/autodraft/<addr>/*.cpp`, cases sorted ascending since the compare chain
  runs in reverse) into a real switch; build/group2/3894e0/gen.py and
  329170/gen.py are the generators. ctrl1b00 (4.3 KB) matched first try
  after `unsigned char` for the cut and `if ((p->pOm = malloc(...)) != 0)`.
- Text colour in config/menu screens is a language-dependent idiom:
  `#define FONT_COL(n) (Configdata.mLanguage != 1 ? ((((n)+1)&0xf)|0x80) : (((n)&0xf)|0x70))`;
  the mode getter is `m = Configdata.mLanguage; m = m == 2 ? 1 : m;` (m = 2 when
  mMess_type is set), returned as int and stored in an unsigned char (group2:
  0x2f88d0, 0x2fb440, 0x3ec7a0).
- Flag arrays: `#define FLAG_CHK(a,n) ((a)[(n)>>5] & (1<<((n)&0x1f)))`; Savedata
  counters are bitfields (`{num:31; flg:1}` Career, `{num:15; flg:1}` SALNUM).
- Full DWARF class layouts with the real member names:
  `python -B tools/emit_types.py ../SLES_529.50 --name classMESSAGE --out X.h`.
  Writing the draft against that layout got classMESSAGE::queue_move
  (0x217200, 4.4 KB) to 92% on the first build.
- Redundant double checks (`blez` on an int difference, then `dsll32/dsra32`
  and `blez` again) = the values are passed to an inline with `short`
  parameters that tests `w > 0 && h > 0` itself; the parameter order picks
  which one is computed first (window_disp in queue_move).

- Nested static inlines (inline calling inline, inline with a loop) need
  `#pragma inline_depth(8)` or they become jal.
  A search loop with `return pList;` inside and `return 0;` after it, once
  inlined, gives retail's `bne x,y,L; nop; sw; L: b end` (the inner if
  jumps to a separate `b`) plus an explicit `move sN,zero` on the
  not-found exit. A hand-inlined `goto found` version leaves one swapped
  `b` (classWORLD_UNIT_MAN::npc_move 0x288330). Passing `&pUnit->field`
  to an inline as an `int *` gives the early `addiu aN,sN,OFF` pointer.
- In a very large function a vu0.h inline helper can stop inlining and
  become a `jal` (group3: `sceVu0CopyMatrix` in ctrl01_move_main). Check
  retail for a real call before assuming the helper is wrong. If retail has
  it inlined, put `#pragma always_inline on` before the static inline that
  uses the helper and `#pragma always_inline reset` after the big function:
  that matched ctrl01_move_main (0x29c150, 13 KB) with the plain vu0.h
  helper, no macro form needed.
- `jalr` through vtable+12/+16 = 2nd/3rd virtual (vtables start at +8, slot n
  at 8+4n). Placement new + inlined ctors: declare `operator new(unsigned int,
  void*)` (defsym `__nw__FUiPv=0x226b20`) and real virtuals.
- Member calls need the mangled defsym (`frame_no_get__18classMOTION_SPLINEFUi`);
  free functions can be `extern "C"`. Grep earlier drafts for the mangling.
- Pointer-to-member tables: `void (C::*f[3])() = {&C::a,...}; (this->*f[i])();`
  with `data` pinned and defsym `__ptmf_scall=0x100390`; a null entry is `0`
  (`__ptmf_null=0x4b21d0`). Read the entries from retail .data (12/16-byte
  stride) to get the member names; siblings.py checks this.
- Second argument evaluated first in retail = that parameter is `int`, not
  `unsigned short`. Short return re-extended = declare callee returning int.
- Soft-double helpers: 0x12b880 fptodp, 0x12bcb8 dpadd, 0x12bd10 dpsub,
  0x12bd78 dpmul, 0x12c000 dpdiv, 0x12c438 dptofp. `double d = x; d = 1.0 / d;`
  keeps the constant after the conversion.
- `extern "C" float sqrtf(float);` gives `sqrt.s`; `x*x+y*y+z*z` gives
  mul/adda/madd. `mula A,B; madd A,C,D` = `A*B + C*D` in that order.

### Families and their idioms

**screfc / packet builders (pkt_ad chains):** `python build/fable/sym.py DIS LO HI [this-reg]` reads a disassembly range symbolically (64-bit register expressions through straight-line code) and prints each `pkt_ad(data, reg)`, call and branch, so the packet words can be written straight into C.

- PRNG at 0x4ec270: ONE assignment expression, `extern unsigned int
  DAT_004ec270;` + `#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) +
  (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)`. efc `_event` seed 0x4ec274,
  `_area` 0x4ec278.
- Story/flag bits (`srl; sll 2; addu; li 1; sllv; lw; and`): inline
  `FLAG_CHK(tbl, no) { unsigned int *p = &tbl[no >> 5]; return *p & (1 << (no & 31)); }`
  with the flag number in an int local computed first.
- SIN/COS table 0x4232f0: `static inline float SinF(int a) { return
  DAT_004232f0[a & 0xfff]; }` (CosF adds 0x400). Inline functions and macros
  allocate FPU registers differently: try both.
- efc packet step: inline `pckt_move` returning 0/1, `if (!pckt_move(base))
  return 0;`. Chained zero stores `a[0] = a[1] = a[2] = a[3] = 0.0f`; chains
  store in reverse.
- Templates that clone fast: camera `move_type*`, Torch/RoundEdge SE
  controllers, efc base/_event/_area triples, em/emf attack and state
  functions, om box wait/init, `*_main` PTMF dispatchers. Object joint loops:
  copy `src/wep_opt/26bf00_Wpdf_after_prog.cpp`.

### Layout and data

- gp-relative globals: `extern T name __attribute__((section(".sdata")));` +
  `gp 0x4b8a70`; sdata address = 0x4b8a70 + gp offset. GPREL16 overflow at link:
  mark tiny externs `section(".data")`. Off by exactly 640: shift that defsym by 0x280.
- Stack slots: first declared local in a block gets the highest address;
  depth-1 inline locals come before deeper ones; `__attribute__((aligned(16)))`
  for 16-aligned byte arrays; `= {0}` on an array gives the byte-memset loop.
- Struct assignment from a named global (`AXIS_TBL a = DAT_00428e40;`) vs an
  initializer list (which emits a second constant copy).

---

### Packet builders and stubborn operand order (fable thread, 2026-12-06)

- Outer loop as `do { } while (++i < N)` (opus4, classMODEL_SCR::tag_make
  0x222dd0, 6 words to 0 after four threads): retail keeps `p->mX[wb]` of an
  inner pointer loop in its own induction variable with init `off + p`
  (`off` = the outer index*4, itself an outer IV in a stack slot). With a
  `for (wb = 0; wb < 2; wb++)` outer loop MWCC never makes that derived IV
  (it adds `off` per iteration), and the `pTop[i].mX[wb]` workaround gives
  `p + off` (base first). With the outer loop as `wb = 0; do { ... } while
  (++wb < 2);` the plain `pParts->mX[wb_id]` spelling gives retail's IV and
  operand order, and the extra `pTop`/`i` locals (not in the DWARF) go away.
  Check the DWARF local list (`tools/dwarfregs.py`) before inventing locals.
- ~25 hoisted packet constants coloured one register off, one of them in a
  saved register, and a volatile register (a1) that retail keeps free of
  constants (fable, classMODEL::tag_make 0x1508c0, 263 words to 0): a named
  variable lives in that register across the loop, so the constants skip it.
  Read `dwarfregs.py` literally and check the DWARF *types* with
  `emit_types.py`. Here `pCt` (`MD_OBJ_CHUNK_TRANS *`, retail s3) is the
  9-qword packet pointer of the inner loop, not the group table pointer the
  draft used it for, `pMicro` is only the optional extra tag
  (`pMicro = (DMA_VIF *)pCt; pCt = (MD_OBJ_CHUNK_TRANS *)(pMicro + 1);`),
  and the parameter `pBuf` is reused in the parts loop
  (`pBuf = pParts_trans + 1;` right after the two pointer stores, then
  `pCall = (QWORD *)pBuf + 1`). Steps: pBuf reuse 263 -> 144 (constant block
  exact), `pCt = (cast)(pGroup_tag + 1)` BEFORE the pGroup_tag stores keeps
  the two from coalescing (retail's `move s0,s3` at the loop end, exact
  size), pCt as its own variable fixes the s2/s3 order (20), and the
  position of the pBuf assignment fixes the last 20. A variable whose DWARF
  register is v0 with several live ranges is only the stale original vreg.
- screfc packet functions: `python build/fable/sym.py DIS LO HI [this-reg]`
  (DIS from `build/big10/mkdis.py ADDR dis.txt`) prints every
  `pkt_ad(data, reg)`, call, loop head and branch symbolically. Data
  expressions come out in the operand order of the `or`s, which is the order
  to write them in C; `ZX32:x` means `(u_long)x << 32`. Header to copy:
  `build/fable/2c36f0/screfc_light_scattering_final.cpp` (pkt_open, pkt_ad,
  pkt_mark, pkt_rgba, pkt_uv, pkt_xyz, za_tbp, zbuf_to_z, SinF/CosF).
  pkt_mark is `if (pModule) pModule->mark[pModule->mark_pt++] =
  (int)(pCur - pModule->pBase) / 16;` with direct member reads.
- `or s0,a1,v0` vs `or s0,v0,a1` for `A | (B | C)` that no respelling fixes:
  MWCC puts the "heavier" operand first. Move the non-call operand into a
  static inline that takes or returns it (`tex0_work(fbp)`, `za_tbp()`).
- Retail computes `cond ? a : b` into a temp before the calls of the same
  statement: make the ternary its own inline
  (`inline unsigned int za_tbp() { return za_cache ? 0x700 : 0xf00; }`).
  Passing it as an inline parameter does not work (arguments go first).
- Retail computes a constant expression at run time (`sub.s` of two lui
  constants, `srl` of a `li`): MWCC folds inline literal arguments but not
  constants held in locals. Declare `float zmax = 16777215.0f; float zmin =
  1.0f;` inside the inline, in retail's load order; same in a body
  (`unsigned int dw = 512; dw >> 6`). An intermediate moving v0 -> v1 -> a0
  is a local inside an inline; `andi 0xff` first means an `unsigned char`
  inline parameter.
- Fast float-to-int (add 12582912.0f, store, reload as int): `union { float
  f; int i; } u; u.f = 12582912.0f + f; return u.i;` in a static inline.
  Sine table 0x53e840: `tbl[f2i(651.8986f * r) & 0xfff]`, cosine adds 1024.
- pkt_open reloading flg/nreg in every block with `b; nop` means the function
  uses an asm helper somewhere (an lq/sq copy); nothing to change in pkt_open.
- A pointer copied into a second s-register (`move s4,s0`) and used for one
  store: an inline that takes the object and makes its own local pointer
  (`OM03_FREE *pW = &pOm->mFree;`), om03_explode 0x1d9850. Passing the
  pointer as a parameter or a block-local copy gets merged.
- A call argument loaded in the delay slot of a null check (`beqz a0,skip;
  lw a3,OFF(s1)`) where the draft has a `nop`: read it into a block-local
  before the `if`: `{ int area_no = p->mArea; if (p->mShare) call(...,
  area_no, ...); }` (Human_task_move 0x254960, 6 words to 0).
- MWCC substitutes inline arguments lazily, so `pkt_mark(); pkt_ad(expr, 1);`
  in an inline computes `expr` after the mark's `if`. When retail computes it
  first, give the inline a local copy (`u_long d = data; pkt_mark();
  pkt_ad(d, reg);`); this also fixed a t0/a3 swap (screfc_procedural_mist).
- One variable per DWARF local: a loop with its own `for (unsigned int i =
  1; ...)` counter instead of the function-wide `i` took
  screfc_procedural_mist from 141 to 72 words, and a block-local `j` per loop
  saved 8 more.
- A debug printf string that retail places BEFORE a switch's jump table in
  .rodata has to be a file-scope `static const char[]`; a plain literal lands
  after the table (big10, classSCREFC::init_work 0x2e3240, `--rodata
  0x4a0750`).
- An s0/s1 swap that brute force cannot move can mean the source had two
  locals holding the same value, which MWCC merged into one shared temp;
  declare the second local (fable thread, screfc_procedural_mist 0x2c7060).
- big10 (sdt_extraction 0x227210):
  - A speculative argument load in a guard's delay slot, plus an index
    computed once for two stores, is an inlined helper whose arguments are
    evaluated before its own `if` (here se_kill).
  - A byte tested with `if (x)` and reused later gets an extra `andi 0xff`;
    `if (x != 0)` drops it.
  - A do-while whose early-outs land on the counter decrement: `goto next` to
    a label before `cnt--`, not `continue`.
  - The order of argument setup around a call can depend on a later
    parameter's declared type (`int` vs `signed char`).
- big10 (Em_control_code_cmd_prog 0x2376d0):
  - Retail loads into the variable's s-register but the draft loads into a
    temp: put the cast at the use, not at the read
    (`d0 = Emc_read(); flag |= (unsigned short)d0;`).
  - Retail reloads a spill at the top of the block but the draft reloads it
    right before the use: copy the variable into a block-local at the top
    (`short s6 = d6;`) or pass it through an inline's arguments.
- screfc family recipe (fable thread; lens_flare 0x2d1fd0 went from
  scaffold to 0 words in 4 builds):
  1. `tools/skeleton.py show ADDR` plus the DWARF local list give one
     statement per source line; `build/fable/sym.py dis.txt LO HI s0` prints
     every packet write as `pkt_ad(value, reg)`, so only the non-packet lines
     need reading.
  2. Reuse a matched family member's header (build/fable/2d1fd0/gen.py builds
     work.cpp from the mist header + lf_struct.h + body.cpp).
  3. pkt_mark trap: "mark then add" has two forms. Retail computing the data
     AFTER the pkt_mark block is plain `{ pkt_mark(); pkt_ad(data, reg); }`;
     computing it BEFORE needs the argument copied first (`u_long d = data;`).
     The wrong one shifts hundreds of words.
  4. `8192 - (int)(sw << 5)` swaps the two temps of `const - (unsigned << n)`;
     `(u_long)iv[2] << 32` from an int gives `lw`, from unsigned `lwu`; the
     `|` terms of a TEX0 value go in retail's call/load order.
  5. `(x * 3584) >> 9` shows up as `dsll32 r,r,9; dsra32 r,r,9` after a `*7`.
- Retail loads a call's constant arguments early, or uses another temp for
  index math shared around a call: wrap the call (and its result test) in a
  static inline taking the index and zofs as `int` parameters; the parameter
  copy changes the colouring. A member read twice through a hoisted pointer
  works the same way with an inline that takes the pointer as a parameter
  (big10, `Efc_rtp` in build/big10/1f4f40/final.cpp; entry06/0c/0d/0f).
- fable thread (screfc_directional_glow 0x2d5c30):
  - Retail computes a halved value once and reuses it (`srl a1,v0,6`, `srl
    v0,v0,5` from one half), while `(dw >> 1) >> 6` folds each use into one
    shift and changes register pressure: write the halving as `dw / 2` on an
    unsigned value (230 words to 35).
  - A byte field loaded early into a temp and added after an unsigned float
    conversion: `unsigned int amb = p->ambient; unsigned int lv = amb +
    (unsigned int)(...);` (not `p->ambient + ...` or `lv = p->ambient; lv +=`).
  - sceVu0FVECTOR members are 16-byte aligned inside the SCREFC work structs.
- Only the operand order of a float multiply by a literal is swapped
  (`mul.s` fs/ft exchanged) and reordering the source does nothing: give the
  literal a named local (`float fdw = 512.0f;`) and use it at every site
  (fable thread, screfc_light_glare 0x2d41b0).
- A static inline called from inside another static inline is emitted out
  of line (a short build with a `jal` where retail has the code inlined): put
  the inner body straight into each outer inline (big10,
  Em03_damage_set_com 0x34c440).
- Retail's `daddiu v1,zero,1` where the draft has `addiu`: the constant
  comes through a char-typed local or inline result; an inline returning
  `unsigned char` reproduces it (big10, em22_damage_set 0x355200).
- mot_set family: give classMOTION_SPLINE three virtuals (`v0`, `v1`, `set`)
  in the file's own header copy so the `set` call lands on vtable+16 (big10,
  em40_mot_set 0x33b920, em03_mot_set 0x34ef50).
- big10 (damage_guard family, em31 0x3a2d80 and siblings):
  - A return path that seems to return garbage: check what v0 holds there.
    If it is the `li 1` of a following compare, the source was `return 1;`.
  - Retail keeps invariant member addresses (`&pEm->pos`, `&pEm->dir_y`) in
    s-registers before a loop: access them as array members of a view struct
    (`float mPos[4]` at 0x90, `short mDir[3]` at 0xb0).
  - Overloaded callees: give each a distinct `extern "C"` name with its own
    defsym.
- fable thread (heat_haze 0x2cde50, gradation_fog 0x2c04c0, random_noise
  0x2c5580):
  - Loop variables in reversed registers that no expression reordering
    moves: values are coloured latest-created first, lowest free register
    first, so the last declared local gets the lowest register. A local
    initialised from a plain global load (`float n = DAT_004e4820;`) is
    copy-propagated away and comes back as a late CSE temp, as does a
    repeated sub-expression like `f - n`. Make them real variables: `float n =
    *(volatile float *)&DAT_004e4820;` (same load, no propagation) and a named
    `float d = f - n;`. Getter inlines and out-params do not work. Probe:
    build/fable/2cde50/probe.py.
  - `sceVu0FVECTOR v = { 0.0f, 0.0f, z, 1.0f };` with a non-constant element
    compiles to an lq/sq copy of a {0,0,0,1} .data template plus `swc1 z`;
    `v[2] = z;` after a constant initialiser keeps `&v[2]` in a saved
    register instead.
  - `sltiu at,v0,2; bnez at` wants `blend > 1`; `slti at,x,513` is `x <= 512`.
  - REGLIST vertex (ST + XYZ2 in one 16-byte slot): `u_long128` XYZ locals
    first, then separate stores `((float *)pCur)[0] = s; ((float *)pCur)[1] =
    t; ((u_long *)pCur)[1] = (u_long)p; pCur += 16;`.
  - Texture deltas as named int locals in the order du0, dv0, du1, dv1;
    `for (ty = -tv, dv = -1; ...)` with both declared before the loop picks
    which counter gets the lower saved register.
  - sym.py prints a saved register that once held a constant as that
    constant; when saved registers look permuted, grep every use in the
    retail listing before blaming the allocator.
- A loop counter and a one-off temp swap registers: pass the temp through an
  inline that copies its parameter into a named local (fable thread,
  screfc_focus 0x2c1870).
- A hoisted loop invariant like `(u_long)z << 32` in the wrong scratch
  register (a1 instead of v1) and a frame 16 bytes too big in a vertex loop
  writing s, t and an xyz word: drop the `u_long128 p0/p1` locals and the
  `pkt_stp(s, t, p)` call, write `((float *)pkt.pCur)[0] = s; ((float
  *)pkt.pCur)[1] = t; pkt_p(XYZ(...));` (fable thread, screfc_water
  0x2cef40). heat_haze needs the opposite shape, so try both whenever a
  vertex loop differs only in registers.
- big10 (em30 family, 0x3971e0 and siblings):
  - Function-pointer dispatchers need the table as a static local: build
    with `data` set to the table address, or `sdata` plus
    `-sdatathreshold=8` for a 2-entry table in .sdata.
  - Keep an incremented table pointer in a register like retail:
    `DAT->m0c = ++pApt;`.
  - Symbol parameter type does not match the body's class: take
    `classEMNPC_CORE *pCore` and cast to classEMNPC_EX inside.
- big10 (em30_think 0x394120, em2e family):
  - A `b +4` to the very next instruction right after a store in a switch
    case is a `return;` inside the `if`.
  - A switch on a byte with no default whose fall-out leaves a register unset
    means an uninitialised local.
  - finalize expects the mangled name even when `wb.resolve` gives a plain
    symbol: use `extern "C"` in build.py's header but not in final.cpp.
- small thread: when `wb.resolve` returns an unmangled symbol, set
  `function['symbol']` to the mangled DWARF name in build.py, or the link
  fails with "cannot find entry symbol".
- big10 (npc01, em05): if the only difference is two swapped words around a
  `jal`, move the statement across the call so the other one lands in the
  delay slot.
- big10 (more):
  - When retail re-sign-extends a Dir_get/Dir_ck result (dsll32/dsra32 16),
    declare the function as returning int and cast to (short) at the use.
  - `RAND() & 1 ? 2 : 4` gives the movz.
  - `if ((dist = f()) < K)` keeps the compare on f0, with the mov.s in the
    bc1f delay slot.
  - finalize wants the mangled name with the DWARF parameter class, for
    example classEMNPC_CORE rather than classWORK_CORE.
- **Kept (unfolded) pointer increments in retail** (`p++` / `p += 2` stay
  as addiu; under 3.0b38 every draft folds them into `sd x,K(base)`): the
  compiler build. 3.0b50 merges adjacent pointer steps only once, 3.0b38 folds
  to a fixpoint. Write ONE step per qword (`p++`), not `p += 2`. (An earlier
  note here blamed vu0.h helpers; that was wrong.)
- big10 (join blocks, RAND switches):
  - An unchained join block in retail (`b END; nop` after a switch or
    if-chain) comes from a `return;` written after that chain.
  - A one-case compare plus a default branch comes from
    `switch (RAND() & 0xf) { case 5: ...; default: ... }`.
  - A re-loaded sdata counter after a decrement comes from
    `DAT--; if (DAT == 0)`.
  - `if ((p = malloc(...)) != 0)` keeps the test on v0.

### Family-port hand fixes (tooling thread, 2026-12-06)

- `andi v0,v1,0x20; ori v0,v0,0x40; bne v0,...`: an always-true test the
  original author wrote by accident. `!(flags & 0x20 | 0x40)` parses as
  `(flags & 0x20) | 0x40`; write it that way and MWCC keeps the dead test
  [Set_stick_blood].
- A short loaded early into a callee-saved register (`lh s0,178(a0)` before
  the first call), with retail's stack frame 16 bytes bigger than yours:
  read it into an `int` local before the call. A `short` local adds a
  dsll32/dsra32 sign-extension [Pos_set].
- A clone with an extra loop or check the retail code lacks (the seed was a
  "re-" variant): delete it and read the call arguments again from retail
  (`malloc(12, 16)` and not the seed's `-10560`). `beq zero,+N; daddu
  v0,zero,zero` straight to the epilogue is `return 0;` and not `p = 0;`
  [classEM_SHARING_MAN::entry].
- `andi v1,a2,1; lbu; sll a1,v1,N; addiu v1,zero,~(1<<N); and; or v1,v1,a1`
  is a one-bit bitfield store (`unsigned char mBitN : 1;`, the first field is
  bit 0). Writing the mask by hand gives the same instructions with the
  registers swapped [classCHAIN::set_state].
- Two drafts that differ only in switch case values (area081/101/111
  check_sub): once one matches, build the others from it by changing the
  cases, and diff the retail listings to confirm nothing else changed.
- A cloned function-pointer table with the wrong entry count: `siblings.py`
  now re-reads it from the target's retail data (`fix_tables`, section 2). A
  gp-relative load 4 bytes off (`-0x73ec(gp)` vs `-0x73f0`) means the
  `.sdata` pin is off. fix_pins now shifts the pin from those loads too.

- **A few words off that no source shape fixes: try a per-function pass pragma.** em42_turn_check 0x38ed60 sat at 6 words in group2 and matched with `#pragma opt_dead_assignments off` before the function and `#pragma opt_dead_assignments reset` after (found by tools/pragma_sweep.py, about 20 builds a draft).

- **Loop with a top guard and a post-decrement test at both ends** (`move v0,s0; beq v0,zero,out; addiu s0,s0,-1` before the body and `move v0,s0; ...; addiu s0,s0,-1; bne v0,zero,top` after it): `if (n--) { do { ... } while (n--); }`. A plain `while (n--)` gives one test at the bottom with a jump into it (classADJ_OBJ::init 0x1720d0, 20 words -> exact).
- **Registry functions are not all `-opt full`.** About 1,700 are built at plain `-O3`. A draft that recomputes addresses per store and reloads members (no CSE, no LICM) may need plain -O3 plus `#pragma opt_loop_invariants off` (set_base_color 0x221630: 31 -> 8 words). flag_sweep.py shows it.

- **A DWARF local computed from a long expression: build it in steps.** centering 0x213bb0 kept `end` (DWARF local, v1) in another register until written `end = pEnd->mPos_x; end += (mPitch * ...) >> 3;` (12 words -> exact); one-expression and other split orders stayed 5-12 words. tools/dwarfregs.py lists the locals.
- **`if (!mode)` instead of `if (mode == 0)` on an unsigned char parameter** drops the `andi a1,a1,0xff` (complete_check 0x3ec190, 8 words -> exact).
- **Small autodraft drafts are faster rewritten than fixed.** Reading retail plus the DWARF locals and writing clean C matched data_get, weapon_equip_send, entry_clo, Se_call_broken, Motion_need_work_size in one or two builds each; take struct layouts from a matched function of the same class (grep src/ for the class).
- **A multiply whose operands retail evaluates in another order:** `num * 0x100 * ik` vs `ik * num * 0x100` (Motion_need_work_size 0x23c6c0, 9 words -> exact).

### Small spellings found while rewriting from kits (tooling, 2026-12-06)

- **Extra nop after `neg.s`, `bc1f +12` instead of `+8`** (em22_statue_ck):
  write the absolute value as a ternary, `d = (d < 0.0f) ? -d : d;`, not
  `if (d < 0.0f) d = -d;`.
- **`slt; xori 1; beq`** (the comparison kept as a 0/1 value, area010_tutrial3):
  `if ((a >= b) != 0 && ...)`; plain `a >= b` or `!(a < b)` branch directly.
- **Two `beq` tests of one value then a `b` to the default**, constants in the
  other order (em31_avoid_check): a `switch` with the cases listed in reverse,
  `case 10: case 6:`.
- **A float argument computed straight into `$f12`** (`div.s f12,f12,f20`,
  Calc_point_for_segment): assign it to the DWARF local first, `t /= u;
  call(..., t);`, instead of passing `t / u`.
- **`sra` instead of `srl` for a bit-array word index from an unsigned char**
  (om46_item_wait): `DAT[(unsigned int)c >> 5] |= 1 << (c & 0x1f);`.
- **Two local vectors at swapped stack slots**: declare them in the other
  order (Calc_point_for_segment: `tmp2` before `tmp1`).
- **A global's address kept in a register (`lui a1; addiu a1; sh v1,0(a1)`)
  where the draft stores through `lui at; sh v1,lo(at)`** (Load_SaveData):
  the global is a member of a larger struct. Take its address through the
  base symbol, `pPl = &DAT_004be200.slots[0];` (BACKUP_TABLE from
  pl_reset), not `&DAT_004be338`. `#pragma opt_propagation off` also keeps
  the register but breaks loop unrolling; use it only as a hint.
- **Repeated `a1` constants in a switch** (sub_task_exec_check): the cases
  just pass constants; MWCC reuses the compare constants already in
  registers (`a1 = 6` from `case 6` serves `case 1: exec(6)`). Write the
  plain calls.
- **A global loaded once in the switch dispatch (`lbu a1,...` in the first
  `beq` delay slot) and used by the first call of most cases, but reloaded
  after a call in another case** (Item_mess_queue): read it into a local
  before the `switch`, `lang = DAT_0055140f;`, and use the local only in
  the cases that use it before any call. Keep the plain global everywhere
  else.
- **`bc1f +12; nop; mov.s; nop` for a float max** (em22_guard_ck): keep
  `if (dist < dist2) dist = dist2;` and write the following add as its own
  statement, `dist += 50.0f; if (x < dist)`, not `x < dist + 50.0f`. A
  ternary max is worse here.
- **`andi v0,v0,0xff` after a call whose result is only tested**: declare
  the callee as returning `int` and cast at the call,
  `!(unsigned char)Dir_ck(...)`.
- **`andi v1,zero,0xffff` then a byte store of v1** (Cms_OpenStream): a
  chained clear through unsigned short members,
  `p->Flag = p->Mode = p->Vol = 0;` (Mode, Vol `unsigned short`).
- **Values loaded before a run of byte stores that could alias them**
  (salvo_paper_slide: `lb t4`/`lhu t3` read first, stored last): the
  stores are an inline helper and the values are its arguments,
  `paper_in(pPaper, mSalvo_cnt, mSalvo[mSalvo_cnt]);`.
- **`addu v1,s0,v1` (base first) for `&this->arr[i]`**: assign to a
  pointer local first, `pPaper = &mPaper[i]; if (!pPaper->m)`.
- **`bgtz L; nop; b end; nop; L: b end; li s,18`** (an empty fall-through arm before a
  store-in-delay-slot arm): the variable already holds the other value, and retail kept
  a redundant store that the optimizer emptied. Write both arms with the condition
  inverted: `if (Dir_ck(...) <= 0) step = 19; else step = 18;` after `step = 19;`
  (Em01_action_crouch_walk_around 0x1aee60).
- **Retail re-extends a short return (`dsll32/dsra32 a1,v0,16`) before passing it on**:
  store it in an `int` local first (`dir = Dir_get(...); Dir_move(&d, dir, 128);`).
  Passing the call directly skips the extension.
- **`bne c,zero,L; li a2,-1; lbu a2,...; L: sb a2`** (default in the delay slot,
  load on the fall-through): write the ternary with `== 0` first,
  `x = m53 == 0 ? pPl->m2 : -1;`. `m53 ? -1 : pPl->m2` and `!m53 ? ...` build a
  two-arm diamond 8 bytes longer (create_index_data 0x33d380). Same for a
  nested select: `(m1 == 0 ? ((m28 & 0x40000000) ? 7 : 5) : 0)`
  (Com_attack_halbert_low 0x1e3e80).
- **`dsll32 v0,s1,16; dsra32 v0,v0,16; bne v0,zero` on a `short` local the draft
  tests with a bare `bne s1`**: spell the test `if (flag == 0)`, not `if (!flag)`.
  The `== 0` compare re-extends the short and `!` does not (weapon_supply_main03
  0x37c390, `first_flag` and the loop index `i`).
- **Unrolled constant loop has every register one slot off, compare in a
  temp instead of `at`**: write the bound as `i <= N`, not `i < N + 1`.
  make_clut (0x2b9470) has three unrolled fill loops; with `i < 129`,
  `i < 119` and `i < 60` all three registers shifted (98 words), with
  `i <= 128`, `i <= 118`, `i <= 59` it matched (retail `sltiu at,a3,121`).
- **`slti v1` where retail has `slti at` on an if/else**: try the other
  spelling of the constant compare, e.g. `mKind > 2` instead of
  `mKind >= 3` (efc1b02_move 0x31ea20: 6 words to 4, the rest was the
  chained `= 1.0f` store order). For a chained assignment `a = b = x`
  retail stores b first, so write the chain in reverse of the store order
  (efc2000_add_set 0x38ca80, efc1b02_move).
- **Two copies of one scan inline; the first keeps the limit in a
  different saved register**: read the limit global twice into two locals
  (`lim = G; lim2 = G;`, compare with `lim2`, pass `lim` on). MWCC CSEs the
  load but colours the two live ranges apart (bgm_clear_sub 0x141b70,
  found by `shuffle.py` dup_local).

- **`jal 000bb8a8` in a kit**: the decoder prints the jump field, not the
  address. The callee is at `field << 2` (0x2ee2a0); kit defsyms already use
  the real address.

- **A value is spilled right at its definition (`sw v0,N(sp)`) and reloaded as `lhu v0,N(sp); daddu rX,v0,zero` inside a loop, and dwarfregs reports an "extra" draft local**: retail reuses one DWARF variable for two values, and the reload is a loop-invariant expression that LICM hoisted. Recompute the expression inside the loop into the DWARF variable, then reuse the same variable for the per-iteration value. Don't switch LICM off. MWCC allocates each live range on its own, so one variable can show up in a0, v1 and s7. fade_trans01 0x21dbf0 went from 285 words to exact with `prim_w = alpha * 632 / 128;` at the top of the loop and `prim_w = (unsigned int)(48.0f * sinf(...) + ...);` later. The 192(sp) slot is the hoisted `alpha * 632 / 128`.
- **Two `sinf` calls before a loop whose results nobody uses (constants `PI * -48 / 2048`, `PI * -512 / 2048`)**: write them as bare statements, `sinf(3.1415927f * -48.0f / 2048.0f);`. MWCC keeps calls to an external function even when the result is unused (fade_trans01).

- **Retail turns a flag into a bool before testing it (`andi a0,a0,1; sltu a0,zero,a0; beq a0,zero` or `sltu v0,zero,s2; xori v0,v0,1; beq v0,zero`) and the draft tests the flag directly**: write the conversion as a `?:`. Use `return ((mActive >> index) & 1) ? true : false;` in the bool inline, and `if (pause ? false : true)` for a `bool` parameter. `!pause`, `pause == false`, `(bool)`, `!= 0` and a bool local all fold the conversion away. `== true` adds a compare with 1. classCHAIN::move 0x3279e0 went from 242 words to exact on these two.

### GS packet builders under 3.0b50 (fable, shadowmap_init 0x3c36b0)

All of these need compiler 3.0b50; 3.0b38 folds them away. Full notes in
`build/fable/PATTERNS.md`.

- **`addu rX,rY,zero` (32-bit move) between the two tag-pointer stores**
  (`sw p,-27412(gp)` / `addu` / `sw p,-27408(gp)`): the source steps the
  pointer forward and back: `DAT_5c = p; p++; p--; DAT_60 = p; p++;`.
  3.0b50 merges adjacent steps only once, so `+16 -16` leaves a 32-bit copy.
  These seven moves are the only 32-bit register moves in the retail text.
- **`pcpyld rX,zero,rY` after a 64-bit constant** is just how 3.0b50 loads a
  64-bit constant with bit 63 set (`0xffffffff79007000UL`). Write the plain
  constant; it is not 128-bit arithmetic.
- **A global pointer reloaded for every use** (`lui at; lw t3,X(at); ld
  t3,32(t3)` twice with only packet stores between): declare the pointer as a
  member of a global struct (`struct GS { unsigned int pad[3]; u_long *p; };
  extern GS GSYS;` with GSYS at the address minus the member offset). A plain
  `extern u_long *X` is loaded once.
- **gif_close with and without the 0x8000 end flag**: one inline with an
  `eop` argument, `tag->I16[0] = nloop | (eop << 15)`. With `eop` 0 the
  `lhu; daddu self-move; ori` shrinks to `lhu; sh`.
- **Induction variable keeps the small step** (`addiu s5,s5,4` then
  `sll v1,s5,4; addiu 8`): write the scale as a shift, `((y * 4) << 4) + 8`,
  not `y * 4 * 16 + 8`.
- **Value computed where it is first used**: no named locals for sizes;
  repeat the expression at each use and let CSE share it.
- **`sw v0,GLOBAL` before the copy into the saved register**:
  `p = GLOBAL = malloc(...)`, not `p = malloc(...); GLOBAL = p;`.

- **Unrolled packet loop whose pointer steps come out as +32, +32, +16 (`addiu s1,s1,32` ... `addiu s1,s1,16`) where the draft gets one +80 per pass**: write `pPd++` after every qword. 3.0b50 merges the steps in pairs, so five qwords per pass give +32 +32 +16. `pPd += 2` or `pPd[1]` merges the whole pass. Keep the `for` loop, and the compiler unrolls it (draw_entry_stencil_after 0x151740, exact).

### GS packet builders, part 2 (fable, shadowplanner_draw 0x3bfd60)

- **Stack slots of a vu0.h helper's temporaries are in the wrong order.**
  Slots of spilled inline locals follow creation order, and locals of a
  depth-2 inline are created after every depth-1 one. If retail puts a
  helper's temps after later helpers' temps, the helper was called from
  inside another inline. Wrap it, e.g. `inline void set_matrix(QWORD *&p,
  float (*wc)[4], float (*ws)[4])` holding the tag words, both
  `Vu0CopyMatrixMoveW` calls and `dma_close(p)`.
- **Nested vu0.h helper comes out as a call (function too small).** Put
  `#pragma inline_depth(8)` at the top of the file. Define the wrapper before
  the function; declaring first and defining after gives garbage.
- **gif_close reloads the tag pointer / regs off by a few words.** Do not keep
  a `tag` local. Read `DAT_004b1f64->I32[1] >> 26 & 3` (flg) and `>> 28 & 0xf`
  (nreg) straight from the global, locals declared `nloop; flg; nreg`, and
  store `DAT_004b1f64->I16[0] = nloop | (eop << 15)`. This form matches in
  both shadowmap_init- and shadowplanner_draw-style callers; try it first.
- **Two shapes of the VIF open.** After a DMA tag the direct words are reused:
  `p--; DAT_60 = p; p++;`. Standalone: three zero words then
  `DAT_60 = p; p++;`.
- **DMA ref tag to model data:** `((u_long)pM->addr & 0xfffffff) << 32 |
  (pM->pParts->vnum << 2 | 0x30000000L)`; the `L` suffix decides the sign
  extension.
- **Index reloaded or scaled twice:** copy the global byte/short index to an
  `int id` local first, then `TABLE[id].m1` and `TABLE[id].m2`.
- **A long-lived pointer local into the work struct (`psm = &pWork->sm`)
  steals a saved register** (hundreds of words off). Use `pWork->field`
  directly.
- Any vu0.h helper in the function switches off loop rotation and makes
  globals reload, so do not "fix" those reloads with locals.

### GS packet builders, part 3 (fable, shadowmap_draw 0x3c1be0)

- **Right size but saved registers permuted (sN pairs swapped everywhere).**
  MWCC hands out s-registers in reverse declaration order of the
  function-scope locals: the local declared LAST gets the lowest register.
  Read retail's s0..s8 owners, declare the locals at the top, uninitialised,
  in reverse order (owner of s8 first, owner of s0 last), and assign the start
  values lower down in code order. shadowmap_draw went from 503 words to 10
  with only this. `shuffle.py --preset regalloc` finds the same thing through
  `decl_move`, so start it early.
- **Loop counters share s0/s1 with unrelated early locals.** Declare the
  counter inside each loop's own block (`{ unsigned int k; for (...) }`), not
  once at function scope.
- **`lq`/`sq` copy of a constant vector with other instructions between the
  two** is not a vu0.h copy helper (those keep lq and sq together); it is an
  initialised local, `sceVu0FVECTOR dir = {0.0f, -1.0f, 0.0f, 0.0f};`. Pin
  the image with `--data 0xADDR`.
- **`li v0,128; andi v0,v0,0xff; sb` where retail has `daddiu v0,zero,128;
  sb`** (and three `li sN,1` where retail has one `li` and two `move`): a
  non-volatile asm helper (Vu0CopyVectorSched) in the same block switches off
  constant folding and sharing. Find the plain C form of that copy.
- **Temporaries for constants come out in the opposite order around a value
  read from a global.** Mask at the read, `unsigned int tbp = G & 0x3ff;`,
  then store `tbp`.
- **Five `vnop` before `cfc2 $vi17` in a view-clip test.** Use
  `Vu0ViewClipFlag5` (vu0.h, added 2026-12-06 with saeid's OK);
  `Vu0ViewClipFlag` has four.
- A type switch whose two cases have the same body is written as two full
  cases; retail keeps both copies.
- Screen models are reached as `&SYS.scr[i]` with the count at `SYS.num`
  (struct at 0x4c45b0, array at +32, element 0x2220 bytes).
- big10 (form_bit_calc, img_move, get_eye_parts_no):
  - Read the DWARF local types first: an `unsigned char` result gives daddiu
    where `int` gives addiu.
  - An inner loop bound reloaded on every pass matched with a `volatile`
    member.
  - Write `w % 8 ? 1 : 0` rather than `w % 8 != 0`.
  - A float-to-unsigned-short conversion with `andi` after `mfc1` is
    `Vu0FloatToInt`.
- big10 (switch order, pragmas):
  - MWCC tests switch labels in reverse source order: reorder the case labels
    to fix the order of the compares.
  - A case that only breaks but keeps its own block in retail is
    `case 1: type = 0; break;`.
  - Make_Bitbltbuf_Tag (0x1e8650) needed `#pragma opt_propagation off` before
    the function and `#pragma opt_propagation reset` after it (a source
    pragma, like `inline_depth`; noted in its registry entry).
- **c_system.cpp (the 0x1e8xxx range) was compiled with opt_propagation off**
  (big10). Its functions need `#pragma opt_propagation off` before and
  `#pragma opt_propagation reset` after. Try that on any parked c_system near
  miss.
- big10 (quake, om06_move, Wp36_prog, cam_data_mapping):
  - A short timer re-sign-extended before `blez`/`mult` comes from
    `if ((t = mQuake_time) == 0)` with a `short t` local.
  - `*p = *p + x` rather than `+=` gives the `andi 0xffff` zero-extend.
  - Put the `default:` label first when retail lays the default block out
    first.
- **Retail re-sign-extends a char loop count (`dsll32`/`dsra32` by 24) before
  the for-loop guard, with an extra nop** (big10): wrap the loop in
  `if (count) { for ... }` instead of using an early return.
- **Retail keeps a value in v0/v1 across a call** (fable2, em22_damage_guard
  0x354770): the callee was in the same file, so IPA knows it does not clobber
  those registers. Do a same-file callee build (`register_function.py
  --callee SYM=ADDR`) instead of reshaping the C; it clears 20-30
  register-only words. Details in `build/fable2/PATTERNS.md`.
- **Retail has `slti at,REG,N` then `bne`, but your build puts the result in
  the value register (`slti v1,v1,N`)** (big10): write the compare as
  `x > N-1` instead of `x >= N`. This is the reverse of the `slti v1` tip
  above: the two spellings pick `at` or the value register.

### Big switch interpreters (emc_read_core, 0x22e890, 2026-12-06) (fable; full notes in `build/fable/PATTERNS.md`)

Went from 1624 differing words to 0. What moved it, in order of size:

- **One asm helper decides the whole function's code style.** Retail had no loop
  rotation, no cross-block load CSE, `idx+base` adds and 16-byte spill slots
  with store/reload on every use. That is the signature of a `vu0.h` asm
  helper somewhere in the function. Find the real site: look for an
  int-to-float that converts in one FPU register right before reads whose
  `(char)` index is sign-extended again (`dsll32/dsra32 0x18`) and whose
  pointer is loaded twice. Here it was `vec[0] = Vu0IntToFloat(RD())` in one
  case; the next two elements are plain casts. No optimisation pragma
  reproduces this (tried 17).
- **A caller-saved local sits in the argument register of the call it is
  passed to.** The switch value lived in `a1` for the whole dispatch because
  the default case calls `mpCmd_prog_adr(this, cmd)`: no `move` is emitted, so
  the argument is invisible in the call itself. Same for `d4`, which sits in
  `t1` because it is the sixth argument of another call. If a temp lands in an
  odd register (a1, t1), look for a call that could take it in that slot, and
  reuse that variable wherever retail uses that register.
- **Per-case stack slots mean block-local variables.** When two cases use
  their own `&ival/&fval` slots while the rest share one pair, declare
  `signed long ival; float fval;` inside those case blocks.
- **First assignment order of spilled/saved flags changes every register.**
  `resume_set_cancel = 1; end_status = 1; stop_flag = 1;` in another order
  flipped 150 to 950 words. Permute these triples (and the store they sit
  next to) per case.
- **Dead store plus register copy** (`or s3,..; sd s3,248(sp)` in a delay
  slot): `ival0 = expr; lv = ival0;` with a block-local `lv`, placed after
  all the reads. The scheduler hoists the pure ops, so their position in
  retail says nothing about source order; put them last and the temps colour
  right.
- **Read into a named variable when retail uses a saved register**
  (`d3 = RD(); read_adr_jump(this, d3);`), and pick the variable by its
  register, not by its meaning: the s-register to variable map is fixed for
  the whole function.
- `1u << n` instead of `1 << n` flips which side of `&` is evaluated first;
  taking the word through an existing pointer local
  (`p = &tbl[i >> 5]; *p & (1u << n)`) flips the operand order of the `and`.
- `x ? 0 : 1` vs `x == 0`, `if (a == 1 || a == 2)` vs a two-label switch,
  `a >= lo && a <= hi` vs `!(a < lo) && !(hi < a)` (`slt at` vs `slt v0`),
  and `cond ? 1 : 0` vs if/else all differ in this mode; try each.
- A thread-wake that stores through `this+idx` once is a pointer local
  (`p = &work[id]; p->a = 0; p->b = 0;`), not two indexed stores.
- An unsigned variable converted from float gives the long unsigned
  sequence; if retail has plain `cvt.w.s`, the variable is `int`.
- **Retail has an extra `andi 0xff` before an `and`** (small thread): on
  3.0b50, write `(unsigned char)(int)x & K`.

### fable2 (1-4 KB band: damage_set, mot_set, Com_damage, Com_attack; full notes in `build/fable2/PATTERNS.md`)

- damage_set family (em23/emf6/em30): em31_damage_set shape; the compare
  chain reuses constants from the case compares as call arguments
  (`daddu a1,v1,zero` for 13), which the plain source reproduces.
- `addiu v1,v0,45; lbu v0,45(v0); beqz; sb zero,0(v1)` then a call and an
  alignment nop: an inline taking the flag's address,
  `if (*pFlag) { *pFlag = 0; aux_control_end(&DAT_00523230); }`.
- `dsll32 a0,zero,16; dsra32 a0,a0,16; sh zero,30(v1); sb a0,29(v1)`:
  chained assignment through a short into a byte, `p->m1d = p->m1e = 0;`.
- mot_set family: `jal check; li s3,112` in the delay slot, `beqz v0,join`,
  then `b join; li s3,118` is `mot = 112; if (check()) mot = 118; break;`
  inside a nested switch whose default follows. A ternary gives movz.
- `li a0,8; beq v1,a0,L` where the other compare used v0: the default arm
  assigns the same constant to the variable (`default: mot = 8;`), and MWCC
  shares it with the case compare.
- Two flags split from one byte (`sra s3,a2,4` then `andi s2,a2,0xf`): the
  s-registers follow declaration order, the instruction order follows
  statement order; fix each separately (DWARF listed them the other way).

- Float abs written as a macro `((x) < 0.0f ? -(x) : (x))` matches where an
  inline function with `if (f < 0) f = -f;` leaves a stray alignment nop at
  the join (Com_damage_kiriage/kirimomi 0x1ca260, 0x1ca6b0).
- `li s0,64; movn s0,zero,x` is `x == 0 ? 64 : 0`; `x ? 0 : 64` gives the
  movz form with both constants loaded (Com_attack_equip_hand 0x1dee50).
- A bare `b <epilogue>` that skips the `move v0,sN` of the normal return is
  `return K;` where K is a case constant already sitting in v0 from the
  switch compare chain (Com_attack_equip_drop 0x1dddb0, `default: return 1;`).
- Stack locals are laid out in reverse declaration order: the last declared
  array gets the lowest offset (Com_damage_elephant_nose_hold 0x1bc060).
- Field access through `*(T *)((char *)p + N)` macros can get the address
  hoisted into a saved register (extra s-reg, bigger frame). Declaring the
  real struct field removes it (Emnpc_dead 0x24d0e0).
- A value loaded before an unrelated flag `|=` store, then stored after it,
  is an inline call argument (Emnpc_dead alpha_set).
- After `x = 1; if (x == 0) ... else ...` the compiler keeps both arms
  (stores through pCom are not forwarded), so write it literally.
- `b +4` (branch to the next instruction) with a live delay slot at the end
  of the last switch case: the source has one more case after it whose body
  was optimised away, e.g. `default: vib = 1; break;` when vib is already 1
  on that path (Com_attack_sitatuki 0x1e0790).
- PRNG seed loaded twice (`lw a0,seed ... lw v1,seed`) next to a
  `cvt.w.s fN,fN; mfc1` in the same block: the (int) cast is the vu0.h
  `Vu0FloatToInt` helper, which switches off load CSE in its block
  (Com_attack_rob 0x1dc8b0).
- A local that must sit in a higher s-register than the function parameter:
  declare it first and copy the parameter to a local declared after it
  (`int frame; classCHARACTER *pCom = pChr;`). Locals take s-registers from
  the top in declaration order, the raw parameter always comes first.
- Float constant order: `60.0f * (1.0f + tbl[i])` loads 1.0 first; with the
  table read wrapped in an inline (`sin_get(dir)`) 60.0 is loaded first.
- `lh v0,x; beqz v0; ... dsll32 t0,v0,16; dsra32` (re-extension of a tested
  short when passed on): an int local holds the value and the callee takes
  a short (`(cnt = p->m488) != 0` then pass cnt).
- Ternary vs if/else for a motion pick that is used after calls: `mot = c ? A : B`
  puts the result in a compiler temp (own s-reg, the variable itself stays in an
  a-reg elsewhere); `if (c) mot = A; else mot = B;` keeps one variable in one
  s-reg and still emits movz. Symptom: s0/s1 swapped between pCom and mot
  everywhere (Com_damage_female_gladiator_high 0x1c0200).
- movz with both constants: `c ? B : A` and `if (c != 0) mot = B; else mot = A;`
  give `li sN,B; li v0,A; movz sN,v0,c`; the `== 0` spelling gives movn.
- `li sN,K` before a compare chain where sN is also the motion variable: the
  source assigns `mot = K` inside the branches (if/else chain with empty-looking
  `beqz; b end` pairs); the compiler reuses the case constant and drops the
  redundant stores. Do not hoist `mot = K` before the switch
  (Com_attack_equip_exchange 0x1de340).
- Parameter needed in the middle of the s-registers (s7 pWep1, s6 ret, s5 mot,
  s4 mode, s3 pCom, s2.. the other pointers): declare `pCom = pChr` FIRST, then
  the pointer locals with initialisers, then ret/mot/mode. Other orders left
  pCom in s0.
- `andi 0xff` repeated before each compare of a motion number: the local is
  `int no = motion_no_get(...)` (callee returns unsigned char), not uchar.
- Many saved registers plus stack-spilled int flags (Emnpc_attack_result_check
  0x24a630): declare the locals WITHOUT initialisers in descending s-register
  order (s8 first), put the flags that live on the stack after them, and do the
  `x = 0` inits as statements in the order of the prologue's li/move/sw. A
  register reused by two pointers (first pHit, later pWep1) is two variables.
  `bnez v0; move sN,v0` after a call = `if ((chk = f()) == 0 && ...)`.
- `(p->attr & 1) ? 0 : (seq_get(mp, 0) & MASK)` with `lui 0x8000; pcpyld`:
  the mask is `0xffffffff80000000UL` (sign-extended 64-bit constant).
- build/fable2/bdis.py ADDR writes the candidate's disassembly to
  build/fable2/<addr>/bld.txt for a real diff when the mismatch list is noisy.
- fable2 emfa attack/walk family (2026-12-06):
  - Template sources: build/fable2/405470 (range_ck with float arg, attack_ready, attack_next inlines), 406960 (weapon id switch, uchar random helpers taking the range flag), 407cb0 (walk).
  - `li v0,T; li sN,M; sh v0,timer` = `mot = M; timer = T;` (the s-reg li sits between the constant and its store, so the s-reg assignment comes FIRST in source).
  - `andi aN,sM,0xff` then conditional `daddiu aN,zero,1` = a uchar inline that takes the flag and returns a changed copy (`if (rand) flag = 1; return flag;`).
  - `sltu v1,zero,a0; xori v1,v1,1; andi 0xff; or` = `end_check(0) | (unsigned char)!(timer != 0)`.
  - Delay slot of the 2nd of two nested tests holds `move sN,zero`: the `flag = 0` sits between the tests (`if (a) { flag = 0; if (b) {...} }`), not after both.
  - `lh v1,max; lh a0,life; (max/2) ; slt at,v0,a0` = `life > max / 2`; `life < max * 2 / 3` loads max first as well.
- fable2 em2e family (2026-12-06):
  - em2e_battle_* thinks need the same-file build with `static em2e_set_action` (copy from src/em2e/378020); hand-off helper `python -B build/fable2/fintu.py 0xADDR unit "note" MANGLED=0xCALLEE` writes the register_function FINALIZE.txt and dry-runs it. em2e_die / em2e_action_plead_life match with the plain build.
  - Local function-pointer table `EM2E_CK_FUNC ck_tbl[3] = {...}`: pin its init image with `"data": '0x473358'` in build.py and add the three targets as defsyms.
  - Compare chain order is the REVERSE of the source case order, also inside fallthrough groups (em2e_die motion switch: retail compares 122,124,123,153,... so the source lists ...,153,123,124,122).
  - An extra alignment nop after `b exit; <store>` at the end of an `if (...) { ...; return; }` block: write the rest as the `else` arm instead of returning.
  - `slti; beqz; li sN,70 (delay); li sN,69` with NO nop after = `if (x) mot = 69; else mot = 70;`; the `mot = 70; if (x) mot = 69;` spelling adds an alignment nop.
  - `bnez sN` right after a signed-char counting loop (no dsll32/dsra32 before the test): the counting inline returns int.
- fable2 Player moves (2026-12-06):
  - Register permutation where one s-reg is shared by an early local and a late one (Pl_move_stepwalk: d0 and the 2nd motion number): declare the LATE locals before the early one.
  - Argument computed in if/else arms straight into aN (`dsll32 a1,v0,16; b; dsra32 a1,a1,16` / `lh a1,..`): an `int` local assigned in if/else and an int parameter. A short local or a ternary adds a second sign extension through v0.
  - `b L; sw v0,20(s1)` where L is the shared break target holding a store: that store is after the switch, not in the else arm.
- fable2 Session 3 additions (pl10_move_leap .. em42_think):
  - A local that is `lbu`-loaded and compared with no `andi 0xff` is `unsigned int`, not `unsigned char`; declaring it first gives it s0 ahead of the this-pointer copy.
  - `beq x,N` with `li v0,A` in the delay slot then `li v0,B` is `(x != N) ? B : A`.
  - When the short "else" body sits at the end of the case (after the long block), flip the test so the long block is the `if` arm.
  - `sltiu at,v0,N` + `beqz at` skip is `if (f() < N)`; with `bnez at` skip it is `if (f() > N-1)`.
  - Arg registers with no setup before a `jal` mean the args are the function's own untouched parameters (or a constant still live from the switch compare chain, e.g. `li a2,1; beq v1,a2` then `f(pEm, 0, 1)`).
  - `bgez; b (li 0); blez; b (li 2); li 1` with no alignment nops is the nested ternary `r < 0 ? 0 : r > 0 ? 2 : 1` used inside an expression; an if/else chain adds nops.
  - `short Dir_get()` assigned to an `int dir` local gives the dsll32/dsra32 at the assignment; passing the call result straight to a short param gives no extension, so use the local where retail extends.
  - em wep-throw family: em00 (19bfb0), em01, em03 (34d070) share the spd_set / release-frame / end layout; em20 rock kick (19e300) shows the "turn a ground weapon into a thrown one" block.
- fable2 pl_common Pl_check_* family (Pl_check_run 0x168df0 and siblings):
  - All are chains of the same inlines: Pl_attack_ck(pPl, type) (switch on mId), Pl_search_ck, Pl_throw_ck, Pl_lockon_param_set(pPl, rno, m4cc >= 2, mode), Pl_crouch_ck (use the `int` version from Pl_wait_param_set), Pl_guard_ck, Pl_turn_ck, Pl_stepwalk_ck, Pl_lockon_ck, Pl_step_ck, plus Pl_fps_turn_ck and Pl_quickturn_ck (written in build/fable2/168df0). Copy them from build/fable2/16b420/Pl_check_wait.cpp.
  - `if ((flag = X_ck(pPl)) != 0) { if (flag == 1) A; else B; return 1; }` is the standard shape; `((flag - 1) << 24) + 0xNN00 + b0` when the sub-state goes into rno3.
  - An inline that calls another inline (Pl_crouch_turn_ck -> Pl_crouch_ck) needs `#pragma inline_depth(8)` at the top or the inner one becomes a jal to a local copy.
  - `slti at,x,2; bnez at` is `x <= 1`; `slti v0,x,2` is `x < 2`.
- fable2 Session 4 additions:
  - Inline byte clear loop with a null check on a stack array (`li v0,16; addiu v1,sp,N; beqz v1; sb zero; addiu v0,-1; addiu v1,1; bnez v0`) = `sceVu0FVECTOR v = {0.0f};` (array initializer), not a hand-written inline.
  - `unsigned char` locals living in their own 16-aligned stack slots and reloaded with `lbu` = address-taken locals (`unsigned char *p = &flag;` unused is enough).
  - A mid-loop `return k` that retail routes through the common `move v0,sN` exit instead of folding constants into v0 = `goto end;` to a label before the final `return k;`.
  - Loop index register priority follows how much each variable is used across the whole function: giving an earlier inner loop to `j` (`for (j = i; j < 3; j++)`) moved `j` to v0 and `i` to v1 in a later loop pair (get_sndatr_id).
  - `if ((p->node = get(...)) == 0)` (test the call result directly) vs assign then reload-and-test: the latter adds a reload of the stored field.
  - Switch default that must be a separate `b +4; li v0,-1` block = `default: return -1;` while the other cases `break` to a shared `return type;`.
  - A switch whose compare chain is in arbitrary order = cases written in the reverse of the compare order (compares are emitted last case first).
- fable2 Session 6 (Om_explode_move 0x1d8730, Om_explode_init 0x1d8df0):
  - Bit-field style update `and s0,s0,mask; or s0,s0,val` (in place) = two statements on a LOCAL value:
    `n = GET(flag); if (n != 0) { ...; n--; flag &= MASK, flag |= ((n & 3) << 18) | 1; }`.
    The one-expression form `flag = (flag & MASK) | val` gives `and v0,s0,v0; or s0,v0,v1`.
  - `sltiu at,v0,3; bnez at; nop; srl v0,v0,1` (value stays in v0) = `if (n > 2)`; `n >= 3` puts n in v1 and fills the slot.
  - Short args `li a1,3072` with no dsll32/dsra32 = the local is `short`, not int.
  - `rot_x = 64.0f * f[0]; div = 16 - ...; rot_x /= div; rot_y = 64.0f * f[1]; rot_y /= div;` (compound divide, statements in use order) gives the separate a2 register; casts + one-line divide do not.
  - A masked global read whose `andi` lands in the delay slot of a later branch with the load early (`lw v1; ...; beqz; andi v1,v1,0x1f`): the statement sits one line EARLIER than it looks (before the pointer rewind `pfWork -= n * 8`). Statement order changes temp numbering (sll v0 / lw v1).
  - (Om_explode_init 0x1d8df0) `and v0,flag,0x30000; beqz v0,out; srl v1,v0,16; beq 3..` = `if (flag & 0x30000) switch ((flag & 0x30000) >> 16) { case 0: case 1: case 2: break; case 3: ... }`.
  - Float abs compare with f1/f2 swapped in the second of two `&&` terms: use the macro `#define Fabs(x) ((x) < 0.0f ? -(x) : (x))`, not an inline. `Fabs(a) < Fabs(b)` evaluates b first.
  - Flag word edited through a stack int (`sw a0,344(sp); lw; and; sw; lw; or; sw; lwc1; swc1`) = block local `unsigned int f; f = WK; f &= M; f |= V; pf[4] = *(float *)&f;` (one block local per use gives descending slots).
  - Local `sceVu0FVECTOR v = {..}` initialiser lives in .data: set `"data": '0xADDR'` in build.py and drop the DAT defsym.
- big10 (float tests, branch bases):
  - An if/else with two empty bodies keeps the `c.eq`/`bc1t`/`b` skeleton.
  - `if (!f)` instead of `f == 0.0f` flips the `c.eq` operand order.
  - Writing abs as a ternary drops a nop.
  - When retail re-derives `a0+OFF` in each branch, put the stores in an
    inline helper that takes the base pointer.
- **Retail leaves every conditional delay slot as a nop where you fill it**
  (fable, free_arg_get_int 0x22d5c0; e.g. `li v1,2; beq; nop; li v1,1; beq;
  nop`): the function uses an asm-volatile vu0.h helper with operands
  (Vu0FloatToInt, Vu0IntToFloat, Vu0CopyVector, sceVu0CopyVector) in a block
  that ends in a return or break with no call after it, e.g.
  `case 2: return Vu0FloatToInt(fval);`. That switches off delay-slot filling
  for the whole function. Look for a float/int conversion or vector copy in
  such a block and write it with the helper. A helper in the entry block, in
  a block followed by a call, or in the last block does not trigger it, and
  `#pragma peephole off` does not reproduce it. If retail shows no helper
  instructions at all (Human_wait_lockon 0x255c10) the trigger is still
  unknown. Full notes in `build/fable/PATTERNS.md`.
- big10 (jump tables, flags, lui boundaries):
  - A switch with two jump tables: set `--rodata` to the lower table's
    address.
  - An extra `andi 0xff` on a callee's argument: declare that parameter `int`.
  - A u8 flag built as `v1=1` then cleared: write `f = 1; if (...) f = 0;`.
  - Globals near a lui boundary: recompute the address from the `lui` and
    the offset rather than trusting the symbol name.
- **Shared values one register off, size exact** (fable, Make_Clrstencil_Tag
  0x1e84c0). The allocator colours compiler CSE temps first (latest first
  occurrence first, lowest free register), then user locals in REVERSE
  declaration order; a 64-bit OR result is coloured after everything else,
  and v0 is unavailable to a value still live when the return value is
  formed. Fix: make every value written twice a user local, assigned inside
  the expression at its first use (`p->I64[1] = (frame_reg = 0x4c);`), reuse
  it later, and declare the locals in first-use order. Assigning them at the
  top of the function hoists the loads and is much worse. `regalloc.py` does
  not find this because it never introduces locals.
- big10 (classSCREFC::reduction 0x2d76b0):
  - A switch on an enum parameter that retail masks with `andi 0xff`: write
    `switch ((unsigned char)x)`. This also fixed the s-register order.
  - A value retail spills to the stack and reuses later: repeat the
    expression instead of making it a local.
- big10 (om52_pull, area062_prog and the 2026-12-06 batch):
  - A u8 compared with `> 3` gives `slti at` with unfilled delay slots;
    keep the field `unsigned char` and write the `> 3` test as is.
  - An unscheduled stage-set block with an extra `b`/`nop`: wrap the macro
    in a static inline that takes uchar parameters.
  - A loop entry that branches straight to the test, with no strength
    reduction of the loop: `#pragma opt_dead_code off` (reset after).
  - Fewer DWARF locals than registers in use: the code lives in a member
    inline with its own locals; move that part into an inline member function.
  - An extra `nop` after `mflo`: write `if/else` instead of a default
    assignment followed by an `if`.
  - `(*p)++; if (wait < *p)` order wrong: write the test as `*p > wait`.
- group 3 (Wp10_prog 0x26fc20 batch):
  - A table base that retail keeps in a register: index it through a local,
    `tbl_no = 1; p = &tbl[tbl_no];`, instead of `&tbl[1]`.
  - A mid-copy `addiu v0,v0,8` in a struct copy: read with `*p++`.
  - A `pcpyld` mask is just the literal `0x8000000000000000`.
  - Retail keeps an `and` of a call result that nothing uses: write
    `if (cond && (call() & mask)) { x = 0.0f; }` where `x` is overwritten
    right after (Wp0e_prog 0x2709b0, Wp12_prog 0x26f0d0).
  - A small switch tests its cases in the reverse of source order, with the
    zero test last (wpa8_prog_00 0x26d4f0, wp0b_prog_fall 0x2724d0).
  - S-registers that hold field addresses are pointer locals
    (`short *pTimer = &p->timer;`); their declaration order picks the
    register.
  - A strength-reduced loop whose induction registers are rotated wants its
    own loop variable.
  - An `ld` in the delay slot before a `||` test: the read is hoisted into a
    local before the condition.
- fable2 salvo WSET macro (Salvo_check_trg02 0x3b7ae0, trg70 0x3b31b0): a
  salvo open (`salvo_check_work_open(no, 0)`) followed by `beqz v0,X; nop; b X`
  or by a lone alignment nop before the next test is a MACRO, not an inline:
  `#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }` used with
  `((classCHARACTER *)0)` keeps the dead null test (branch kept when a
  `break` or join follows, a label nop when code follows). The same body as a
  `static inline` with a 0 argument folds away completely. This is the clean
  replacement for the post-call `asm("nop")` in the older salvo sources.
  - group 3 applied it to all 17 asm-in-C salvo functions (0x3b0fb0 to
    0x3b7a10): wrap each call in a block, cast the result to a three-word
    struct (`struct SALVO_WSET_WORK { int m0, m4; classCHARACTER *m8; };`),
    then `WSET(w_, PNULL)`. `build/group3/salvo_conv.py DIR...` does this
    mechanically: a call to `salvo_check_work_open*`/`FUN_003afb80`
    followed by one `asm("nop")`.
  - When the work pointer is tested afterwards, keep it:
    `w = OPEN(172, PNULL); WSET(w, PNULL) if (w && ...)`. When it is not,
    use the block form `SOPEN(no, PNULL)`
    (`#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }`).
  - The conversion changes only the source; flags, defsyms and gp stay the
    same, so it goes in by copying the clean file over the registered
    source and gating (finalize and register_function refuse an address
    that is already registered).
  - An inline that wraps the open (`damage_open`, `salvo_open_em`) loses the
    dead null test: expand it in place and use the macros, e.g.
    `w = open(50); WSET(w, PNULL) if (w) ...` (standard_damage_salvo_check
    0x3b8110) or `SOPEN(7, PNULL)` and `open(154, pEm); WSET(w, pEm)`
    (Salvo_check9a 0x3b2950, Salvo_check36 0x3b4620).
  - A tested open inside a switch case: `case 32: w = open(79); WSET(w, PNULL)
    if (w) return 3;` (Salvo_check07 0x3b7110).
  - Where the draft has `goto end;` after the open, `return;` keeps the
    branch layout (fashion_salvo_check_core 0x3b2d10).
  - `return 3` that retail places after the open block: invert the test so
    it wraps the open block, then `return 3;` after it (Salvo_check4d
    0x3b3bf0).
  - The salvo family's timer lead-in is `if (timer_check(pWork)) return 3;`.
  - A `beq v0,1` right after a call is `switch (ret = call())`.
  - An arm ending in `b end; <store>; nop` before the epilogue wants an
    explicit `return ret;` at the end of that arm.
  - Absolute addresses in an autodraft (`*(int *)0x55fd00`) must become
    extern symbols with `--defsym` to get retail's `lui; addiu` pair.
  - An edge trigger that retail evaluates twice: write the trigger
    expression out twice through a macro (`TRG`), not once into a local
    (Salvo_check_trga2 0x3b24b0).
  - `movz` operand order follows the ternary's arm order: `f() ? 163 : 162`
    and `f() ? 162 : 163` load the constants in different registers.
  - Grouping of a mixed condition: `a || (b && trg && c)`, with the trigger
    inside the `&&` group, gives retail's branch order.
  - Retail's `return -1.0f` paths keep a `nop` that our build fills: a
    switch with `default:` written first turns off delay-slot filling there
    (big10 hit_check_sub 0x1d74e0).
  - "No CSE" symptoms where retail converts with `mtc1`+`cvt.s.w` on one
    register: use the vu0.h `Vu0IntToFloat` helper for the conversion
    (group 3).
  - An fabs with `b join; neg.s`: write the ternary form
    `x < 0.0f ? -x : x` (group 3).
  - Retail compares the value it just stored instead of reloading the
    source: write the assignment inside the test, `if ((a = b) == -1)`
    (guard_material_get 0x1b7560 batch).
- group 3 (Efc entry family, 12 more asm-in-C rewrites): an alignment nop
  before the case-0 body of `switch (x) { case 0: ... }` comes from a missing
  empty default; add `default: break;`.
- big10 (target_search_sight family, hit_check, pl00/pl03 moves):
  - A member pointer that retail loads before a scratchpad store: read it
    into a local first.
  - A callee's return type matters: `Dir_get` returns short, so declare it
    that way or the extensions differ.
  - A flag-bit test with `lui`/`addiu` swapped: write it as
    `unsigned int *p = &tbl[no >> 5];` and test through `p`.
- big10 (img_move_04/06/07, om/oma explode and fall family):
  - In UV/XY packing macros write `(u << 4) + 8`, not `u * 16 + 8`.
  - If a plain `(int)` cast of a float drops retail's `andi 0xffff`, use the
    vu0.h `Vu0FloatToInt` helper for the conversion.
- big10 (efc05/12/18 effects, area111_main, profile_mode):
  - Two rand updates that MWCC merges into one: put one of them in an inline
    that returns `unsigned char`.
  - `daddiu` with no `andi` on a scene counter: the local is `short`.
  - A clamp of a count to 1..8 minus one: write `(n >= 8 ? 8 : n) - 1`.
  - Retail reloads a global byte after an unrelated global store (no alias
    in the C): read it again through `*(volatile T *)&G` (make_clut 0x2b9070,
    area0b0_prog 0x39bb60).
- Fable (saved-register order and the DWARF local list; full notes and the
  test lab in `build/fable/PATTERNS.md` and `build/fable/reglab`):
  - Measured order: each live range of a variable is coloured on its own.
    A variable's FIRST live range follows declaration order: the last
    declared local gets the lowest free s-register, then earlier locals,
    then the parameters (last parameter lowest). A LATER live range of a
    reused variable is coloured before all first ranges; among those, the
    one whose last use comes latest gets the lowest register. A value that
    retail keeps in a low register although it is declared early is a
    reused variable.
  - DWARF's register for a local is the register of its first live range.
  - In big functions the values that interfere with the most others get the
    lowest registers first, and short-lived shared constants are coloured
    last; declaration shuffling will not fix a shared constant that sits
    low in your build and high in retail.
  - Two locals set to constants in every arm of a switch: the one assigned
    last in the arms is coloured after the parameters (highest register).
  - **DWARF-register method** for big functions with swapped loop or
    switch registers (trans 0x3ec7a0, 75 -> 20 words on naming alone, then
    shuffle.py closed it):
    1. Treat the DWARF local list as the complete set of variables. Loop
       counters are DWARF locals too; a draft counter (`i`, `j`, `no`) that
       is not in the list is wrong.
    2. Dump each local's first-use register with
       `python -B tools/function_context.py ../SLES_529.50 --objdump <objdump> --address 0xADDR`
       (`subprograms[].local_variables[].location`; a stack offset means the
       variable is spilled).
    3. Assign roles until every local's first use lands in its DWARF
       register. A second loop may use the same locals in swapped roles.
    4. Only then run `shuffle.py`; with the wrong variable set it does not
       converge.
  - **Scheduling pull across block boundaries** (pl03_move_step 0x2ade10,
    not solved): MWCC schedules each block before register allocation and
    pulls a later independent `lui`/`li` into the load-use slot after a
    `lwc1` and into the `mtc1 -> cvt.s.w` slot, even across an asm-volatile
    vu0.h helper; the pulled-up constant then pushes the helper's int result
    to v1. No pragma, flag or compiler build changes it (flag_sweep, 506
    builds). The pull stops at a block boundary: a call or real branch, or a
    conditional whose body is removed as dead (`int dead; if (flag) dead = 1;`)
    because the scheduler ran before the branch was dropped. An empty
    `if (flag) {}` is removed too early. The join label stays 8-aligned, so a
    pad nop appears unless it already sits on an 8-byte address. Use: a
    constant load that sits too late in retail next to unfilled hazard nops
    points to a vanished conditional at an 8-aligned address.
  - **Zero add that retail keeps** (decompress 0x2a13c0, not solved): retail
    has `addiu v0,v0,0` between the two index terms of `s->len[t][i]` and
    `s->mtfa[pp+nn]` and never folds the array offset. A zero local folded
    only by the optimiser (`Int32 zz = 0; uc = ((UChar*)offset + zz)[nn];`)
    leaves `move v0,v0` instead (right count, wrong encoding). For `X + Y`
    with integer casts the addu operand order is the source order and the
    left side is evaluated first; retail's `sll idx; addiu base; addu
    v0,base,idx` was not produced by ~90 source forms. Natural `s->arr[i]`
    folds the member offset even at -O0; casts through `void*`/`UInt32` keep
    the base separate. Note: group 2's 18-word draft
    (`build/group2/2a13c0b/mtf-0-0.cpp`) contains two `asm("nop")`, so it is
    not clean C; Fable's best clean probe is `build/fable/2a13c0/t14_5.cpp`
    (15 words, len row still to rewrite).
  - A parameter and a pointer loaded from it (`pEm = pWork->mpEm`) in each
    other's saved register, all instructions right (Salvo_check05 0x3b7520,
    Salvo_check06 0x3b7370): pass the pointer BY VALUE into the helper inline
    instead of reloading it there, `timer_check(SALVO_CHECK_WORK *pWork,
    classEMNPC_CORE *pEm)` called as `timer_check(pWork, pEm)`. The by-value
    copy is the missing value of the two-pass rule; a by-value int or a
    wrapper does not do it. Did not move Salvo_check2e 0x3b4970.
  - **Lone nop before an 8-aligned join or epilogue** (69 of the 84 former
    asm-in-C functions; never add `asm("nop")` for it):
    1. Flags first. With bare `-O3` no compiler pads labels. With 3.0b50 and
       the default flags (`-opt full` after `-O3`) MWCC pads some labels to 8
       bytes itself; 53 sources matched as soon as the `asm("nop")` line was
       deleted and the default command used.
    2. Which label gets padded depends on the spelling. The epilogue label
       is padded when `return` statements jump to it; a result variable that
       falls into one `return result;` does not pad it
       (`if (p) return p->x; return 0;` fixed the seven motion_spline
       getters). The block after an early `return` is padded:
       `if (a) return -1; if (b) return 1; return 0;`, not
       `return -(b != 0)`. `beqz L; nop; b end; nop; (pad)` is a one-case
       `switch (x) { case 0: ...; break; }`, not `if (x != 0) return;`
       (Efc08, emf4_think_down, ctrl2d00_move_main, area*_prog guards).
    3. Try the three spellings (early returns, result variable with else-if,
       one-case switch) before anything else. Clear_mem 0x1d72c0 (nops
       between loop instructions) is the one exception so far.
    Existing entries move to the new flags with
    `register_function.py --replace` (same symbol and size, same byte check).
  - Two values commoned across inline helpers come out in swapped v0/v1
    until one helper reads the value into its own local first
    (`id = TBL[no]; return FLAG(a, (unsigned char)id);`).
  - Two s-registers swapped between a parameter and a pointer loaded from it
    (om00_move 0x1cc8f0: pOm and pJnt), with the draft re-loading
    `pJnt = pOm->mpJnt` before each call of a static inline helper: make the
    helper take the object (`om00_yure(classOM *pOm, float amp)`) and load
    the pointers as its own locals. The inlined locals are then coloured as
    separate webs after the parameter, which gives the retail order.
  - Retail has `b next; <store>; nop; next:` where the draft falls through
    (one word, `b` vs `nop`): the if has an else arm that re-assigns a known
    value inside an inline that returns it,
    `ret = 0; if (c) {...} else { ret = 0; } return ret;`. An empty `else {}`
    or an inverted empty if does not do it (om00_move).
  - **Two-pass rule** (move_type1f 0x25d380, 144 -> 0 words; model and
    probes in `build/fable/PATTERNS.md` and `build/fable/reglab`):
    - Symptom: right size, only the saved registers rotated between the
      parameters and one long-lived local (retail pPl s0, this s1, local s2;
      draft local s0, pPl s1, this s2). Declaration order and copies do not
      help.
    - Cause: the number of long-lived integer values (user locals, inline
      locals and by-value inline parameters that live across many
      temporaries), not the declaration order. With enough of them the
      parameters are skipped in the allocator's second walk and end up in
      the lowest registers.
    - Probe: add N dummy long-lived int locals (`int z = member + 1;` at the
      top, used once in a branch without calls). The N that gives retail's
      order is how many such values the draft is missing. The count must be
      exact: N-1 and N+1 both give the wrong order.
    - Fix: turn repeated blocks into one static inline that takes an int
      argument BY VALUE and modifies it inside (each expansion adds one
      value), e.g. move_type1f's three distance blocks became
      `cam_dist_move(pCc, short dir_x, float ...)`.
  - `x -= 1;` versus `x = x - 1;` on a short (classSTATUS::trans 0x2fdf00):
    same instructions at that line, but the live ranges split differently and
    saved registers in a loop far away rotate. When only saved registers
    differ, try both forms on every short `+=`/`-=` (shuffle.py does this,
    "compound x -= -> long").
  - A CSE'd member read in v0 and the user local in v1, retail the other way:
    retail's local is reused and already held an earlier call result
    (`flg = get_career(...); if (flg == 0 && ...)`). DWARF hint: the local's
    register is v0 although its obvious use is not a call result. Store the
    earlier directly-tested call result in that local first.
  - Saved registers rotated across a whole big function, every register
    holding the right kind of value, and declaration order (declorder.py,
    DWARF order) changes nothing (Fable, level_disp_trans 0x207490): the
    allocator colours locals in the order they FIRST APPEAR in the code, not
    the order they are declared. The original gave some locals a dead `= 0`
    initialiser at the declaration, so they appear first. Fix: DWARF order,
    plus `= 0` only on the locals whose retail register is "too early" for
    their first use (dead statements at the top of the body work too).
    Initialising every local gave 11 words; the right three gave 0. To pick
    them, sort the locals by retail register (dwarfregs.py) and compare with
    the first-use order of your draft. Source: build/fable/207490/final.cpp,
    full note in build/fable/PATTERNS.md.
  - Retail has an extra join after a switch (one more branch-to-end and
    label than your draft): put the switch in a static inline that returns
    the result, and call it from the function (group 3, Set_blood_neck
    0x2f4ab0 and Set_blood_neck2 0x2f3c00, `static inline unsigned int
    grp_attr(int group) { switch (group) { ... } }`). The inline's return
    point gives the switch its own end join.
  - Group 3's batch of 2026-12-06 (sources in build/group3/ADDR/):
    1. Retail truncates (andi/sll+sra) once at an if/else join instead of in
       each arm: assign both arms to an `unsigned int` temp and narrow it
       once after the join.
    2. Pointer arithmetic operand order steers addu operand order:
       `(unsigned char *)(p + 1) + (n << 6)` matched set_first_trans
       0x150fe0 where `(n << 6) + (unsigned char *)(p + 1)` and the folded
       `+ 0xb0` form did not.
    3. A counting loop whose result is tested: write it as a static inline
       returning int, and test it with an explicit `!= 0` at the call.
  - A value that overlaps 7 or more other call-crossing values is coloured
    LAST and gets the lowest saved register; with 6 or fewer it goes first
    and gets the highest (Fable, em00/em01/em03_die_chop00 0x199860,
    0x1a97a0, 0x34b0c0). Symptom: a pointer set before `if (A) {...}` and
    read again after it sits in s0 in your build while retail has it in
    the highest register and the parameter in s0. Fix: re-assign it with
    the same expression at the end of the conditional block
    (`pFlag = &pEm->m6e8;`). The store generates no code but splits the
    live range so each piece overlaps fewer than 7 values. By-value inline
    parameters, `q = p` copies, wrapper inlines, dead `= 0` initialisers and
    twopass.py dummies did not do it. Full note: build/fable/PATTERNS.md,
    sources build/fable/199860/final.cpp and siblings.
  - Two saved registers swapped for a local loaded from a global and a
    pointer read through it (`pPl = DAT_004e6e60; pEm = pPl->mpPartner;`),
    retail pPl s1 / pEm s0, every declaration order wrong (Fable,
    Salvo_check2e 0x3b4970): the plain global load is copy-propagated away
    and comes back as a late temp, coloured out of order. Fix: DWARF order
    plus a volatile read so the local stays a real variable:
    `pPl = *(PLAYER_WORK * volatile *)&DAT_004e6e60;` (13 -> 0 words).
    build/fable/volsweep.py ADDR SRC tries this on every `local = GLOBAL;`
    in a draft. Source: build/fable/3b4970/final.cpp.
  - A compare constant lands in an argument register (t0/t1/a3) right
    after a call instead of a temp: the same constant is also an argument
    of a later call whose prototype in your draft is one parameter short,
    so retail loads it once into that argument register. Check the callee's
    mangled name or DWARF parameters (Fable, pl_loser_demo 0x36cc20 and
    pl_winner_demo 0x36d220: aux_control_start takes a fifth `mode`).
  - `or` operands in the wrong order (retail `or v0,a,b`, yours `or v0,b,a`)
    that no source reordering fixes: pass both operands through a static
    inline that returns the or, e.g. `return (kind == 2) | flag;` (Fable,
    Salvo_check_trg08 0x3b6f70, build/fable/3b6f70/final.cpp).
  - Retail tests one register twice with opposite sense
    (`beqz rX,A; nop; bnez rX,B`) where yours gives `beqz A; b B`: MW does
    not fold a repeated operand of `||`/`&&`, so the source tested the same
    thing twice. `if (x == 0 || x == 0) { A } else { B }` gives
    `beqz x,A; bnez x,B` (Fable, camera_control_end_check 0x3aa9a0). Related
    shapes: `if (x && !x && ...)` gives `beqz x,out; bnez x,out` (core_move
    0x14b090); `while (c && ret == 0); if (!ret && ...)` gives
    `beqz ret,top; bnez ret,skip` (command_check 0x213d30). Tell-tale: the
    block right after the pair is the `beqz` target. Full note:
    build/fable/PATTERNS.md.
  - One short passed as two arguments (`f(no, 76, y, y, ...)`) and retail
    schedules the `move t0,a3` copy before `li a2,76`, yours after it: make
    the second argument a separate expression, `(short)y` or `y + 0`, or use
    two variables (`x = 256; y = 256; if (c) { x--; y--; }`). A plain `x = y;`
    copy before the call does not do it (Fable, trans_top 0x3fb290).
  - A walked `void *` (or other-typed) parameter leaves its argument
    register and the adds get merged (`+ 4 + n*20` folded into one): advance
    it with a cast lvalue, `(ANM_SEQUENCE *)pPtn += n;` (CodeWarrior accepts
    a cast as an lvalue). `pPtn = (unsigned char *)pPtn + n;` makes a new
    value in a new register; `(T *)pPtn += n` updates it in place and keeps
    each add separate in source order. When DWARF lists a local copy, a
    `unsigned char *p = (unsigned char *)pPtn; p += 8;` local gives the same
    code. Worth trying on parked data parsers (Fable, anm_data_set
    0x335970, build/fable/335970/final.cpp).
  - A store before a call (`p->field = 0; f(GLOBAL, ...)`) comes out before
    the argument setup with p in an argument register, while retail sets up
    the arguments first and puts the store in the `jal` delay slot. When the
    debug info lists a local you don't use (here `pPl`), read the global into
    it right before the store: `pPl = DAT_004e6e60; pFree->mCtrl = 0;
    if (aux_control_start(pPl, ...) < 0)`. Reading it after the store or at
    the top does not match. Take the parameter count from the mangled name
    too (Fable, em09_emc_preset_func 0x301790).
  - "First non-null of two members", retail `beqz s0,L1; b ok; L1: lw s0;
    beqz s0,fail; b ok`: test the member, then assign it in the arm,
    `if (p->a) { x = p->a; } else if (p->b) { x = p->b; } else { return 0; }`.
    Assignment-in-condition, `||` chains and pointer-returning inlines give
    `bnez` or stray `li v0,1` (Fable, Pl_attack_ck_cmd_sitatuki 0x15df60).
  - A store just before a switch lands one or two registers higher than
    expected (`li a0,1; sb a0` instead of v0) and the first compare constant
    is loaded before the switch value: the switch has `case K:` labels that
    fall into `default:`. MW emits no compare for them, but the constants
    still change colouring and scheduling. Write `case 1: default:` (one
    label per skipped register, small K for unhandled enum values);
    `case 0: case 1: default:` adds real compares. The label only vanishes
    when the default arm is written FIRST in the switch, so its block sits
    right after the compare chain: the compare is emitted and deleted late,
    after colouring. Anywhere else the label keeps a real beq and the
    function grows (Fable, config_reset 0x2f26d0).
  - Float truncated to int and back (`cvt.w.s; mfc1; mtc1; cvt.s.w`) with
    the divisor constant loaded AFTER the conversion: wrap only the int-to-
    float side, `Vu0IntToFloat((int)f) / 64.0f`. Using Vu0FloatToInt too
    schedules the constant too early (big10, em06_action_step).
  - A later loop over a list reusing a loop counter colours wrong: give the
    loop its own block scope with a fresh `i` (`{ int i; for (...) }`)
    (big10, classLIGHT::move, third list loop).
  - A pointer walk folded into one `addiu p,p,8`: write `p++; p++;` instead
    of `p += 2` to keep the steps separate as retail does (small,
    data_divide_set 0x22c890).
  - A language/flag pick written as a conditional operator,
    `DAT_0055140f == 0 ? DAT_00551404 : 0`, matched where the get_lang-style
    inline did not (Fable, classCONFIG::ope_data_load 0x2fb060).
  - A message-colour ternary that comes out as a full if/else with an
    argument load in the beq delay slot: the message call sat in an inline
    wrapper that computes the colour inside it (Fable,
    classCREDIT_TASK::work_move00 0x3f7c70).
  - unsigned char to float: write `(float)mTimer`, not
    `(float)(unsigned int)mTimer`. The extra cast merges the raw load and
    the narrowed copy used by a compare into one register (Fable,
    classEFC23::efc2300_cut_polyline 0x3f0280).
  - Retail `li v0,1; movz v0,zero,cond` where yours gives `sltu`: the 1 and
    0 are enum constants (`c ? DIR_R : DIR_L`); MW folds the compare to
    sltu only for integer literals (Fable, Emc_env_com_turn_spd_set
    0x28e7e0).
  - A random step next to other temps gets retail's registers when written
    as a static inline function instead of the bare macro (same function).
  - Empty delay slots across a whole function plus a loop that is not
    rotated: a vu0.h helper belongs in it (asm volatile switches off the
    scheduler's filling). `cvt.w.s fN,fN; mfc1` in one register is
    Vu0FloatToInt; `lbu; andi 0xff; mtc1; cvt.s.w` in one register is
    Vu0IntToFloat (fable2, details in build/fable2/PATTERNS.md).
  - big10's batch of 2026-12-06:
    1. Retail's memberwise copy loops for a struct with array members come
       from a plain struct assignment, `a = b;`.
    2. One byte of a u32 inside a union: add `u8 mRno_b[4]` to the union and
       index it. An anonymous struct does not compile and a cast macro keeps
       the address live.
    3. A 64-bit mask like `& 0x100000000` reuses a switch case constant's
       register (`dsll32 t0,t0,0`): if the shifted register holds case value
       1, the mask is `1 << 32`.
    4. Retail keeps an inline's argument in its own s-register: pass the
       member expression, `inl(p, p->mpHandle)`, not a named local.
  - Fable, classSALVO_CHECK::send_salvo 0x3afe40 (full note in
    build/fable/PATTERNS.md):
    1. A loop whose entry guard uses the count loaded earlier while only the
       loop bottom reloads it: keep the count in a short local and refresh
       it inside the body (`num = *pNum;` as the last statement).
    2. A doubled `dsll32/dsra32 16` before the `bgez` of `if (inl() < 0)`:
       the inline returns `int`, not `short`.
    3. `addu rX,index,this` order (index first) for a short array element:
       write byte arithmetic, `(short *)((char *)arr + i * 2)`; `&arr[i]`
       and `arr + i` give the other order.
  - An odd `li v0,1` inside a loop over group members is a found flag set
    per member and returned at the end (`ck_flag = 1;` ... `return ck_flag;`)
    (big10, manage_flag_check).
  - A pure register swap of globals loaded for if-conditions (retail puts
    the first-loaded value in a0 and the other in v1, yours the reverse) that
    no source shape moves: wrap the function in `#pragma opt_propagation off`
    / `#pragma opt_propagation reset` (Fable, group 2's draft of
    classRESULT_TASK::minigame_hiscore_check 0x3daec0, unchanged otherwise).
    Run tools/pragma_sweep.py on similar parks.
  - A pointer walk that folds more steps than retail: check the pointee type
    in the debug info and step by that size. pBuf was `QWORD *`, so it needs
    `pBuf++` after every QWORD, not one step per 32-byte struct (Fable,
    classSCR_BLOOD::make_chank_tag 0x3841c0).
  - big10's second batch of 2026-12-06:
    1. MW tests switch cases in reverse source order: a case retail tests
       first goes last in the source.
    2. A bare float test `if (f)` gives `c.eq.s f14,f12`; `!= 0.0f` swaps
       the compare operands.
    3. `if (x >= 13 || x < 8) return;` gives the `slti 13` / `slti 8` range
       shape.
    4. pl_item_lv without the andi: use area040's bool-main form and declare
       the item_add/item_sub level parameter as int.
  - Some levers only work together: classHEAP::malloc 0x12c6c0 needed (1)
    the first read of the block before the guard, (2) locals in DWARF order
    and (3) one assignment moved ahead of the pointer load. DWARF order alone
    made it worse until the other two were in, so retry a lever that made
    things worse after combining it with others (Fable).
  - fable2: a float sum of an inline rand and a helper result needs both
    values in locals first (`r = rnd(); h = helper(); x = r + h;`).
  - fable2: `move vN,sM; lq; sq` with a saved register that is never set is
    Vu0CopyVectorMove.
  - big10's third batch:
    1. `case 193: default:` in a nested switch leaves a stray `li v0,193`
       before the default body.
    2. A byte-clear inline with an unsigned size (`int i; i < size`) gives
       the `sltiu 504/512` unrolled loop plus a remainder loop.
    3. `#pragma opt_rotateloops off` turns a guarded loop into `b test`.
  - Give each DWARF local the role its register implies: a saved register
    (s4) is the long-lived outer counter, a temp register (v0/v1/a0) is a
    cached value or a short loop. A value loaded once and reused as a call
    argument is a local holding it (`gitr = pRse->mId;`); two counters that
    move together are one local. `for (cnt0 = 0, cnt2 = 0; ...)` orders the
    `move s4,zero; move s3,zero` (Fable, classSNDSYS::route_se_set
    0x22c770).
  - Fable, classEM_CONTROLLER::sitatuki_enable_check 0x233830:
    1. A load that should sit in the switch's delay slot: add the missing
       DWARF local and assign it right after the early return.
    2. An empty `b end; nop` case block is a case that re-assigns the
       default value (`case K: ret = 0; break;`).
  - A small function whose only diff is the temp register and delay slot of
    a constant argument in a call to its immediate neighbour is a same-file
    (IPA) build, not a source problem: put a static copy of the callee in
    the source and register with `register_function.py --callee
    SYM=ADDR` (Fable, area206_prog 0x40c170 with area206_chain_gravity_add).
    The same-file effect also shows as v0/v1 temp choices and delay-slot
    filling before a direct call, not only as a caller-saved register read
    after a jal: any register-only park whose callee is registered and sits
    lower in the same file deserves one same-file (`--callee`) build
    (Fable, Em2e_damage_com_damage 0x370c60; build/fable/PATTERNS.md).
  - big10's fourth batch:
    1. A position snap through GPRs matches with the nested
       Vu0IntToFloat(Vu0FloatToInt(x)) written in place, not in a static
       inline.
    2. MW evaluates the right operand of a compare first, so retail's
       |y|-then-|x| order is `ABS(x) > ABS(y)`.
    3. A short negation with no re-sign-extend before the `negu` is
       `d *= -1`.
    4. A mul.s operand swap on a dot-product local goes away when the
       InnerProduct call is written inline in the expression.
  - Four literal nops around a short spin loop are the compiler padding
    `volatile int m0; while (m0 == 0) {}`; no inline asm needed (small,
    main_loop 0x1e9eb0).
  - A draft that needs locals the DWARF info does not list is hiding an
    inlined function: move that block into an inline with its own locals
    and swapped saved registers fall into place (Fable, classCONFIG::main
    0x2fb440).
  - Three register-colouring fixes (Fable, classOMAKE_TASK::move_main_top
    0x3fb6e0):
    1. A signed local loaded from an unsigned global is coloured later
       than an unsigned one.
    2. A DWARF-named variable may hold only one of the values that share
       its register; give the other value its own local.
    3. A bit test that comes out mask-first should index a struct member
       array or go through a pointer local.
  - On a tiny "scheduling-only" park, read every differing branch offset
    first: a 2-word li/lbu order diff can hide a call in the wrong case arm
    (Fable, area0c9_init 0x3de450).
  - Placement new with real virtual classes works with
    `__vt__NNname=addr` defsyms. Declare the virtual before the data
    members, or MW puts the vptr after them (big10, Motion_class_set).
  - Old parks that still pin the 3.0-011126 compiler, or use hand-rotated
    `if (c) do {} while (c)` loops, should be rewritten as plain for-loops
    and rebuilt with 3.0b50 (Fable, classPAUSE_MENU::init 0x34a900).
  - Member reloads plus an unrotated simple loop plus one
    `mtc1`/`cvt.s.w` means Vu0IntToFloat is in there (Fable, om54_explode
    0x3f0b10).
  - Screening rule: a park whose notes say "reloads members", "no CSE",
    "not strength-reduced", "loop not rotated" or "needs volatile/pragma",
    and that contains an int/float conversion, is a Vu0IntToFloat or
    Vu0FloatToInt candidate (Fable, density_away_area_get 0x1d1b00).
  - An increment in a branch delay slot runs on both paths, so write it
    before the test (Fable, battle_manage_prev 0x1d40e0).
  - Two operand-order fixes (Fable, set_local_matrix 0x223780; details in
    build/fable/PATTERNS.md):
    1. Direct array access gives an index-first `addu`.
    2. A by-value inline, or a local for the flag byte, gives
       `and flag,mask`.
  - Three more from fable2 (details in build/fable2/PATTERNS.md):
    1. Explicit empty `case N: break;` labels produce jump-table fillers.
    2. An inline setter gives reversed loads.
    3. An int local copy of a global swaps the compare registers.
  - A park that only matches with `opt_rotateloops` or
    `opt_strength_reduction` off and has a float/int cast wants the vu0.h
    conversion helper instead of the pragmas (Fable, result_img_move
    0x3db6c0).
  - When retail shows `andi` after `lhu`/`lbu`, redundant sign-extends and
    reloads within one block, look for a Vu0IntToFloat or Vu0FloatToInt
    conversion in that block: the helper's asm volatile blocks CSE there
    (big10, efc1d00_move 0x330fb0).
  - Uncollapsed jump chains on null tests come from a tiny inline,
    `if (p != 0) return 1; return 0;` (big10, com_task_dst_set 0x234070).
  - Two more from big10 (efc0600_torch 0x21b2b0):
    1. Vu0CopyVectorMove reproduces a dead `move a2,s0`.
    2. `if (RAND_STEP() & 0)` produces `and v0,v0,zero`.
  - **Temporaries skip a0/a1 (retail a2/a3/t0/t1 where the draft has
    a0/a1) before the first soft-double call, exact size, registers only**
    (Fable, solved on efc1c00_move 0x32ff00): this is unit state. Compiled
    alone, CodeWarrior keeps a0/a1 off temporaries only from the function's
    first two-operand double op (`dpmul`, `dpadd`...) to its last. Once any
    EARLIER non-inline function of the translation unit has compiled a
    two-operand double op, every later function using the double helpers
    keeps a0/a1 free from its start. A one-operand op (double to float)
    sets only a0. An unused inline, double maths inside an inline, or a
    function placed after the target do nothing, and an unrelated function
    in between does not reset it. Fix: a same-file build with an earlier
    double-maths function, the unit's real earlier function where there is
    one (`register_function.py --callee`). A never-called stand-in such as
    `double zz_unit_double_state(double a, double b) { return a * b; }`
    (passed as `--callee zz_unit_double_state__Fdd=0x100000`) was approved
    by saeid on 2026-12-07 for when the unit has no such function in this
    file; say so in the entry's note. `build/fable/dblstate.py [0xADDR...]` rebuilds the
    double-maths parks this way (build/fable/PATTERNS.md, "SOLVED").
  - **`sync; ei` or `break 0` (`.word 0x0000000d`) in a callback or an
    assert**: use the vu0.h helpers `EeSyncEi()` and `EeBreak()` (approved
    by saeid on 2026-12-07). `EeBreak` is a macro on purpose: an inline
    wrapper around the asm let CodeWarrior rotate the caller's loops
    differently (Cms_SysReset 0x281730 grew by 8 bytes), and the macro
    keeps the asm statement in the caller as the original had it.
  - **Retail reloads a member right after storing it; the draft reuses the
    stored register**: MWCC forwards a member store to a read in the very
    next statement, and `volatile` does not stop it. Put an independent
    statement between the store and the read to force the reload (tools
    thread; `shuffle.py`'s `barrier` rewrite tries this).
  - **Retail computes the first half of an expression, then something
    else, then the second half**: write the whole expression as one earlier
    statement instead of splitting it at the call; the scheduler interleaves
    it the way retail does (Fable, move_type19 0x2619e0).
  - When a copy-source or temp register is the same as an argument
    register used later, one named local carries both values (Fable,
    ik_world_calc_sub 0x23fce0).
  - **Two arrays share one counter and the hidden offset registers come
    out swapped**: assign the index pointers to function-level locals that
    are assigned twice; a local assigned once is folded back into the call
    argument (Fable, area085_prog 0x3cd610).
  - **An inline search loop puts the counter init and the pointer copy in
    the wrong order**: declare the pointer before the counter and assign it
    after: `MESS_SEQ_PARAM *p; short i; for (i = 0, p = pParam; ...)`
    (Fable, seq_move 0x308990).
  - Two from the tools thread (inline_miner):
    1. A value spilled at its definition and reloaded inside a loop, with
       dwarfregs reporting an extra local: recompute the invariant into the
       DWARF variable inside the loop.
    2. Retail converts a flag to bool with `sltu` before the test: write
       the condition with `?:`.
  - Return blocks out of retail order: write the failure path as
    `else { return 1; }` with a final `return 0;` (Fable, Get_Npc_situation
    0x200ed0).
  - Assign locals in DWARF declaration order (nearz, farz, zmin, zmax,
    scrz, gsx, gsy in make_view_matF 0x1465b0, Fable); the same may fix
    make_view_mat, 5 words off.
  - Draft 4 or 8 bytes short, the only difference being pad nops around
    a small `move v0,zero` arm (`b join; nop; NOP; move v0,zero; NOP`):
    move the test into an inline whose taken arm returns a local,
    `if (p) { T *r = a->f(p); return r; } return 0;`. The inline's
    returns then stay jumps to its 8-aligned exit label. if/else, `?:`,
    goto and a plain inline `return f(p);` all drop the pads (Fable,
    pl_hit_check 0x1d8330; build/fable/PATTERNS.md).
  - A temp from a `?:` abs (`x < 0 ? -x : x`) shares a register with a
    later variable where retail keeps them apart: add a dead
    `dis0 = surface_dis;` after the abs, so the source stays live
    (big10, prim_touch_check 0x155470).
  - Edge-test vectors used by an inlined helper: declare them in the
    caller's block scope, not inside the inline, and keep the inline's
    own locals in DWARF order (big10, prim_touch_check 0x155470, with
    line_touch_check inlines).
  - Float registers rotated in a sine-table mul chain such as
    `pos[0] - dist * SIN(dir_y) * COS(dir_x)`: make SIN/COS static inline
    functions, not macros:
    `static inline float SINs(int a) { return DAT_004232f0[a & 0xfff]; }`
    (COS uses `(a + 1024) & 0xfff`). Each call result becomes its own
    value. Retry every float-register park that reads the table through a
    macro or a raw index (Fable, em2e_camera_ctrl 0x36fd00,
    weapon_throw_spd_set 0x1b5b00).
  - Function-local static table of member-function pointers, filled on
    first call: write it as an extern table plus an extern .sdata guard
    byte, `if (!guard) { tbl[0] = &classX::f0; ... }`, defsym both, and
    pin the ptmf constants with `--data` (the gate's data step checks
    them). big10, event_main 0x2aabc0 (event_jmp_tbl=0x53e5d0, guard
    DAT_004b1d78, --data 0x464d58).
  - Sparse switch out of order: CW tests the cases in a beq chain in
    reverse source order but lays the bodies out in source order, so read
    the source order off the body addresses. Case labels that share a
    body go in ascending order (big10, die_type_check 0x248f90).
  - Retail has `beq` plus `b` where the draft has `bnel`: write the test
    as a switch with a `default:` (group3).
  - Registers swapped at a call: run `tools/declorder.py` to try local
    declaration orders (group3).
  - Retail tests a 0/1 value made by `sltu`/`c.lt.s`: write
    `bool hit = a && b; if (hit)` (group3, emfa_counter_ck 0x408fe0).
  - Enum parameter compared with `andi 0xff` and passed on unmasked: put
    `#pragma enumsalwaysint off` at the top of the file so the enum is a
    byte (group3, classSCREFC::create 0x2e6170).
  - Packet pointer increments folded: advance with a cast,
    `p = (QWORD *)((u_long128 *)p + 7)`, and write the epilogue as
    separate `p++;` statements (group3, make_frame_reload_packet
    0x12fcb0).
  - A switch park that looks like the wrong switch register: compare
    every branch target first. total_salvo 0x3dcaa0 was case 0 falling
    through into case 1 (Fable).
  - Draft has an `andi 0xff` per arm and a trailing alignment nop that
    retail lacks, in a small mode helper written as if/return: write it
    as nested ternaries (small, start_info_set 0x13d3c0).
  - s0/s1 swapped between `this` and a local read from a global, and
    nothing else moves it: read the global through a tiny static inline
    getter (`pad = pad_get();`). big10, classMISSION_DEMO_TASK::move_main
    0x2ec630.
  - Retail's frame is bigger, with parameter homes 16 bytes apart:
    declare vector parameters as `sceVu0FVECTOR pos`, not `float *pos`
    (the mangled name is the same). small, Adj_scr_line_check 0x153d20.
  - Compare constant in an unexpected (odd) register: retail keeps it
    live from an earlier block. Store that constant to an unused DWARF
    local one statement earlier (a dead store). Fable,
    se_motionsequence_call 0x22afc0.
  - area*_main/area*_prog with an mRno chain: drop the
    `r = pArea->mRno0` local and compare the field directly (Fable,
    area070_main 0x333500).
  - Empty `beqz` delay slot with `*pData` loaded first in the taken
    block: put the flag store between the byte read and the pointer bump,
    `work16 |= **pData; double_flg = 1; (*pData)++;`. A loop step written
    `value++, i++` sets the order of the strength-reduced bumps (big10,
    diff_value_get 0x23c8b0/0x23d0f0).
  - A `beqz`-guarded byte-clear loop over a stack buffer is a local
    aggregate `= {0}` initialiser, declared where the loop appears
    (small, classLIGHT::get_light_matrix 0x225780).

- **Big register/scheduling diff that collapses once the control flow is right; rerun declorder after each structural fix** (area0f5_event_check 0x3fd7f0, 55 words -> exact, group3): first read the table byte that is passed to a `unsigned char` parameter into an `int` local before the `if` (gives retail's `andi a3,a0,0xff` and the load in the `bne` delay slot), and use a plain `if` for the bit test. That reached 34. Then `declorder.py run` found `use_local literal 1`: a local `one = 1` shared by `1 << (idx * 2)` and the later `one << (no & 0x1f)` puts the constant in retail's register (34 -> 4). The last 4 words were operand order (`(bit << 1) & DAT`, `(bit << 1) | DAT`) and dropping an extra `return;`. declorder on the earlier 65-word draft only offered a wrong `255` local, so rerun it on every better draft.
- **MWCC evaluates call arguments right to left** (group3, 17ebc0): in `f(..., r = RAND(), r >> 3)` the `r >> 3` reads the old `r`. Don't use an assignment inside an argument list to move code around.
- **A multiply operand's `andi` conversion lands in the wrong volatile register, with an unrelated random-step expression between the field load and the product** (set_parts_disp_control 0x14df60, 10 words -> exact, DeepSeek 2026-12-08): hoist the field load into a named local *before* the random expression, `unsigned int tn = p->mTex_num; r = RAND_STEP(); unsigned int div = num * tn;`. The early load creates the conversion vregs before the random temps, so the converted `num` is coloured first (`v1`) and the constant/product take retail's `a0`/`v1`. Computing `div` after RAND_STEP or inside the expression is worse (24/10 words).

- **An lq/sq copy whose destination is `addiu rN,base,OFF` then `sq x,0(rN)` (not folded into the sq), or a whole "fixed-register asm" body of stores** (16 frozen asm-in-C functions -> clean C, tools, 2026-12-07): pass the address expression straight to a copy helper, `sceVu0CopyVector((float*)((char*)p + 80), src)`; the "r" operand makes MWCC materialise the addiu. Short-store bodies (sight_search, init_pos_set) are plain member stores plus that copy; the dsll32/dsra32 pair comes from storing an int argument to a short member. If the copy's lq reuses the source register, use Vu0CopyVectorInPlace; a fixed absolute destination (lui/addiu, not lui/ori) needs an extern `DAT_xxxxxxxx` with its defsym. A pointer that retail reloads in each branch (`lw a0,208(s0)` twice) is a volatile member reached through a struct view (`struct V { char pad[0xd0]; void * volatile p; }`); a volatile cast on the computed address gives an extra addiu instead. `.c` sources can now include vu0.h (the extern "C" block is guarded).
- **Same instructions, different order (scheduling)**: run `tools/schedtrace.py` on the draft. A "source order" cause is fixed by moving the statement retail places first above the other one; "waits on" a prologue store or another asm means a volatile asm helper is ordering memory (try the one-block helper, e.g. sceVu0CopyVector instead of Vu0CopyVectorSched); "register pressure" changes with the number of live temporaries.
- **A dead `move v0,zero` (or another dead zero) scheduled inside an inline right next to a vu0.h asm helper** (wpcd_prog_sub 0x26b5a0, 25 words -> exact, group3): MWCC does not delete a dead store whose next statement is an asm block (here sceVu0CopyVector's lq/sq). The register says which variable it was: v0 means a local that is later assigned a call result (`int hit; hit = 0; sceVu0CopyVector(...); ... hit = Adj_scr_line_check(...); if (!hit && ...)`). Putting `mot_attr = 0` or `ret = 0` there kept the store but in a1/a2.
- **Two divisions that MWCC merges in your draft but retail keeps (`add.s f2,x,x; mov.s f1,f2; div.s; div.s`)** (make_light_view_mat 0x3c6af0, 83 words -> exact, group3): check the DWARF locals for a second pair of inputs. `clipw = nearz * gsx / scrz; cliph = nearz * gsy / scrz;` with gsx = gsy = 2000.0f is CSE'd into one division, but the later `(clipw + clipw)` and `(cliph + cliph)` are not, which gives retail's copy and two divisions. `cliph = clipw`, `* 1.0f`, `+ 0.0f`, inline wrappers and forwarded memory copies all fold.
- **Every register around an asm helper is shifted by one (retail's v0 unused in yours, and the helper's lq reloads into the address register)** (efc0800_lens_flare_entry 0x1a70c0, 14 words -> exact, group3): retail's helper used fixed temporaries. `lq at,0(v1); lq v0,0(v0); psubw at,at,v0` is `lq $1,..; lq $2,..; psubw $1,$1,$2` with `$1`/`$2` clobbered (vu0.h `Vu0SubIntVector`), not an operand or an allocated temporary. Constraint orders, `+r` and allocated temps all stayed at 14-17 words.
- **A copy whose lq reuses the source register (`lq v1,0(v1); sq v1,0(v0)`) but src/dst registers come out swapped** (Emc_env_com_move_end_check 0x28eba0, 5 words -> exact, group3): use vu0.h `Vu0CopyVectorInPlace` (source is a "+r" operand) and read the source through a block-local pointer of the exact class (`{ classEMNPC_UNIT *p = pCtrl->mpCtrl_env_class; Vu0CopyVectorInPlace(my_pos, p->mPos); }`). The helper alone or the block local alone stays at 5; a function-scope DWARF local (pUnit) lands in its own register (4). regtrace named the dst vreg.
- **A first lq/sq copy with the temporary and destination registers swapped (retail `lq v1,0(v0)`, dest a1; honest build dest v1, temp a1) while the later copies match** (around_wall_pos_get_main 0x2485f0, 5 words -> exact, DeepSeek 2026-12-08): the first copy is a plain 128-bit assignment through two pointer locals, source first: `const __int128 *sp = (const __int128 *)&DAT; __int128 *dp = (__int128 *)dst; *dp = *sp;`. `Vu0CopyVectorSched` creates the lq temp vreg before the destination and swaps them; naming only the destination fixes the pair but extends the destination live range and hoists the following `lui 0x8000` before the lq (9 words); `Vu0CopyVector` is 12. The plain copy gives the temp the higher vreg and the right live ranges, so the lq/addiu/sq schedule falls out.
- **Loads that rotate registers through a field read** (big10, entry13_polyline_h_stq 0x1ef380): read the
  field through a block-local pointer (`{ T* q = &obj->field; ... q->x ... }`) instead of `obj->field.x`;
  the pointer local pins the base register and the rotation disappears.

## 7. Rules that keep the corpus safe

- **Third-party code we cannot rebuild** goes in `config/third-party.json`, only with
  saeid's OK (decompress 0x2a13c0, bzip2, approved 2026-12-07). It is reported in its own
  STATUS.md row, never as clean C, and leaves the backlog; the best draft and a README live
  in `third_party/<library>/`, outside src/ and the manifest.

- Never hand-edit `config/retail-functions.json`; register through
  `finalize.py --no-gate --no-docs` or `register_function.py` (they lock and
  verify). Write JSON as bytes with LF on Windows.
- Only group1 runs the gate, `update_docs` and `git commit` (`PARALLEL.md`).
- **Inline asm rule.** No inline asm in a draft outside the approved
  `src/include/vu0.h` helpers, including `asm("nop")` filler for a stray
  nop or any other raw asm. `finalize.py` refuses the source and the gate
  step `tools/asm_check.py` fails on a registered source with asm that is
  not in `config/asm-in-c.json`. Those 113 (frozen 2026-12-05) stay
  registered as "C with inline asm" and are reported apart from clean C.
  They are later backlog: rewrite them in clean C once the easy matches run
  out, nop-only rows of `build/asm_audit.md` first (82 functions, 7,636
  bytes), then drop the address from `config/asm-in-c.json`. Check a draft
  with `python -B tools/asm_check.py --file F`.
- `src/include/*.h` are shared: add a vu0.h helper only with a
  `VU0_PORTABLE` fallback, never change one, run `check_vu0.py`, announce it.
  A broken header breaks every draft and the gate at once.
- `run_matches.py` compares code bytes only, so a matched function with a
  pinned `data`/`rodata` table can still name the wrong blocks or functions
  in it (salvo_area_check 0x1fc410: 138/138 words, jump table wrong). Since
  gate 196 the gate's `data` step, `tools/data_audit.py`, rebuilds every
  registered entry that pins `--rodata`/`--data`/`--sdata` and compares
  those sections with retail; any mismatch not in
  `config/data-audit-known.json` (the 10 found on 2026-12-07, for their
  owners to fix) fails the gate. Check a draft before registering with
  `siblings.data_check`, or after with
  `python -B tools/data_audit.py --address 0xADDR`.
- Scratch goes under `build/<group>/` (or the tool's own `build/<tool>/`);
  stage in `src/_staging_<group>/` and remove only your own files.
- Keep scratch diff files per function, not in a shared `/tmp/m.txt`.
- A bool inline `bool f(unsigned short no, unsigned char bit) { return m[no] & bit; }` used as `if (f(...))` gives `sltu v0,zero,v0; xori v0,v0,1; bnez`. With `int ... != 0` you get `xor/sltiu` instead (boot_error_check 0x344dd0).
- Empty conditional-branch delay slots through a whole if-chain (area079_check_sub
  0x3e77d0): turn the first `if (flag) {...}` into
  `switch (flag) { case 0: break; default: ...; return; }` and keep the rest as
  ifs; every later branch then keeps its `nop`. A guard `beq x,1,body; nop; nop;
  b end` = `switch (x) { default: return; case 1: ... }`.
- A constant kept in a saved register across a call (`li s1,416` before the
  jal, `subu v1,s1,v1` after) = a `short x = 416;` updated with compound
  assignment (`x -= size[2];`). `x = x - (short)size[2]` lets MWCC
  rematerialise the constant (classCONFIG::init 0x2fc250).
- GS/DMA packets (classEFFANIM::blt 0x3e5180): a u_long `ld` read once and
  split with `andi`/`dsrl` before the packet head stores = an inline taking the
  tex0 value as a parameter (`head_set(pWk, tex0)`); `lhu; andi 0x7fff; or`
  into a 64-bit tag with no re-extend = `(unsigned long)u16_field & 0x7fff`.
- A global byte reloaded after a store to a neighbouring byte (retail
  `lbu` again where yours reuses the register) = both are members of one
  DWARF global struct (`Global.m2fe` / `Global.m2ff` at 0x4be200, see
  `variable_inventory.py --address`); a store to one member kills loads of
  the others (classRESULT_TASK::task_init 0x3dd7f0). Same for
  `lbu v0,1840(v1)` with v1 = struct base: index the member array.
- A loop counter set after `i = 0` in the prologue = `for (i = 0, cnt = 1; ...)`.
- `lui 0x4f; -24212(at)` is 0x4ea16c, not 0x4fa16c: `System` (classSYSTEM)
  lives at 0x4ea140 (Fade_task_main 0x21e950).
- A call result computed into an arg register and copied to a saved
  register in a branch delay slot (`dsra32 a1; bltz a1; move s1,a1`) = the
  value goes through an inline's parameter: `x = helper(get())` with the
  loop inside `helper` (classGAME_TASK::task_init 0x143dd0, scene_skip).
- `lbu v1,rno; andi v0,v1,0xff; addiu v0,v0,0x400; sw v0,rno` = a packed
  four-byte rno set through a word: `*(unsigned int *)&p->mRno0 =
  (p->mRno0 & 0xff) + 0x400;` (Em06_move 0x2b5ea0).
- `beq x,1,B; nop; nop` with the other block falling through right after =
  `switch (x) { default: ...; break; case 1: ...; break; }` with default
  written first (om9d_init 0x386590). A plain `if (x != 1)` gives the same
  blocks without the padding nop.
- `bne v0(table),a2(invariant)` where yours gives `bne a2,v0` whichever
  way you write `==` = the invariant side comes through a member inline
  getter (`Savedata.stage()` returning `m905`) (classBRIEFING_MEMO::init
  0x350c00).
- `li a1,A; li v1,B; movn a1,v1,x` = `(x == 0) ? A : B` (not `x ? B : A`,
  which gives movz). A compare that branches twice on the same constant
  (`beq a1,31,L; bne a1,31,M`) = `if (x == 31 || x == 31)` style
  duplication, here kept from the source (classSAVELOAD::error_sub04 0x33faa0).
- `lbu b,3(p); and b,~0x80; or b,128(daddiu); sb` = setting a 1-bit
  bitfield in the top bit of a u32 (`unsigned int num:31; unsigned int
  seen:1;` then `seen = 1`), even when DWARF shows a plain `unsigned int`
  (classSTATUS::exit 0x2ff360, CAREERNUM).
- **`or` operands swapped on a packed id built from shifts (`or v0,v1,v0` vs `or v0,v0,v1`) and no order of the terms fixes it.** The value may never have been a local: write the expression in full at each use (here once as the argument of an inline search, once in a store) and let CSE merge them. A local holding it gave the wrong operand order in every term order (code_entry 0x26b250).
- **A local initializer copied (`lwc1 -OFF(gp)` / `swc1` to the stack) after the first call, not in the prologue.** The array was declared after a statement: `pPl = ...get_pl_work_adr(0, 0); unsigned char tbl[4] = {0, 1, 2, 3};`. DWARF lists such a local last. A 4-byte char array initializer is copied through an FPU register (em42_lock_on_priolity_set 0x3917b0, with `-sdatathreshold=8` and `sdata` pinned).
- **Ghidra's `bVar = false; if ((x & BIT) == 0 && (bVar = true, p == 0)) bVar = false;` is easy to misread.** When the bit is set the result is false. Read the delay slot of the first `beqz` (`move v0,zero`, taken on both paths). The C is an inline `if (x & BIT) return 0; if (p) return 1; return 0;` tested once (pl03_attack_normal_r 0x2ad000).
- **`slti v1,v1,N` (result in a normal register) where `x > N-1` gives `slti at,...`.** Write `x >= N`. The two forms pick different temporaries (ctrl0a_move_main 0x328300).
- **`andi v1,v0,0xff` after a call that returns `unsigned char`, before the test.** `!f()` lets MWCC trust the return type and drop the mask; `f() == 0` keeps it (classSHOP::init 0x30b6b0, item_check).
- **Loop keeps index counters (`sll t1,s0,4` on a counter stepping by 2) where yours steps a byte offset by 32.** Write the index as `i << 1` / `(i << 1) + 1` instead of `i * 2` / `i * 2 + 1`: the shift keeps the strength-reduced counter an index (om5d_init 0x3d8ed0).
- **A loop guard reads `off(pOm)` while the body reads `off2(s1)` with `s1 = pOm + base` re-derived after another loop.** The second loop is an inline taking the object and taking its own `pFree = &pOm->mFree` (om5d_init 0x3d8ed0).
- **The address-taking store order and `trg & 1` read from an already masked register (`andi v1,v1,0x3d` then `andi v0,v1,1`).** The mask was applied at the load: `trg = DAT & 0x3d;`; the bit 0 test still works on the masked value (classJUMP_MAP_TASK::select 0x30d5e0).
- **An unrolled loop rebases its pointer every 2 elements (`addiu t4,128` x4 or `sb; sb; addiu 2`) and no C form or flag reproduces it.** That is a 3.0b38 vs 3.0b50 codegen difference: 3.0b50 (now the default) emits the retail shape from the plain loop. Four group2 near misses at 43-89% became exact by rebuilding with b50 alone (classLOCKON::init 0x173760, mcd_sys_init 0x138ad0, classVRAM::init 0x1300f0, make_diet_data 0x219760).
- **A value set only on one path (`beqz a0,L; ...; L: andi s0,v1(1),0xffff`, nothing on the other path) and then used.** A single-case `switch` that picks the next value inside the outer case (`switch (ev) { case 0: next = 1; break; }`), left uninitialized otherwise (area109_main 0x3e83e0).
- **Local float vectors filled by immediate `lui`/`sw` stores in scrambled order, where `= {...}` gives `lq` copies from rodata.** Assign the elements one by one (area109_main 0x3e83e0).
- **A global is reloaded right after its first use (`lhu v1,G` shift ... `lhu v1,G` again for a store, nothing written in between) where yours keeps the first load in a register.** Read it through a second extern defined at the same address (`extern unsigned short DAT_X_id;` plus `DAT_X_id=0xADDR` in the defsyms): MWCC never CSEs two different symbols. Here one symbol was the u16 id used for the slot index and the other the whole struct that was copied field by field (classSAVEDATA::Save_SaveData 0x2f1a90).
- **`beq v1,6; li v0,10` in the delay slot versus `li v0,10` before the branch, on shared case labels.** List the shared labels in reverse compare order (`case 10: case 6:`), the same rule as for cases with bodies (em23_avoid_check 0x3d4960).
- **Two registers swapped through a list append at the end of a function (`lw a0,head` vs `lw v1,head`), and no local order fixes it.** The append is an inline method with its own `pPrev`/`pNext` locals (classSALVO_CHECK::salvo_check_work_open 0x3afb80). A `(mask & bit) != 0` test that keeps an `sltu v0,zero,v0` is `((mask & bit) != 0) != 0`, the shape a bool inline leaves.
- **A global is reloaded inside a loop or after stores (retail) where yours hoists it or keeps it in a register.** The global is a field of the struct the loop writes, so MWCC assumes the stores may change it. Declare the neighbouring globals as one struct (here `GAME_WORK` at 0x4be200 holding the stage, slot and area bytes, the player info array at +0x138 and a table value at +0x35a) instead of separate externs (classRESULT_TASK::move_init 0x3dd360).
- **A run of `sw zero` through saved registers (`lui sN,0x4f; addiu sN,...` in the prologue) to fixed addresses.** Two array clear loops of 5 that b50 unrolls; the element addresses are CSE'd across both loops into s-registers. Write `for (i = 0; i < 5; i++) { b[i] = 0; a[i] = 0; }` (both loops in this order; a dead `b[0] = 0` before `b[0] = b[1] | ...` disappears) rather than the stores spelled out (classTITLE_TASK::task_init 0x13fc30).
- **`addiu`/`addu` of a three-term sum in the wrong order** (`a + (f() << 24) + K`): MWCC adds left to right, so write the terms in retail's add order, e.g. `(f() << 24) + K + a` gives `addiu K` before `addu a` (Pl_wait_param_set 0x159da0).
- **`sltu v0,zero,v0; xori v0,v0,1; bnez` (retail) where yours has a plain `beqz` on a flag test.** Write the test as `!!(x & bit)` and negate it (`if (!(!!(x & 8))) continue;`); a bool or int inline gives `xor/sltiu` or folds to `beqz` (classBATTLE_SELECT_TASK::move_main 0x3f6520).
- **Both sides of a `signed char` compare are re-extended (`dsll32/dsra32` on each) in retail, yours extends one.** Cast both operands: `(signed char)a == (signed char)b`, and the operand order sets which register is extended first (move_main 0x3f6520).
- **A packed GS XY word built from two IVs (`sll sN,4; andi 0xffff`) where yours recomputes `x + 0x700` from one IV.** Write the shift as `((x + 0x700) << 4) & 0xffff`, not `* 16`, and give the inline `int` coordinates (classCONFIG::scrpos_trans 0x2f8120). A coordinate that retail adds to a running value without folding (`addiu v0,fp,73; addiu v1,v0,1792`) is a separate running variable (`x1 += 73` in the loop header), not `i * 73` (bright_trans 0x2f85a0).
- **`srl 3; sll 3` (retail) where yours has `and -8` or `li -8; and`, on an `unsigned short` rounding.** Write `U = U / 8 * 8;`, not `(U >> 3) << 3` (classPRINT::trans_ss 0x13cc00, trans_mm 0x13c9b0). A `short` parameter that retail sign-extends before `andi 0xffff` wants `(unsigned short)(int)Pos_y`. An align-up return computed as `addiu v0,p,1; addiu v1,v0,1; and -2` is `p++; ... return (unsigned char *)(((unsigned int)p + 1) & ~1);`.
- Packet pointer bump (`pPrim = DAT_x; DAT_x = pPrim + 1;`) keeping pPrim in the wrong s-register: write `pPrim = DAT_x++;`. The shorter live range of the read flips the s-register order (group2, trans_alert_disp).
- Store scheduled into the branch delay slot right after a call (`jal f; ...; bne v0; sb zero,X`): assign the call result to a temp, then the store, then test the temp (`d = (short)f(); p->m = 0; if (!d)`). A `short`-returning callee declared `int` plus a `(short)` cast gives retail's dsll32/dsra32 (group2, em22_turn).
- Retail stores A before B but loads B's inputs early: try the shuffle's stmt_move. In Colosseum_start_demo05 the `X = a|b|c|d;` statement went before `Y &= ~0x400;` even though retail stores Y first.
- `daddiu rX,zero,K` (64-bit li) in a branch delay slot where we emit `li`: the constant is a variable set before the branch and used in both arms (`t = 4; if (c) t += ...; else x = v + t;`) (group2, Mapping_oim_clut, 109/111).
- `slti v0,v0,K` right after a call, then `bgez v0` and a second call: the original applied ABS to the comparison, `ABS(Dir_value_get(d) < 768)` (the macro evaluates the call twice). With `xori 1; andi 0xff` after the slti it is `ABS((bool)!(f(d) < 1281))` (group2, Pl_hide_shift_ck).
- `and; xor v0,v0,zero; sltiu v0,v0,1` for a flag: write `(x & m) == 0`, not `!(x & m)` (that gives sltu/xori/andi) (group2, Pl_hide_shift_ck).
- Early `return 0` guards that retail branches straight to one shared `return 0` label (`beqz v0,<end>`) where we emit `bnez; b end; move v0,zero`: fold the guards into one `if (a && b) { ... } return 0;` (group2, Pl_hide_shift_ck).

#### Commutative `or` operand order wrong (group2, 2026-12-06)
- `or v0,v1,v0` vs `or v0,v0,v1` with all else right: rewrite the colour as the
  GS RGBA in reverse field order, `((c*6)<<24) | (c<<16) | (c<<8) | (c*8)`
  (move00_normal_gauge 0x211b60; operand permutations of the original did nothing).
- Constant ends up in the wrong register of `rgba = (a<<24) | 0x808080`: split it,
  `rgba = 0x808080; rgba |= a << 24;` (button_disp 0x216150).
- Final `or v0,v1,v0` vs `or v0,v0,v1` in a 64-bit code word built from byte
  fields: MWCC evaluates the deeper operand of a commutative op first but keeps
  the source operand order. Make the other half deeper with casts that emit no
  code, `(unsigned long)(unsigned int)p->mNo | ((unsigned long)(unsigned int)p->mSub << 8)`,
  so it is created first and the prio term is coloured first into v0
  (Set_obj_blur 0x1a7520, 1 -> 0).
- A temp gets a1 where retail skips to a2 and nothing visible holds a1: look
  for a call in a later block that takes the parameter in its own incoming
  register. `printf(fmt, no)` with `no` arriving in a1 emits no move, but a1
  stays live out of the first block, so the pre-allocation scheduler no longer
  counts the first read of a1 as a kill and other code is placed (and
  coloured) ahead of it. Check the format string for a `%d` the draft does not
  pass (classPAD::open 0x12de60, 4 -> 0).
- A load that retail keeps ahead of a block-top constant (`lw` before `li`):
  read the seed through a `volatile` lvalue so it cannot sink below the
  constant (emf2_think 0x37ee40).
- FPR colours rotated inside an inline body: reuse one variable for two
  values (`w` again where the draft had a new `t`) so the inline creates one
  vreg fewer, and pass a difference through a named local (`spd_z`) rather
  than an expression argument (weapon_throw_spd_set 0x1b54c0).
- Every conditional branch in the function has an empty delay slot
  (`beq; nop`) where the draft fills it from the fall-through block: look for
  an `if (x != A && x != B)` that was really a switch with empty case labels
  and a default body, `switch (x) { case A: case B: break; default: ...;
  break; }` or `switch (x) { default: ...; break; case B: case A: ...; }`.
  One such switch anywhere switches off fall-through delay-slot filling for
  the whole function (slots filled from the branch's own block stay). The
  case label order sets the order of the two compares, and a stray `nop`
  after the default body shows which of two neighbouring tests is the switch
  (set_data 0x218f60, 235 -> 0 together with the next three bullets).
- `this + i*stride` kept in a callee-saved register across a function: an
  inline accessor `T *get_data(unsigned char no) { return &mData[no]; }`
  used for every access, instead of `&mData[id]` written out.
- An inline's int result is coloured ahead of the locals: give it exactly
  one destination. If the destination variable is also assigned elsewhere
  (`list_num = size >> 3` in another arm), the inline result keeps its own
  high vreg; use a separate block-scope variable for the other assignment so
  the result coalesces with the low-numbered local.
- An inline's result pointer in a0 where the draft has v1, the temp base in
  v1, and all five s-registers rotated: the retail DWARF has no local for
  the result, so the "call, store through the result, test it" sequence is
  itself an inline (`point_set(...)` wrapping `que_set` + `if (pQue)
  pQue->point = point; return pQue;`, used as `if (!point_set(...)) {...}`).
  Removing the caller's `pQue` local took classSALVO_CHECK::move 0x3b0010
  from 250 misaligned instructions to 26.
- In a weak (volatile-asm) function: a load argument that sits one block too
  early means the parameter order is wrong (arguments are evaluated right to
  left around a `?:` argument); a dead `move vN,zero` is a dead `int ret = 0;`
  in an inline; `bne -> b` not threaded and the `b` slot left empty is a dead
  `ret = 0;` AFTER the if in a void inline; `lbu v1; andi a1,v1,0xff` once is
  an `int` parameter given a `(unsigned char)` cast in a block that holds
  `Vu0FloatToInt` (in-place `cvt.w.s f0,f0; mfc1`). Stray nops before branch
  targets in such functions are 8-byte label alignment, not statements.
- Parameter register reused for a derived pointer (`addu s5,a1,a0` where s5
  held `ptr`): assign back to the parameter (`ptr = (char *)ptr + ofs`)
  rather than a new local, and take the retail DWARF variable for a later,
  narrower use.

#### Loop-init registers swapped between two loops (group2, 2026-12-06)
- `for (n = 0, p = TABLE, i = 0; ...)` fixed the init order of a counting loop;
  the following loop then needed its own block-scope counter (`int j;`) to get
  the retail registers (Audience000 0x1fad50).
- Missing `andi vX,vX,0xff` before an `== 1` test that follows a zero test of
  the same unsigned char field: write the first test as `if (!m)` instead of
  `if (m == 0)` (suspiction_bgm_check 0x140690, 240 -> 253 words).
- `sltu v1,zero,v1; bnez v1` before a pointer test: write `(p != 0) == 0`
  instead of `!p` (Emf0_move 0x322b50).
- A load (`lh`) scheduled before an unrelated `|=` that precedes it in the
  source: read it into a local first, `a = p->m; q->attr |= X; q->alpha = a;`
  (Emf0_move 0x322b50, 159 -> 170 words).
- A float compare whose two outcomes both reach the next compare with no
  `b` (`bc1f L; li v0,3; move v0,zero; L:`) = a preset plus a plain if,
  `area = 3; if (z < lo) area = 0; if (z > hi) area = 6;`, not if/else.
  The paired `bc1t skip; addiu v0,1; addiu v0,1` is
  `if (!(x < lo)) { area++; if (x > hi) area++; }`
  (density_away_pos_search 0x1d1950).
- The RNG constant `lui 0x873c; ori` scheduled before an unrelated table
  address: write the `RAND_STEP()` statement before the table pointer
  assignment (density_away_pos_search 0x1d1950).
- A pointer-walk loop with a test before the loop, constants (`li a3,1`,
  `lui/ori` RNG constant) hoisted between that test and the body, and a
  bottom test `addiu v0,24; lbu; bnez` = a guarded do-while,
  `if (p->m0) do { ... } while ((++p)->m0);`. A `for`/`while` loop does
  not hoist the constants (classAUDIENCE::one_shot_loop_control 0x1fb6f0,
  88 -> 117 words).
- A min-select loop whose retail code loads a field (`lw a2,8(a3)`) in the
  delay slot of the compare branch, so it runs whether or not the `if`
  is taken: load it into a loop-local pointer before the `if`,
  `LMAP_ROUTE_AREA_INFO *pN = p->pNode; if (p->mCost <= len) { id = pN->mNo; len = p->mCost; }`.
  For a function whose node pointer gets reused after the loop with
  different registers, scope that later pointer in its own `{ }` block
  (route_list_create_world 0x2983f0 117 -> 154, route_list_create_local
  0x298180 145 -> 156).
- **Every register in the function one off (v0 never used for compare
  temps) and nothing local changes it.** Check the control flow at the end
  before the registers: two branches with the same target (`bne v1,v0,L;
  ... bnez v0,L; jal A; b end; L: jal B`) are `if (x == 1 && y == 0) A();
  else B();`, not a nested `if` with B only in the inner else. The wrong
  tail shifted all 183 words of classOMAKE_TASK::move_main_game 0x3f9160
  (138 -> 183); declorder and pragma_sweep found nothing.
- **A loop spills `addiu v0,s5,8; sw v0,192(sp)` before the loop and reads
  the byte later as `lw v0,192(sp); lbu t0,0(v0)` (frame 32 bytes bigger
  than yours).** The member was read through a raw cast,
  `*(unsigned char *)((char *)this + 8)`: MWCC hoists that address as a
  loop invariant, a named member `mKind` folds into `lbu t0,8(s5)`
  (em_useful_weapon_sight_search 0x247dd0, 200 -> 254 words).
- **`sltu v1,zero,v1; xori v1,v1,1; bnez v1` where retail has a plain
  `beqz v1`, on a pointer test inside a search loop that breaks.** Write the
  test as an explicit compare, `if (p->pBack_s != 0) { found = p; break; }`;
  the bare `if (p->pBack_s)` became a materialised bool (classHEAP::free
  0x12c5c0, 54 -> 60 words).
- **A member struct is copied field by field (`lbu/lb/lw` then `sb/sw` per
  field, signed and unsigned loads by field type) and your copy is right
  except the addressing.** Write the plain struct assignment, `que =
  mQue[prio][0]; mQue[prio][i] = mQue[prio][i + 1];`: MWCC copies a small
  class member by member, and the struct form gives retail's `(i+1)*8`
  recompute (classSALVO_CHECK::send_salvo 0x3afe40, 38 -> 17 words).
- **`sltu at,v1,a2; bnez at` where you get `sltu v1,a0,a2; bnez v1` (the
  compare result in a normal register, so every register after it shifts).**
  Swap the operands of the compare: `if (value <= Career[idx].num)` instead
  of `if (Career[idx].num >= value)` (classSAVEDATA::set_career 0x2f1630,
  5 -> 0 words). Also try `<=` vs `>=` before declorder.
- **Two loads of a call's arguments are swapped (`lw a0` before `lw a1` in
  retail, the other way round in yours) and the function is an extern sce or
  library call.** Change one parameter's signedness in the prototype
  (`unsigned int offset` for sceMcSeek, `unsigned int size` for sceMcRead):
  MWCC orders argument loads by type (mcd_sys_seek 0x138260, mcd_sys_read
  0x1380d0).
- **A guard `if (p) { if (bad) return 1; } else return 1;` where you wrote
  two early returns.** Retail puts the second return block before the first
  (`beqz p,L2 ... b end; li v0,1; L2: b end; li v0,1`); nesting the second
  test inside `if (p)` gives that order (em22_astride_dash 0x35a550).
- **`beq v0,5,L; ...; b fail2` where you get `bne v0,5,fail2` for a single
  value test with a failure block that retail places after the success
  code.** Write the test as a one-case switch with `default:` holding the
  failure (`switch (pEm->m48d) { case 5: ...; break; default: ...; return
  0; }`), and load anything the case uses before the switch so it lands in
  the delay slot (em35_damage_set 0x362140, 10 -> 0 words).

- **`andi v0,zero,0xff` then `sh v0` (a zero stored through a byte)**
  (ctrl26_move_main 0x3ab830): a chained assignment across types,
  `pFw->m2a = pZed->mCombo = pGed->mCombo = 0;` (short outer, bytes inner).
  A separate `flag = 0; pFw->m2a = flag;` folds to `sh zero`.
- **`||` of two look-alike inline checks, but the second leaves the loaded
  field in the result register (no `li v1,1`)** (em_trg_check 0x3af830): the
  two inlines differ; the second one `return`s the tested pointer itself
  (`return (int)pEm->mpLock[no];`), the first returns `1`.
- **`li v1,-32768; and` instead of `andi 0x8000`** (move_alert_disp 0x32b170): the source mask is `& -0x8000`.
- **`nop; b end` where retail has just `b end` after a switch inside
  `if (rno == 0) { switch ... } return;`** (area117_prog 0x399e60): write
  `if (rno == 0) { switch } else { switch }` without the `return`.
- **A loop-invariant load is hoisted above the loop in retail, but yours
  stays inside** (pl_reset 0x2f1fd0): write the plain implicit conversion
  (`slot.id = DAT.kind;`, u16 into short); an explicit `*(short *)&DAT.kind`
  keeps it in the loop, and a local before the loop swaps registers.
- **Value-returning helper call with a stale `t2`/`a2` argument** (move_freq_select
  0x32b600, area117_prog): an argument register not set before the `jal` holds a
  constant from an earlier compare (`li t2,1` of the switch); pass that constant.
- **Leaf function with the right code and every temp register shifted (t0..
  vs retail t3.., case constants in t2.. vs retail v1/a0/a2)** (work_move
  0x335580, 88 -> 0 words): swap an if/else so the branch that falls into
  more code comes first (`if (n >= top + num) { ...switch... } else { ptr++; }`).
  Block order changes colouring order; `shuffle.py`'s `if_swap` finds it.
- **Unrolled bit-clear loop with the right instructions but shifted
  temps/schedule** (classENEMY_MAN::world_init 0x1d7010, 30 -> 0 words):
  write the index into a block-scoped unsigned temp
  (`{ unsigned int no = i + 64; flag_off(tbl, no); }`) and the helper as
  `tbl[no >> 5] = tbl[no >> 5] & ~(1 << (no & 31));` (not `&=`); keep `i` an int.
- **Straight-line code but retail keeps the table base and `jnt*64` in saved
  registers and has a frame 32 bytes bigger** (em43_model_ctrl 0x3642f0,
  63 -> 0 words): the source is a sibling's loop with a count of 1
  (`for (i = 0; i < 1; i++) { int jnt_no = tbl[i]; ... tbl[i + 1] ... }`);
  the compiler unrolls it but keeps the loop's register and stack shape.

- Retail `sltiu at,v0,N; bnez at` where the build gives `sltiu v0,v0,N; bnez v0`: write the compare as `x > N-1` instead of `x >= N` (unsigned). Retail `xori a0,a0,K; sltiu a0,a0,1; ... or v0,a0,v0` with no branch between: the source used bitwise `(a == K) | (b & m)`, not `||`. Both seen in em22_die 0x354570 (group2).
- Function returning 0 early with `move v0,zero` in the prologue and a single exit: use `int ret = 0; if (p) { ...; ret = 1; } return ret;` (the early `return -1` inside may stay). init_param_motion_init 0x24eee0 (group2).
- Retail `beqz v0,...; move a1,v0` after an allocator call (build gives `move a1,v0; beqz a1`): put the assignment inside the test, `if ((p = alloc(n)) != 0) {`. classSUBTITLE_TASK::main_loop 0x363fc0 (group2).
- **`b JOIN; nop` with a pad nop before an 8-aligned join, where your if/else
  fills the `b` delay slot from the join** (group2, Set_weapon_blur 0x1a7740):
  split the else-arm's `x = a | K;` into `x = a; x |= K;`. The two statements
  end the arm on its own block and the join stays unfilled and padded.
- **`>= N` vs `> N-1` picks `slti at`** held again for classFADE_TASK::task_move
  0x21e390 (`mTimer > 1`).
- **Retail recomputes `this+OFF` for each call argument where yours keeps it
  in an s-register** (group2, om21_init 0x324740): a cast like
  `(float *)((char *)pOm + 0x90)` is CSE'd and hoisted; name the field as a
  struct member (`pOm->mModel.mPos`) and the address is rebuilt per call.
- **Float accumulator kept in one register and stored once, where yours
  reloads it** (group2, classWIND::move 0x2451c0): the add and the wrap-around
  live in an inline that takes the sum's operands, `t = rad_round(t, a)` with
  `r += a;` inside; `rad_round(t + a)` keeps the wrong colouring.
- **A jump-table entry that lands in the middle of a block guarded by an
  earlier test** (group2, classTITLE_TASK::move_to_game 0x13e0b0): the source
  puts the `case N:` label inside the `if` body, e.g.
  `mRno2 = 2; if (load(id) >= 0) { case 2: if (!done()) break; } mRno2 = 3;`.
  Matched first try once the labels sat inside the ifs.

- **Sparse switch compiled as a `li v0,N; beq a1,v0` chain** (group2, em42_damage_set 0x38e1f0): mwcc tests the cases in the reverse of their declaration order. Read the compare chain bottom-up to get the order to write the `case` labels in; empty cases (`case 0: break;`) still need their own label so they appear in the chain.

- **`beq x,K,THEN; b ELSE` instead of `bne x,K,ELSE`** (group2, Em01_emc_preset_func 0x1ab6a0): the source was a one-case switch, `switch (x) { case K: ...; break; default: ...; }`, not an if/else. `flag = code = 1;` gave the `li s0,1; move s2,s0` pair.

- **Several copy loops in a row with different unit sizes plus scalar `lb/sb` moves** (group2, load_sub02 0x343790): that is one struct assignment `a = b;`. mwcc copies a struct member by member, each struct-typed member with a 2-units-per-iteration loop sized by its alignment (`lw` for int, `ld` for 8-byte, `lb` for signed char arrays). Rebuild the struct from the loop bounds; unsigned long members give `ld` copies, don't add aligned(16) or it turns into `lq`.

- **Last case of a function-ending switch has `b END; <store>` in the delay slot where you get a fall-through** (group2, sys_save_sub01 0x341090): write `return;` instead of `break;` in that case.

- **A store goes through a recomputed `addiu aX,s,OFF` base although a saved register already holds that pointer** (group2, Emf0_init 0x322e30): that tail was a static inline that re-derives the pointer from its own argument (`EMF0_FREE *pFree = (EMF0_FREE *)pEm->mEmnpc_free;`). With an `int` parameter, not `short`, the argument registers lined up. To get the inline's exits to jump straight to the epilogue, use `break` out of the calling loop, not `return`.

- **A `this` pointer for a later member call is loaded into a saved register before an earlier, unrelated call** (group2, pl10_move_roll_taru 0x282ad0): the source put it in a local first (`pRigid = pPl->mpTarget->mpPhysics->mpRigid; sceVu0ScaleVector(...); pRigid->reflection_wall(...)`), even though DWARF does not list that local. The same fix also put the saved registers of the other locals back in retail order.

- Jump-table switch (2026-12-07, group2, salvo_area_check 0x1fc410): the case blocks are laid out in declaration order, but which case owns which block lives only in the .rodata table. Code can score 100% while the cases are mislabelled. Always run data_check with `rodata` pinned and read the table: retail entry N gives the block for case N. Here `case 7` was declared first.
- The reverse of the Rudis case (2026-12-07, group2, cheat_check 0x3dbdb0): when the draft leaves `nop`s in branch delay slots that retail fills, and the draft has a `switch` used only as a skip list inside a loop (`case 12: case 17: break; default: ...`), rewrite it as an if-chain (`if (i != 17 && i != 12 && ...)`). The switch was what stopped MWCC filling slots across the whole function. This took 24 words to 0, along with a ternary written inverted (`x != 1 ? 153 : 136` for `beq; li 136; li 153`).

- **copy16_lq_sq with both addresses materialised (`addiu v1,<src>; addiu a2,sp,N; lq v1,0(v1); sq v1,0(a2)`) and no asm poisoning in the block** (group2, classCHAIN::adjust 0x327220, asm-only -> C): copy through two `__int128` pointer locals, `{ __int128 *pd = (__int128 *)dst; __int128 *ps = (__int128 *)&SRC; *pd = *ps; }`. A plain `*(__int128 *)dst = *(__int128 *)&SRC` folds the address into `lq v1,lo(at)` / `sq v1,N(sp)`, a float-struct copy gives four lwc1/swc1, and `sceVu0CopyVector` adds the asm block's andi/no-CSE side effects. The `{0,0,0,1}` template there (0x46b950) is an extern vector, and the destination is a function-scope local declared where its stack slot falls (between the vectors around it), not in the case block.

- Symptom: retail re-masks a `unsigned char` local (`andi v1,v0,0xff`) right
  before `bnez`, your build tests the register directly (`nop; bnez v0`).
  Write the test as `x == 0` instead of `!x`. Seen in
  Set_single_obj_package_effect (0x190a90).

- **Every field of a derived class view sits 4 or 8 bytes off (e.g. `lw s0,1296` for retail 1300)**: the base class view has an `unsigned long` (or a QWORD) member, so its size is padded up to 8/16 and the derived members start late (a base ending at 0x304 becomes 0x308). Don't derive: put the base fields in a macro and write the derived class standalone, or pad with `sizeof` (group2: em40_last_func 0x336c20, om30_stage_wait 0x39ce10 with classMODEL's 0x90).
- **Loop over an array not strength-reduced, item/flag accessors**: a member inline with an `int` parameter (`int career_flag_get(int no)`) gave 181 -> 210 of 218 where `unsigned int` and plain indexing stayed strength-reduced (classCOMPLETE_DEMO_TASK::move_init 0x311390). A `cnt <= 175` bound instead of `cnt < 176` gave the `sltiu at` form of the loop test.
- **Packet loop: retail keeps the strip pointer in the same saved register as the packet base and copies the base to aN (`move a1,s3; addiu s3,a1,16`)**: the loop-carried variable is the strip pointer, not the base. Write `pStrip = (STRIP *)DAT_xxx;` before the loop, `pBase = (LINE_G *)pStrip; pStrip = (STRIP *)(pBase + 1);` per packet, and store `DAT_xxx = (LINE_G *)pStrip` after (entry0a_packet_line4 0x1f3040, 63% -> exact; entry09_packet_line2 the same).
- **Unrolled loop reading scratchpad rows: the first copy walks a pointer, the other copies use `base + (i+k)*16` with the base held in a register**: index the rows through integer address arithmetic, `#define SXYZ(n) ((int *)(0x70000100 + (n) * 16))` and `SXYZ(ctr)[0]`, `SXYZ(ctr)[1]`... per field. A struct member `SPR->mSxyz[ctr]` or one pointer local per row gave 70-78% (entry11_packet_line8 0x1f06b0).

- **Two pointer loads in swapped registers, or a later pair of lwc1 in swapped order** (vol_calculator 0x228750): move the expression into a `static inline` helper and try the parameter order reversed (`dir_get(float *b, float *a)` called as `dir_get(p3, p2)`). Block locals got 1 word away; the reversed-parameter inline got 0.
- **Interpolation loop keeps the table base apart from the row offset** (`(cnt0*2 + base) + row*20` in retail): write the index as `tbl[cnt0 * 2 + Pattern * 20 + k]`, not `tbl[Pattern * 20 + cnt0 * 2 + k]`, and use `do { } while (++cnt0 < 32)` so the base load is hoisted with no jump to the test.
- **Rolled byte-clear loop on a stack struct placed after an early return, and stack slots in the wrong order** (classLIGHT::apply 0x225f10): use `LIGHT_LIST list = {0};` declared after the early-return `if`, not at the top (the initializer runs where it is declared). Stack slots go from the last-declared local at the lowest address upward, so declare the locals in the reverse order of their retail offsets. A second loop over the same range wanting its own register needs its own counter (`j`), not a reused `i`.
- **Struct copies of a table with the source pointer rebased every two entries (`addiu v1,a0,32` ... `addiu a0,a0,64`) and all four floats loaded before any store** (init_param_com_init 0x24f0d0, 146 -> 200 of 200): give the struct its real `sceVu0FVECTOR` member, so the 16-byte alignment makes the hole at +8 padding and not a member. Then write the copies as `dst[0] = *pAv++; dst[1] = *pAv++; ...`. Indexed `pAv[i]`, loops, `pAv += 2` and field-by-field inlines all fold the offsets or stay rolled.
- **Short local sign-extended right after the call that set it (`dsll32 t0,v0,16; dsra32` before an unrelated loop) where the draft extends it at its use** (weapon_supply_main04 0x37c010): declare it `int` and assign `dir = (short)Dir_get(...)`. In the same function, the second search loop reused the first loop's `i`/`p` locals and `pPoint += sel` replaced a fresh `p = &pPoint[sel]`. Each of those fixed one pair of swapped saved registers (82% -> exact).
- **`lui aN,hi; addiu aN,aN,lo` where the draft has `lui; ori` for an address constant passed to a call** (classTITLE_TASK::task_exit 0x13f9c0): the argument is a function symbol, not a number. Declare the function (`void Game_main(void);`, defsym `Game_main__Fv=0x144150`) and pass `(void *)Game_main`. In the same function a `default:` that shares the last case's body gives the `b` to that body after the compare chain (compare order 3,12,11,9,2 = source order 2,9,11,12,3/default).
- **`jal` with `div.s $f12,...` in its delay slot (and the `cvt.s.w` pair just before the `jal`) where the draft emits `div.s; jal; nop`, plus unfilled conditional-branch delay slots elsewhere in the function** (classHIT_MAN::hit_check_main 0x172550, 45 words -> exact): the int-to-float conversions of the float argument are `Vu0IntToFloat(cnt) / Vu0IntToFloat(max)`, not `(float)cnt / (float)max`. The same change also brought back retail's branch delay-slot filling across the whole function. Seen before in smooth_walk_blend_l (0x33a080); grep retail for a `jal` followed by `div.s` to find more.
- **Unreachable block kept after an unconditional `b` that reads through address 0 (`lbu v0,1(zero)`), with stores that look like a real init** (efc0900_sandsmoke_init 0x1cf520): MWCC keeps the dead arm of an inlined `if (pHead) {...} else {...}` when the inline is called with a constant null pointer. Write the else path as a call to that inline with `0` (`col_anm_init(&mAnm, 0, 0)`, body copied from the `if (pHead)` arm of set_efc_set_color_animation 0x176e80). In the same function `x / (unsigned char)p->m` swapped the dividend and divisor registers to retail's.
- **Per-channel colour scale with `andi 0xff` on the loaded byte before `mtc1` and on the result before `sb`** (efc_col_set 0x3f7270, 49 words -> exact): `val = mMul[type].mR * Vu0IntToFloat(pEfc->mR);`. The helper alone fixed 47 of 49 words and made `#pragma opt_common_subs off` unnecessary. In the same function `work_no >= 2` (not `> 1`) gave retail's `sltiu v1` (`> 1` gives `sltiu at`).
- **Two saved registers swapped between a parameter copy and a local (`move s0,a3` vs `move s4,a3`) after declorder and shuffle find nothing** (classVRAM::tex_trans_set 0x12ebc0, 18 words -> exact): check the README's `## DWARF locals` list and rewrite the function with exactly those locals, in that order (here `pTtrwk, v_adrs, width, height, pPixcel, nTrans`, with `pPixcel = (unsigned char *)pPixcel_data` taken first). Helper locals that DWARF does not list (pTi_head, kind, the list walker) go in an inner block. Shuffle cannot find this, because it never adds the copy of the parameter.
- **A DWARF local whose first-use register is the loaded base (`pData t3` = the `lw t3,20(t5)` of `pGroup->mpData`), with the indexed address in another register and `addu t3,a0,t3` (base first) for the relocation add** (Mod_mapping 0x222920, 6 words -> exact): `pData = (unsigned int *)pGroup->mpData; pData[i] = (unsigned int)((char *)pMod + pData[i]);`. `pData = mpData + i*4` puts the address in pData's register, and `*p + (unsigned)pMod` gives `addu t3,t3,a0`. dwarfregs' `moved` line for pData pointed at it.
