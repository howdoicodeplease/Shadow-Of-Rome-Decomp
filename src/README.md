# Recovered sources

This directory holds the C++ recovered from `SLES_529.50` and, where marked,
the hand-written reconstructions. Everything here compiles with
`mwccps2.exe` 3.0 (2001-11-26) and is checked against the retail executable by
`decomp/tools/metrics.py --verify`.

## Layout

```
decomp/src/
  include/
    recovered_types.h   137 classes emitted from DWARF, sizes asserted
    symbols.h           literal addresses used by recovered code, with users
    class_print.h       hand-written declarations for the four hand reconstructions
  layout_checks.cpp     hand-written size/offset assertions
  <translation unit>/   one directory per retail translation unit
    <function>.cpp      one recovered function per file
```

The directory names match the DWARF compilation unit (`c_emnpc_core.cpp` becomes
`c_emnpc_core/`). Each function is a separate file because the verifier compiles
and links it in isolation at its retail address; that is also why the files are
small and self-contained.

## What the sources are

- **Generated** files carry a header comment beginning `// Recovered from …`
  with the address, size, linkage name, return type and the retail stores. The
  body is recovered from the instruction sequence, not from source.
- **Hand-written** files (`c_print.cpp`, `c_adj_scr_man.cpp`, `em49.cpp`,
  `ctrl0e.cpp`) were written by reading the disassembly.
- **Partial** functions compile to a different sequence than retail. They are
  listed by address in `decomp/README.md` and `decomp/STATUS.md`; their bodies
  are semantically correct but the original compiler scheduled them differently.

## Reading the code

Three conventions are worth knowing before editing:

1. **Typed casts through members** such as `*(unsigned int*)&mRno0 = 2` appear
   where the debug data records a narrower member than the access, or flattens
   an anonymous union into the class. Replacing the cast with a properly typed
   field is the natural cleanup, but it will change the generated code.
2. **Literal addresses** such as `*(unsigned char*)0x4FF574` are absolute
   objects the debug data does not name. `include/symbols.h` lists each address
   with the functions that use it; attach a real name and type there.
3. **`_dwarf_anon_<offset>`** type names are unnamed aggregates the DWARF record
   points at. They are complete but anonymous in the original source.

## Building and checking

```powershell
$mw = 'decomp\build\toolchains\3.0-011126\mwccps2.exe'
& $mw -c -O3 -cwd include -Isrc -o build\one.o src\c_emnpc_core\move_start.cpp
python decomp/tools/compile_all.py        # compile every recovered source
python decomp/tools/metrics.py SLES_529.50 --verify   # rebuild and compare all
```

`compile_all.py` only proves the sources compile; `metrics.py --verify` is the
one that proves they match.

## Editing safely

- After changing a source, run `metrics.py --verify`. A regression there is the
  only thing that matters: the loss detector reports any previously verified
  range that no longer builds or matches.
- Do not edit files under `decomp/build/` by hand; they are outputs.
- Regenerating with `derive_stores.py` overwrites the generated sources, so keep
  hand edits in files without the `// Recovered from` marker or in the
  hand-written files listed above.
