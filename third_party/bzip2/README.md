# decompress (0x2a13c0): third-party, not reproducible with our compilers

`BZ2_decompress` from the bzip2 library (9,568 bytes). saeid decided on
2026-12-07 to count it as done, with a caveat. It is listed in
`config/third-party.json` and reported in its own row in STATUS.md, never
as clean C.

- The C logic is fully recovered. `2a13c0_decompress.cpp` is the closest
  draft: the right size, and 15 words off under mwcps2 3.0.1-020123, the
  compiler that matches the 13 other bzip2 functions with plain source.
- The leftover words are addu operand order and `addiu v0,v0,0` sites,
  where retail hoists a loop-invariant base inside the case-in-loop state
  machine. None of the 24 compilers or flag sets we have does that, so the
  library object was most likely built with a compiler version we don't
  have (see build/fable/near_misses.txt).
- The draft still has one `asm("nop")` filler (line 591), so it is not
  clean C even at 15 words. A plain draft without it is 916 words off.
- It sits outside src/ and is not in config/retail-functions.json, so no
  build compiles it. Nothing in the build changes: 0x2a13c0 stays out of
  the C manifest exactly as before.

Rebuild and compare: `python -B third_party/bzip2/build.py`
(`COMP=<toolchain folder>` picks another compiler).
