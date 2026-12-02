# src/main/tu_D730 — Unk_80000B78, the game's GolApp (paperboy-n64 `StructYY`)

## Summary
- Purpose: the game's application class (`GolApp` subclass): opens the LJAM archive in ROM
  (`jam_ROM_START`..`romfill_ROM_START`) as its file source, creates the draw state through
  its embedded `Unk_80003278` (`unk70`), sets up the display mode (`vfunc9`: flags from
  `osTvType`, then `unk70->vfunc4`), starts and polls the controllers (`N64ControllerSystem` at
  0xD0E8, with the draw state's scheduler at `unk70 + 0x20`), and times frames (`vfunc12`:
  `osGetTime` delta / 46875 = ticks, capped by `unk94`).
- Data owned: `.rodata` `""` (literal, `D_80000B70`), `_vt.12Unk_80000B78`, the compiler's local
  copy of `_vt.12Unk_80000BF8` (static); `.bss` `D_80079460` (a static object built by
  `func_8000CB30`: an `Unk_80003278` vptr then an `Unk_800025D0` at +8).
- Types: `Unk_80000B78`, `Unk_80000BF8` (destructor now inline in the class, which makes the
  local vtable/destructor copies) in `include/types/app.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8000CB30` | builds the static `D_80079460` (global constructor) | asm |
| `func_8000CB60` | destroys it (global destructor) | asm |
| `func_8000CB9C` | `vfunc14`: display flags | matching |
| `func_8000CBE4` | `vfunc13`: the controller system | matching |
| `func_8000CBF0` | `vfunc12`: frame timing, controller poll | matching |
| `func_8000CCA8` | `vfunc11`: nothing | matching |
| `func_8000CCB0` | `vfunc9`: set the display mode | matching |
| `func_8000CDD8` | opens the ROM archive | matching |
| `func_8000CE78` | `vfunc5`: forget the draw state | matching |
| `func_8000CE84` | `vfunc4`: get the draw state from `inner` | matching |
| `func_8000CEB4` | `vfunc7`: controllers shutdown | matching |
| `func_8000CED4` | `vfunc6`: controllers start | matching |
| `func_8000CF00` | `vfunc3`: close | matching |
| `func_8000CF38` | `vfunc10`: release the display | matching |
| `func_8000CF9C` | `vfunc2`: open | matching |
| `_._12Unk_80000B78` | destructor | matching |
| `__12Unk_80000B78` | constructor | matching |
| `_._12Unk_80000BF8` | local copy of `Unk_80000BF8`'s inline destructor | matching |

## Open questions
- `Unk_80003278` is larger than its header says: `func_80039420` (its `vfunc1`, declared void)
  returns `this + 8`, the `Unk_800025D0` that `Unk_80000B78` and `D_80079460` hold right after
  it. `inner` and `subA8` are likely one member. Declared for now as an `extern "C"` function in
  `src/main/tu_39890.h`.
- The draw state behind `unk70` is an `Unk_800025D0` (a `GolCommonDrawState`): `+0x1C` is its
  render device (vtable at 0x12C), `+0x20` its scheduler; `GolApp::unk70` is typed
  `Unk_8000C780*`, so the code casts.
- The global constructor/destructor come first in `.text`. Pass 2 read them as a TU of their own
  (`Unk_80003278 D_80079460;` alone, ROM 0xD730-0xD79C). Pass 3: no cut. 0xD79C is not
  16-aligned, and every object here starts on 16 bytes (each object's `.ctors` entry is
  padded to 16 bytes with junk too, `link/main_ctors`). The likelier reading: one TU whose
  methods are all deferred (in-class or `inline`): the static init comes first, then the
  bodies in reverse order of definition (ctor, dtor, vfunc2, vfunc10, vfunc3, vfunc6, vfunc7,
  vfunc4, vfunc5, `func_8000CDD8`, vfunc9, vfunc11..14, close to declaration order), then the
  local copy of `Unk_80000BF8`'s destructor. Writing it so needs the methods' real names (an
  inline method with an asm label is never emitted) or a `#pragma interface` header of its
  own; and the static pair still comes out destructor-first (`main_tu_8260.md`), so it stays asm.
