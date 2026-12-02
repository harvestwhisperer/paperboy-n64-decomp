# src/main/tu_2EEA0 — Unk_80002B30, vertex array with position, UV and colour (paperboy-n64 `Bettong`)

## Summary
- Purpose: a `GdbVertexArray` subclass through `Unk_80003978` (`tu_3BBA0`) whose 16-byte
  vertices (`Unk_80003978_Vertex`) hold an s16 position, s16 UVs scaled by 127·32 and an RGBA
  colour; `vfunc2` parses `[count] { x y z u v r g b a ... }` with `GolFileParser`; the other
  virtuals get/set positions, UVs and colours; normals are not stored (`vfunc8` returns zero,
  `vfunc12` ignores them). `unk2 = 1` marks the format.
- Data owned: `.rodata` `""` and `vfunc2`'s floats, `_vt.12Unk_80002B30`, then the deferred
  functions' floats (all literals). No `.data`.
- Types: `Unk_80002B30` in `include/types/unk_80002B30.h` (the destructor is implicit: its
  declaration was dropped from the header).
- Versions: identical.
- Emission: `vfunc2` is the only ordinary definition; the rest are `inline` in the .cpp, in
  reverse ROM order, so the compiler defers them after the vtable (their float literals follow
  the vtable in the ROM), and the implicit destructor comes last.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8002E2A0` | `vfunc2`: parse | matching |
| `func_8002E4F4` | `vfunc13`: set colour | matching |
| `func_8002E53C` | `vfunc12`: set normal (ignored) | matching |
| `func_8002E544` | `vfunc11`: set UV | matching |
| `func_8002E5A0` | `vfunc10`: set position | matching |
| `func_8002E5F0` | `vfunc9`: get colour | matching |
| `func_8002E638` | `vfunc8`: get normal (zero) | matching |
| `func_8002E648` | `vfunc7`: get UV | matching |
| `func_8002E6A0` | `vfunc6`: get position | matching |
| `func_8002E6F0` | `vfunc4`: free | matching |
| `func_8002E728` | `vfunc3`: allocate N vertices | matching |
| `__12Unk_80002B30` | constructor | matching |
| `_._12Unk_80002B30` | implicit destructor | matching |
