# src/seg3/movie_set — the `.cdb` movie set (GolMovieSet)

## Summary
- Purpose: a movie set (`.cdb`, binary or text): the names of the worlds its movies play in
  (token 0x28; the platform makes each world, `N64Platform::vfunc2`, and loads it by name,
  `World::vfunc6`) and the movies (token 0x27), named in the set's own name table
  (`GolNameTable` base). Finders look models (0xB0), jointed models (0xBC), bsp models (0xC8)
  and cameras (0xE0) up by name in every world's name tables; `getMafTrack__11GolMovieSetUlUlUl`/`getMaf__11GolMovieSetUlUl`
  reach a world's `.maf` resources and tracks, `getBillboard__11GolMovieSetUlUl` its billboards. `listener` gets
  every event start/stop (the cinema sets it to its player). Used by cinema_state (`PBOY.CDB` /
  `PGRL.CDB`).
- Strings: `""`, ".cdb".
- Data owned: `.rodata` `""`, ".cdb", `D_8012CA50` (local vtable copy of the text parser
  `GolMovieSetTextParser`), `_vt.11GolMovieSet` (the vtable), 1.0f; `.data` `gMovieSetHeapId` (heap id, setter
  `MovieSet_SetHeapId`).
- Types: `GolMovieSet` (`include/types/gol_movie_set.h`), `GolMovieSetTextParser` (a leaf text parser,
  `include/types/gol_text_parser.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl` | load | NON_MATCHING tier 1: matches; the parser's local vtable copy and implicit destructor need their names | |
| `clear__11GolMovieSet` | `vfunc3`: free | matching | |
| `readMovies__11GolMovieSetP13GolFileParser` | read the movies | NON_MATCHING tier 2 (loop shape); its `""` is load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl's | |
| `MovieSet_SetHeapId` | heap id setter | matching | |
| `setAspect__11GolMovieSetf` | `World::setAspect__5Worldf(x)` on every world | matching | |
| `getMafTrack__11GolMovieSetUlUlUl`, `getMaf__11GolMovieSetUlUl`, `getBillboard__11GolMovieSetUlUl` | a world's `.maf` track / `.maf` / billboard | matching | |
| `findBspModel__11GolMovieSetPCc`, `findJointedModel__11GolMovieSetPCc`, `findModel__11GolMovieSetPCc`, `findCamera__11GolMovieSetPCc` | bsp model / jointed model / model / camera by name | matching | |
| `loadWorlds__11GolMovieSetl` | make and load the worlds | matching | |
| `readWorldNames__11GolMovieSetP13GolFileParser` | read the worlds' names | NON_MATCHING tier 1: matches; its `""` is load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl's | |
| `reset__11GolMovieSet` | clear | matching | |
| `_._11GolMovieSet` | destructor | NON_MATCHING tier 1: matches, needs its name | `_._11GolMovieSet` |
| `__11GolMovieSet` | constructor | matching (`asm` label) | `__11GolMovieSet` |
| `func_80142DC0` | the text parser's implicit destructor (local copy) | asm (compiler-made) | `_._12Unk_8012CA50` (static) |
| `getWorld__11GolMovieSetUl`…`isLoaded__11GolMovieSet` | accessors (world, world count, listener, movie by name/index, movie count, loaded) | matching | |

## Open questions
- The world name tables at 0xA4..0xEB of `World` (six `GolNameTable`s) are not in W2's
  header on master: reached through `worldTable(w, offset)` (a cast) until they are.
- Emission: the ROM's `.rodata` has the vtables before the 1.0f of `loadWorlds__11GolMovieSetl`; with both
  vtables stubs placed after `load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl` the order holds. A whole-TU build needs the inline
  tail (`#pragma implementation`) once the placeholders are named.

## Reported to the coordinator
- Class: the vtable is `_vt.11GolMovieSet`, so by the rule the class is `GolMovieSet` (pass 5 named it
  `GolMovieSet` after its constructor).
- Renames: `_vt.11GolMovieSet -> _vt.11GolMovieSet`, `_._11GolMovieSet -> _._11GolMovieSet`,
  `__11GolMovieSet -> __11GolMovieSet`, `D_8012CA50 -> _vt.12Unk_8012CA50` (static),
  `func_80142DC0 -> _._12Unk_8012CA50` (static).
- `World::vfunc6() -> vfunc6(GolRenderDevice*, const char*, s32, f32)` (W2's class; the ROM
  passes device, name, binary, 1.0f); added `World::setAspect__5Worldf(f32)`.
- Needed from W2: `World` 0xA4..0xEB as six `GolNameTable`s (models 0xB0, jointed models
  0xBC, bsp models 0xC8, cameras 0xE0).
