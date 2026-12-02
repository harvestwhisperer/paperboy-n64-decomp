# src/main/tu_3AF40 — Unk_800037A8, a texture with an RGBA5551 palette (paperboy-n64 `Echidna`)

## Summary
- Purpose: `GolTexture` subclass with an embedded palette `Unk_80002CF8` (`tu_313F0`) at 0x40:
  `vfunc14` allocates the pixel buffer (and the palette when the format has one), `vfunc15`
  frees both. `func_8003A340` sets its heap id `D_800740A0`.
- Data owned: `.rodata` `""` (literal), `_vt.12Unk_800037A8`. `.data` `D_800740A0` stays asm
  (the TU still has two asm functions).
- Types: `Unk_800037A8` in `include/types/unk_800037A8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003A340` | static: set the heap id | matching |
| `func_8003A34C` | `vfunc8`: the palette | matching |
| `func_8003A354` | `vfunc15`: free | matching |
| `func_8003A398` | `vfunc14`: allocate w×h at the format's depth | matching |
| `_._12Unk_800037A8` | destructor | matching |
| `func_8003A508` | static: get the heap id | matching |
| `func_8003A518` | stores a u16 at 0x34 (`GolTexture::unk34`) | asm (not in paperboy-n64) |
| `func_8003A520` | stores a u16 at 0x36 (`GolTexture::flags`) | asm (not in paperboy-n64) |

## Open questions
- `func_8003A518`/`func_8003A520` have no callers: setters emitted after the destructor, likely
  inline members of this class or `GolTexture` copies; their placement needs the emission rules.
