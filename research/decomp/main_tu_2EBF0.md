# src/main/tu_2EBF0 — Unk_80002AC8, a set of tiled textures on the device's resource list

## Summary
- Purpose: `Unk_80002AC8`, a render-device resource (`Unk_80024F30`, seg2 base with vtable
  `_vt.12Unk_800BCE78` in `tu_E8FD0`) holding `count` tiled textures (`Unk_80002A78`, tu_2DC10's
  `TiledSurface`). The device calls slot 3 to release resources and slot 4 to recreate them
  (`GolRenderDevice::vfunc1/vfunc2`, tu_25B30); slot 5 reloads every texture whose flags have
  bit 0; slot 9 returns texture i. The base's slot 7 (`func_80121058`) registers the set with
  a device (`GolRenderDevice::func_8002675C`, list 3) and sets `count`.
- Data owned: `.rodata` `""` (`D_80002AC0`, literal) and `_vt.12Unk_80002AC8` (9 slots; the C
  emits both), then junk (`pad/main_80002B18`: in us the junk starts with `0, func_801221F8`,
  which looks like a tenth slot; pal has text there). `.data` `D_80072BF0` (`-1`): the heap the
  array is allocated from, set by `func_8002DFF0` (called from `tu_7FE0`).
- Types: `Unk_80002AC8` (`include/types/unk_80002AC8.h`); `Unk_80002A78` (tu_2DC10's subclass,
  declared in `tiled_surface.h` so `new[]`/`delete[]` compile here).
- Versions: identical code; the junk after the vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002DFF0` | sets the heap id `D_80072BF0` | `tu_7FE0` | matching | static `SetHeap` |
| `func_8002DFFC` | slot 6: calls the base's `func_8012110C` | vtable | matching | |
| `func_8002E018` | slot 5: `vfunc7` (reset/reload) on every texture with flag 1 | vtable | matching | |
| `func_8002E0A0` | slot 9: texture i | vtable | matching | |
| `func_8002E0C0` | slot 3: `delete[]` the textures, then the base's slot 3 (`func_8012100C`) | vtable, dtor | matching | |
| `func_8002E154` | slot 4: `new Unk_80002A78[count]` on heap `D_80072BF0` | vtable | matching | |
| `_._12Unk_80002AC8` | destructor | vtable | NON_MATCHING tier 2 (seg2 base dtor) | |
| `__12Unk_80002AC8` | constructor | | NON_MATCHING tier 2 (seg2 base ctor) | |

## Open questions
- What the set is used for (seg2 callers); slots 6 and 8 of the base.

## Reported to the coordinator
- `Unk_80024F30` (in W4's `gol_render_device.h`, methods in seg2 `tu_E8FD0`): it is the seg2
  class with vtable `_vt.12Unk_800BCE78` (ctor `__12Unk_800BCE78`, dtor `_._12Unk_800BCE78`): `unk14` is a
  count it sets, slot 3 is `func_8012100C`, slots 5/6 are empty `void` (`func_80121004`,
  `func_80120FFC`), slot 7 is `func_80121058(GolRenderDevice*, u32 count)`, slot 8
  `func_80120BF0`, slot 9 pure (item i). `Unk_80002AC8` stands in for this with overrides that
  carry the base's labels; with the base modelled, the ctor/dtor drafts match.
- `Unk_80002A78` (W2, tu_2DC10) declared in `include/types/surface/tiled_surface.h`: extend it
  there rather than adding a second definition.
