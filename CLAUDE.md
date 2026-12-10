# Agent instructions: Shadow of Rome decomp

Byte-matching decompilation of SLES_529.50 (PS2) with CodeWarrior 3.0b50 (`build/toolchains/mwcps2-3.0b50-030527`).

Read these before matching anything:

- `TOOLS.md`: the loop for one function, every tool in `tools/` (including
  `rank.py`, `kit.py`, `unitflags.py`, `pragma_sweep.py`, `dwarfregs.py`, `twopass.py`, `declorder.py`, `propagate.py`, `semdiff.py`, `families.py`, `skeleton.py`, `autodraft.py`, `inline_miner.py`, `climb.py`, `flywheel.py`, `unregistered.py`, `helper_scan.py`, `regalloc.py`,
  `flag_sweep.py`, `regtrace.py`, `schedtrace.py`, `shuffle.py`, `siblings.py`, `blame.py`, `asm_probe.py`,
  `types_harvest.py`), the group
  helper scripts, and the matching tricks by symptom. Check it before
  writing a throwaway script; the tool probably exists.
- `HANDOFF.md`: short workflow for moving a function to C.
- `PARALLEL.md`: rules when several sessions share this folder (who runs the
  gate and commits, staging folders, shared headers).

Hard rules: never hand-edit `config/retail-functions.json` (register through
`finalize.py --no-gate --no-docs` or `register_function.py`); never change an
existing helper in `src/include/vu0.h`; only the group1 session runs the gate
and commits. Run commands from `decomp/` with `python -B`.

No inline asm outside `src/include/vu0.h` helpers, not even `asm("nop")`
filler: `finalize.py` refuses such a source and the gate's `asm_check.py`
step fails on any new one. The 113 registered before 2026-12-05
(`config/asm-in-c.json`, listed in `build/asm_audit.md`) stay registered but
count as "C with inline asm", apart from clean C in STATUS.md/README.md.

Exception (user decision, 2026-12-10): the compiler intrinsic `__I_nop()`
(one nop per call, not an `asm` statement) is allowed as clean C, only for the
nop-bodied delay loops of Cms_SysInit (0x281870) and CpCheckEE_IOPComEnd
(0x148130), and the three loop nops of Clear_mem (0x1d72c0, 2026-12-10),
where the retail line table has one source line per nop.

When you find a new trick, add it to `TOOLS.md` section 6 under its symptom
(or tell the group1 session to), and park unfinished functions in your
group's near-miss ledger (`build/<group>/near*miss*.txt`, one line with
`0xADDR name N words: ... Source build/...`) so `tools/shuffle.py batch`
can pick them up.
