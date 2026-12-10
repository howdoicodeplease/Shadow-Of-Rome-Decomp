# Remaining functions: who takes what (2026-12-10)

**Update 17:20 UTC: 20 left.** Matched and committed since the split (gates
259-261): Set_obj_blur, emf2_think, debug_show_objectid, weapon_throw_spd_set,
entry_number, classPAD::open, pad_check. Two threads now work in parallel:

- **Fable thread 1 (hardest first)**: see the Claims section at the bottom.
  Everything it has not claimed there is free for the "easiest first" Fable
  thread. area043_prog is parked and free (notes: build/fable3/near_misses.txt).
- **Opus thread ("Match the easier remaining functions") holds**: 0x222dd0
  classMODEL_SCR::tag_make (6), 0x30f820 Cms_MovieDemux (8), 0x12e3a0
  Injection_clut (144), 0x148130 CpCheckEE_IOPComEnd (75) and 0x281870
  Cms_SysInit (197). The last two need four nops per delay loop; `__I_nop()`
  is approved by the user for these two functions only (see CLAUDE.md); try
  Cms_SysInit without the six pragma-off lines once the nops are in. Notes for
  all five: build/opus/near_misses.txt. Work in a folder of your own
  (not build/opus/<addr>, copy from it).
- The Fable thread runs the gate and commits. Opus thread: register with
  `finalize.py --no-gate --no-docs` (wrapper: `python -B build/fable3/fin.py
  ADDR SOURCE --no-gate --no-docs`) and message the Fable thread, or commit
  only your own src file + config/retail-functions.json if told to by the
  coordinator.
- New tricks from today are in TOOLS.md section 6 (search "classPAD::open",
  "Set_obj_blur", "emf2_think").

The tables below are the original split, kept for the notes.

27 functions are not in clean C (plus `decompress`, third-party, parked: needs
a compiler build we do not have). Words = best known diff of any draft
(`build/rank/RANK.md`). Notes for each are in the near-miss ledgers
(`build/*/near*miss*.txt`, `build/fable2/ledger.txt`).

Only the Fable thread registers, runs the gate and commits. Opus workers
build in `build/opus/<addr>/` and report exact builds back.

## Fable (hard: large, many words off, VU0 blocks, spilled locals)

| address | name | bytes | words | state |
|---|---|---:|---:|---|
| 0x3c5dd0 | classSHADOW::shadowpanel_draw | 3360 | 0 | DONE, src/c_shadow/3c5dd0_shadowpanel_draw.cpp |
| 0x3b0010 | classSALVO_CHECK::move | 3064 | 620 | build/fable2 ledger, logic complete, size 3032 |
| 0x215120 | disp_char_sub | 1880 | 180 | build/big10/215120t, one extra spill slot |
| 0x218f60 | set_data | 1360 | 122 | build/group2/218f60 |
| 0x151b10 | draw_entry_stencil_before | 1036 | 204 | build/group2/151b10 |
| 0x22c070 | Loop_SE_Manager | 1404 | 311 | build/small/22c070 |
| 0x156b50 | wall_adj | 2260 | ? | asm corpus only, no draft |
| 0x1508c0 | tag_make | 1456 | ? | no draft |
| 0x12f1d0 | classVRAM::alloc | 2776 | ? | spilled locals, no draft |
| 0x305530 | classWATER_SURFACE::move | 1028 | ? | hand-written VU0 loops |
| 0x221360 | shape_move_parts | 404 | ? | VU0 skinning |
| 0x2a13c0 | decompress | 9568 | 15 | deprioritised (compiler build) |
| 0x100008 | _start | 528 | - | crt0 assembly, not C; leave |
| 0x100220 | _root | 8 | - | crt0 assembly, not C; leave |

## Opus (less difficult: small, or few words off)

| address | name | bytes | words | state |
|---|---|---:|---:|---|
| 0x1a7520 | Set_obj_blur | 536 | 1 | build/group3/1a7520/best1.cpp, final `or` operand order |
| 0x12de60 | classPAD::open | 428 | 4 | build/group3/12de60, one temp a1 vs a2 |
| 0x222dd0 | classMODEL_SCR::tag_make | 1196 | 6 | build/small/222dd0 |
| 0x30f820 | Cms_MovieDemux | 460 | 8 | build/fable/30f820 |
| 0x3153d0 | area043_prog | 3256 | 11 | build/group2/3153d0 |
| 0x37ee40 | emf2_think | 2616 | 14 | build/group3/37ee40 |
| 0x2b7ea0 | debug_show_objectid | 2324 | 21 | build/group3/2b7ea0 |
| 0x1b54c0 | weapon_throw_spd_set | 1600 | 28 | build/group3/1b54c0, FPR colours |
| 0x209880 | classCOCKPIT::entry_number | 932 | 42 | build/group2/209880 |
| 0x148130 | CpCheckEE_IOPComEnd | 380 | 74 | build/big10/148130 |
| 0x12e3a0 | Injection_clut | 1188 | 158 | build/big10/12e3a0 |
| 0x3ec250 | pad_check | 1348 | 369 | build/autodraft/3ec250, never hand-written |
| 0x281870 | Cms_SysInit | 848 | ? | no draft |

## Claims (add a line before working a function; remove it when done or parked)

- Opus thread "easier remaining" (no active claim, 18:15 UTC): 0x156b50 wall_adj kit is at build/opus/156b50/KIT.md, closest matched sibling src/c_adj_scr/1548d0_wall_adj.cpp (classADJ_SCR_LINE, sim 0.5), no draft written; 0x305530 WATER_SURFACE::move has 13 `addi` (hand-written asm, likely not C-reachable). Parked 0x1508c0 classMODEL::tag_make first draft (348 words, build/opus/1508c0/d3.cpp, free to take). Done: 0x151b10 draw_entry_stencil_before EXACT (build/opus/151b10/exact.cpp + FINALIZE_CMD.txt, not registered yet). Looked at 0x221360 shape_move_parts: the whole body is hand-written asm (addi, unfilled nops, VU0 macro ops, t9/s2 use), not C-reachable under the no-asm rule. Parked (free to take, notes in build/opus/near_misses.txt): 0x222dd0 tag_make (6), 0x30f820 Cms_MovieDemux (8). Done: 0x148130 CpCheckEE_IOPComEnd (gate 262), 0x281870 Cms_SysInit (gate 263).
- Fable thread 2 (easiest first), 2026-12-10: no active claim. Done: 0x12f1d0 classVRAM::alloc (registered, src/c_vram/12f1d0_alloc.cpp, needs a gate run), 0x22c070 Loop_SE_Manager (gate 266), 0x3153d0 area043_prog. Parked and free, notes in build/fable4/near_misses.txt: 0x215120 disp_char_sub (104 words; build/fable4/215120/src.cpp), 0x30f820 Cms_MovieDemux (7; build/fable4/30f820/best7.cpp).
- Opus thread 2: 0x156b50 wall_adj DONE (exact, registered, src/c_adj_scr/156b50_wall_adj.cpp).
- 0x12f1d0 classVRAM::alloc: parked and free (Opus thread 3, 19:40 UTC). First full draft at 176 words, size exact (best176.cpp, notes build/opus3/near_misses.txt). Parked 0x222dd0 tag_make again (6, notes build/opus3/near_misses.txt). Done: 0x2fd770 classMAP::init (gate 266, DeepSeek source that was never registered).
- 0x1508c0 classMODEL::tag_make: parked and free by Opus thread 2 (331 words, build/opus2/1508c0/best331.cpp, notes in build/opus/near_misses.txt).
- 0x30f820 Cms_MovieDemux: Opus thread 2 had a short look (no gain, notes in build/opus/near_misses.txt), free.
- 0x12e3a0 Injection_clut: parked and free by Opus thread 2 (142 words, build/opus2/12e3a0/best142.cpp, notes in build/opus/near_misses.txt).
- Opus thread 4 (parked 2026-12-10, all free to take): 0x215120 disp_char_sub 96 (build/opus4/215120/best96.cpp), 0x30f820 Cms_MovieDemux 7, 0x1508c0 classMODEL::tag_make 263 words (build/opus4/1508c0/p1.cpp), 0x12e3a0 Injection_clut still 142; notes build/opus4/near_misses.txt. Done: 0x222dd0 classMODEL_SCR::tag_make (gate 268, outer do-while).
- 0x3c5dd0 shadowpanel_draw: DONE 2026-12-10 (exact, registered, gated, src/c_shadow/3c5dd0_shadowpanel_draw.cpp). The last pair closed with a `.set reorder` line at the start of the joint-loop asm helper (Vu0ApplyVf1YDiffLoop in vu0.h).
- 0x30f820 Cms_MovieDemux: parked and free again (Fable thread 2, 2026-12-10 19:50 UTC, still 7 words). Analysis of what pass 0 needs is the last 0x30f820 line of build/fable4/near_misses.txt.
- 0x12e3a0 Injection_clut: DONE 2026-12-10 (exact, registered, gated, src/c_vram/12e3a0_Injection_clut.cpp). Plain C: 8-bit body is `pixcel = p_width * h + w;` before the clut statement with a direct `pPixcel[pixcel]` store (no pix_set inline), and the 4-bit shift term is spelled `(h & 2) << 1`. Tricks in TOOLS.md section 6.
