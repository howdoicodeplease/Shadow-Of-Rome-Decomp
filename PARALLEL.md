# Working in parallel

Three sessions share this folder. The parked (asm-only) functions are split by
DWARF source file in `config/parallel-groups.json`. Each group has about 310
functions and 375 KB. A session works only on functions whose source file is
in its own group.

| Group | Main source files | Owner |
| --- | --- | --- |
| group1 | c_screfc, c_shadow, wep_opt, c_adj_scr, com_attack, com_damage, em31 ... | lead session: gate, docs, commits, permuter |
| group2 | c_efc03_src, c_cockpit, em43, c_weapon, c_motion_spline, pl_common, em22 ... | parallel session |
| group3 | c_effect_common, c_camera_ctrl, em2e, c_em_controller, c_prim, ctrl01, em00 ... | parallel session |

## Rules for shared files

1. **Staging.** Stage drafts in `src/_staging_<group>/`, never in a shared
   `_staging` folder, and remove only your own files.
2. **Scratch output.** Put scratch builds and scaffolds under
   `build/<group>/`.
3. **Registering.** Register only through `finalize.py --no-gate --no-docs`
   or `register_function.py`.
   - `register_function.py` takes `config/retail-functions.json.lock` around
     its read-modify-write, so concurrent registrations do not lose entries.
   - Never hand-edit the manifest.
4. **Gate, docs and git (group1 only).** Only the group1 session runs the
   full gate (`finalize.gate`), `update_docs` (which writes STATUS.md and
   README.md), and `git commit`.
   - The other sessions never run them. The gate rewrites
     `build/draft-coverage.json` and re-verifies everything.
   - They report their matched addresses in their thread instead.
5. **`src/include/vu0.h` is shared.**
   - You may add a new helper, which needs a `VU0_PORTABLE` C fallback.
   - Never change an existing one, because matched functions depend on its
     exact asm.
   - Announce any addition in your thread.
6. **Tools in `tools/`.** Do not change them during parallel work unless your
   thread says so first. If one changes, the group1 session re-runs the
   gate.
7. **Near misses and the permuter.**
   - The group1 session owns the permuter.
   - The near misses are in `build/near-miss-vu0/`: 0x1e6030, 0x158510,
     0x32e860, 0x32f220 and 0x1732c0.
   - group2 skips 0x1732c0, 0x32e860 and 0x32f220.
8. **Same-file builds.**
   - Functions listed by `tools/ipa_candidates.py` need their static helper
     in the same source.
   - Register them with `register_function.py --callee`. `finalize.py` does
     not support that yet.
