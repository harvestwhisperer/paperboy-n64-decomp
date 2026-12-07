# src/seg3/tu_FC110 — a screen fade

## Summary
- Purpose: `Unk_8013419C` (no vtable; named by its constructor), one fade of seg3's fade pool
  (tu_FC500): a quad over a camera's viewport (or the whole frame buffer) in a colour and
  material, whose alpha runs between opaque and clear over `duration` ticks.
- Strings: none. Data owned: the 1.0f, 1.0f, 255.0f of `func_80133DE0` (asm while it is
  parked), then linker junk.
- Types: `include/types/unk_8013419C.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80133DE0` | draws the fade: four vertices over the viewport, alpha `t * 255`, two triangles (GolRenderDevice::vfunc46/34/47) | FC500 | NON_MATCHING tier 2: the ROM passes vfunc34 a sixth argument (0) | |
| `func_80134044` | update(dt): counts down; flags it done at zero, stops it on the next update | FC500 | matching | |
| `func_801340B8` | stop: clears every field | FC500, here | matching | |
| `func_801340E0` | start(duration, fadeIn, material, camera) | FC500 | matching | |
| `func_80134114` | clears every field (the constructor's) | constructor | matching | |
| `func_8013413C` | stop (calls `func_801340B8`) | destructor, FC500 | matching | |
| `func_80134158` | destructor | FC500 (`delete[]`) | parked: matches; needs `_._12Unk_8013419C` | |
| `func_8013419C` | constructor | FC500 (`new[]`) | parked: matches; needs `__12Unk_8013419C` | |

## Open questions
- `GolRenderDevice::vfunc34` (the textured triangle) takes a sixth argument the main
  overriders ignore: both calls here pass 0 (`sw $zero, 0x14($sp)`). No C++ calls it yet.

## Reported to the coordinator
- Renames: `func_80134158 -> _._12Unk_8013419C`, `func_8013419C -> __12Unk_8013419C` (auto).
- `GolRenderDevice::vfunc34(v0, v1, v2, material)` -> add a sixth parameter (`s32`), in the
  overriders too (N64RenderContext, Unk_80003560): evidence `func_80133DE0`'s two calls.
