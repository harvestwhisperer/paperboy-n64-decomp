# src/main/n64_app — N64App, the game's GolApp (paperboy-n64 `StructYY`)

## Summary
- Purpose: the game's application class (`GolApp` subclass): opens the LJAM archive in ROM
  (`jam_ROM_START`..`romfill_ROM_START`) as its file source, creates the draw state through
  its embedded `N64Platform` (`unk70`), sets up the display mode (`vfunc9`: flags from
  `osTvType`, then `unk70->vfunc4`), starts and polls the controllers (`N64ControllerSystem` at
  0xD0E8, with the draw state's scheduler at `unk70 + 0x20`), and times frames (`vfunc12`:
  `osGetTime` delta / 46875 = ticks, capped by `unk94`).
- Data owned: `.rodata` `""` (literal, `D_80000B70`), `_vt.6N64App`, the compiler's local
  copy of `_vt.11GolPlatform` (static); `.bss` `gN64Platform` (a static object built by
  `_GLOBAL_.I.src_main_n64_app.cpp`: an `N64Platform` vptr then an `N64DrawState` at +8).
- Types: `N64App`, `GolPlatform` (destructor now inline in the class, which makes the
  local vtable/destructor copies) in `include/types/app.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `_GLOBAL_.I.src_main_n64_app.cpp` | builds the static `gN64Platform` (global constructor) | NON_MATCHING tier 1 (order only; see below) |
| `_GLOBAL_.D.src_main_n64_app.cpp` | destroys it (global destructor) | NON_MATCHING tier 1 (order only) |
| `getVideoFlags__6N64Appl` | `vfunc14`: display flags | matching |
| `getControllerSystem__6N64App` | `vfunc13`: the controller system | matching |
| `updateFrame__6N64AppPv` | `vfunc12`: frame timing, controller poll | matching |
| `func_8000CCA8` | `vfunc11`: nothing | matching |
| `openDisplay__6N64Appllll` | `vfunc9`: set the display mode | matching |
| `openRomArchive__6N64App` | opens the ROM archive | matching |
| `releaseDrawState__6N64App` | `vfunc5`: forget the draw state | matching |
| `createDrawState__6N64App` | `vfunc4`: get the draw state from `inner` | matching |
| `stopControllers__6N64App` | `vfunc7`: controllers shutdown | matching |
| `startControllers__6N64App` | `vfunc6`: controllers start | matching |
| `close__6N64App` | `vfunc3`: close | matching |
| `closeDisplay__6N64App` | `vfunc10`: release the display | matching |
| `open__6N64AppPCcl` | `vfunc2`: open | matching |
| `_._6N64App` | destructor | matching |
| `__6N64App` | constructor | matching |
| `_._11GolPlatform` | local copy of `GolPlatform`'s inline destructor | matching |

## Open questions
- `N64Platform` is larger than its header says: `getDrawState__11N64Platform` (its `vfunc1`, declared void)
  returns `this + 8`, the `N64DrawState` that `N64App` and `gN64Platform` hold right after
  it. `inner` and `subA8` are likely one member. Declared for now as an `extern "C"` function in
  `src/main/n64_platform.h`.
- The draw state behind `unk70` is an `N64DrawState` (a `GolCommonDrawState`): `+0x1C` is its
  render device (vtable at 0x12C), `+0x20` its scheduler; `GolApp::unk70` is typed
  `Unk_8000C780*`, so the code casts.
- The global constructor/destructor come first in `.text`. Pass 2 read them as a TU of their own
  (`N64Platform gN64Platform;` alone, ROM 0xD730-0xD79C). Pass 3: no cut. 0xD79C is not
  16-aligned, and every object here starts on 16 bytes (each object's `.ctors` entry is
  padded to 16 bytes with junk too, `link/main_ctors`). The likelier reading: one TU whose
  methods are all deferred (in-class or `inline`): the static init comes first, then the
  bodies in reverse order of definition (ctor, dtor, vfunc2, vfunc10, vfunc3, vfunc6, vfunc7,
  vfunc4, vfunc5, `openRomArchive__6N64App`, vfunc9, vfunc11..14, close to declaration order), then the
  local copy of `GolPlatform`'s destructor. Writing it so needs the methods' real names (an
  inline method with an asm label is never emitted) or a `#pragma interface` header of its
  own; and the static pair still comes out destructor-first (`main_game_main.md`), so it stays asm.
- Pass 8: the reading above is right, and the deferral is `-O3` (`-finline-functions`), not
  inline declarations: compiled `-O3` with `static N64Platform gN64Platform;` and the methods in
  source order ctor, dtor, `open`, `closeDisplay`, `close`, `startControllers`,
  `stopControllers`, `createDrawState`, `releaseDrawState`, `openRomArchive`, `openDisplay`,
  `vfunc11`, `updateFrame`, `getControllerSystem`, `getVideoFlags` (near declaration order), the
  whole TU comes out in the ROM's order and all 18 functions match, the static pair included.
  Done in the pass 8 merge: the Makefile's `O3_SRCS` builds this file `-O3`, the source is in
  the reverse of the ROM's order, and the TU matches whole. The global is `static` (a plain
  global goes to `.data`), so the compiler names the pair after the source file
  (`_GLOBAL_.I.src_main_n64_app.cpp`); the object's `.bss` ends 8 bytes before boot's
  (`pad/main_800864A8`).
