# src/main/tu_3BBA0 — Unk_80003978, the 16-byte-vertex array base (paperboy-n64 `Marsupial`)

## Summary
- Purpose: `GdbVertexArray` subclass with an array of `Unk_80003978_Vertex` (0x0C) and a saved
  copy of the colours (0x14, flag 0x10): `vfunc14` saves the colours once and writes them back
  shifted and offset per channel (a `PotorooTruffle` adjustment, clamped at 255); `vfunc15`
  restores them. `func_8003B1B4` sets the vertex arrays' heap id `D_800740B0` (`tu_3B130`).
- Data owned: `.rodata` `""` (literal), `_vt.12Unk_80003978`, junk after (`pad/main_800039F8`).
- Types: `Unk_80003978`, `Unk_80003978_Vertex` in `include/types/unk_80003978.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003AFA0` | `vfunc14`: apply a colour adjustment | matching |
| `func_8003B144` | `vfunc15`: restore the colours | matching |
| `func_8003B1B4` | static: set the heap id | matching |
| `func_8003B1C0` | `vfunc4`: free the colour copy | matching |
| `_._12Unk_80003978` | destructor | matching |
| `__12Unk_80003978` | constructor | matching |
| `func_8003B284` | vertex i | matching |
| `func_8003B294` | count | matching |
| `func_8003B2A0` | count != 0 | matching |
