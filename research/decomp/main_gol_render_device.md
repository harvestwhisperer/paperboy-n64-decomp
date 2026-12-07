# src/main/gol_render_device — GolRenderDevice, the renderer base class

## Summary
- Purpose: `GolRenderDevice` (Lego Racers name, tentative): flags (0x00), the list of supported
  pixel formats (`unk2C` entries at `unk30`) and a cache of the last request (`unkC`..`unk24`),
  four lists of named resources (`unk34`..`unk40`, `GolTiledSurfaceSet`: a `GolNameTable` with a link),
  a 0xCC-byte block (`unk48`), up to three queued values (`unk118`/`unk120`). Slot 4 picks the
  closest supported format for a requested one (exact, then wider, then fallbacks); slots 41/42
  compute texture coordinates from an object's geometry through a lookup table (`gAcosTable`,
  probably `acosf` samples: the result is scaled by 1/π); most other slots are empty hooks for
  `N64RenderContext`.
- Data owned: `.rodata` ten float literals (`D_80001EA0`…`D_80001EC4`, scope `literal`) and
  `_vt.15GolRenderDevice` (68 slots).
- Types: `include/types/render/gol_render_device.h`; added `GolTiledSurfaceSet`, `Unk_8002699C`,
  `Unk_80025E7C` with `_Inner`, `_Item`, `_Geom` (paperboy-n64's local `ListNode`, `Renderer`,
  `Mover`, `Inner`, `MoverItem`, `MoverGeom`); `Vec3` is `Vec3f`.
- Calls `vec3_normalize`/`vec2_normalize` (paperboy-n64 `vec3_normalize`/`vec2_normalize`),
  declared in `src/main/math.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `destroyResources__15GolRenderDevice` | frees the format list, destroys every resource | dtor | matching | |
| `release__15GolRenderDevice` | `vfunc2`: releases the formats and every resource | vtable | matching | |
| `restore__15GolRenderDevice` | `vfunc1`: restores every resource | vtable | matching | |
| `findFormat__15GolRenderDeviceP16GolSurfaceFormatT1l` | `vfunc4`: best supported pixel format for a request | vtable | matching | |
| `drawModelEnvMapped__15GolRenderDeviceP14GolModelEntity`, `drawModelEnvMappedAxes__15GolRenderDeviceP14GolModelEntityP5Vec3fN22` | `vfunc41`, `vfunc42`: texture coordinates from geometry | vtable | matching | |
| `detachCamera__15GolRenderDevice`…`func_800264F4` | small slots: flags, queued values, size, hooks | vtable | matching | |
| `findMaterial__15GolRenderDevicePCc`…`addFontSet__15GolRenderDeviceP12GolFontTable` | find by name / unlink / push, for each of the four lists | | matching | |
| `_._15GolRenderDevice`, `__15GolRenderDevice` | destructor, constructor | | matching | |
| `func_8002692C`…`setNext__15GolRenderDeviceP15GolRenderDevice` | flag and field accessors | | matching | |

## Open questions
- `Unk_80025E7C` has its vptr at 0x30 and slot shapes like `GolWorldEntity` (slot 6 fills a
  result, 14/17 transform vectors) plus slots 23/24: probably a `GolWorldEntity` subclass.
- What the four resource lists hold (`GolModelMaterialTable` looks materials up in `unk38`).

## Reported to the coordinator
- Names: `vec3_normalize` → `vec3_normalize`, `vec2_normalize` → `vec2_normalize` (tentative,
  paperboy-n64; `include/types/vector.h` already declares `vec3_normalize`, which no atlas row has).
