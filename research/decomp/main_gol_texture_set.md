# src/main/gol_texture_set — GolTextureSet, the texture table (`.tdb`)

## Summary
- Purpose: `GolTextureSet`, an abstract named table of `GolTexture`s registered on
  `GolRenderDevice`'s `unk34` list (the list `findTexture__15GolRenderDevicePCc` searches by name). Set up three
  ways: from a `.tdb` binary or text file (`vfunc8`), from an image source interface
  (`vfunc9`, `GolTextureSource`), or with a bare count (`vfunc10`). The subclass allocates the
  textures (`vfunc6`), creates texture i's surface (`vfunc7`) and returns texture i (`vfunc11`);
  `N64TextureSet` (`n64_texture_set`) is the one in main.
- File format: `0x27 [count] { 0x27 <name> { tokens } ... }`; per texture: 0x28 flag 4, 0x29
  `<int>` (→ `unk34`, flag 1), 0x2A flag 8 (clears 0x10: image from `gBmpReader`), 0x2B flag
  0x10 (clears 8: image from `gTgaReader`), 0x2C `<r> <g> <b>` (→ `unk30`, flag 0x20), 0x2D
  flag 0x100, 0x2E flag 0x200; every texture gets flag 0x800. A name already on the device's
  list is not added again (the texture's name is cleared).
- `loadImages__13GolTextureSet` loads the images: from the source interface (with the device's surface format
  for the texture, `GolRenderDevice::vfunc4`, flags 0x40 when `vfunc68`, 0x80 when flag 0x20 and
  device flag 0x200), else from the image file named by each texture (`GolImgFile::vfunc3`,
  `GolTexture::vfunc16`). Skips textures with surface flag `unk22 & 1`. Runs at load when
  `gTextureSetLoadImages` is set (initially 1; `TextureSet_SetLoadImages`, called from seg3 `world`).
- Strings: `""` (assert), `".tdb"`.
- Data owned: `.rodata` `""`, `".tdb"` (literals), `jtbl_80002300`, the local copy of
  `_vt.19GolTextureSetParser` (the text parser), `_vt.13GolTextureSet`; `.data` `gTextureSetLoadImages` then
  padding (`pad/main_80070B84`).
- Types: `GolTextureSet` (`include/types/gol_texture_set.h`, `#pragma interface`, this TU the
  implementation), `GolTextureSource` and `GolTextureSource_Info` (`include/types/gol_texture_source.h`),
  `GolTextureSetParser` (`include/types/gol_text_parser.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__13GolTextureSetP15GolRenderDevicePCcl` | `vfunc8(device, name, binary)`: load a `.tdb` | vtable | matching | |
| `loadImages__13GolTextureSet` | load the texture images | `vfunc8`/`vfunc9`, `n64_texture_set` | matching | |
| `TextureSet_SetLoadImages` | set `gTextureSetLoadImages` | seg3 | matching | |
| `restore__13GolTextureSet`, `release__13GolTextureSet` | `vfunc5`, `vfunc4`: empty | vtable | matching | |
| `clear__13GolTextureSet` | `vfunc3`: unregister from the device, clear the names | vtable, dtor | matching | |
| `setup__13GolTextureSetP15GolRenderDeviceUl` | `vfunc10(device, count)` | vtable | matching | |
| `loadFromSource__13GolTextureSetP15GolRenderDeviceP16GolTextureSourceUl` | `vfunc9(device, source, count)` | vtable | matching | |
| `_._13GolTextureSet`, `__13GolTextureSet` | destructor, constructor | `n64_texture_set` | matching | |
| `_._19GolTextureSetParser` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `hasDevice__13GolTextureSet`…`setNext__13GolTextureSetP13GolTextureSet` | inline accessors: has device, texture by name, count, next, set next | (none) | matching (inline) | |

## Open questions
- `GolTiledSurfaceSet` (`gol_render_device.h`) is the type of all four device lists, but its slots
  6-8 cannot be this class's (slot 8 here takes three arguments; the `unk40` list's slot 8 is
  called with none). The common part is `GolNameTable` + device (0xC) + next (0x10).

## Reported to the coordinator
- `GolTiledSurfaceSet`: split into a list-node base (`GolNameTable`, `GolRenderDevice* device` at
  0xC, `next` at 0x10, `vfunc4`/`vfunc5`) and per-list subclasses; `GolTextureSet` is the
  `unk34` list's. Worked around here: `GolTextureSet` derives from `GolNameTable` with the same
  prefix and is cast to `GolTiledSurfaceSet*` for `addTextureSet__15GolRenderDeviceP13GolTextureSet`/`removeTextureSet__15GolRenderDeviceP13GolTextureSet`.
