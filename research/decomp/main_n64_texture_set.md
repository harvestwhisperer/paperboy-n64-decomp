# src/main/n64_texture_set — N64TextureSet, the texture table with its own textures

## Summary
- Purpose: `N64TextureSet`, the `GolTextureSet` (`gol_texture_set`) that owns an array of
  `N64Texture` (a `GolTexture` with a palette, 0x4C bytes, `n64_offscreen_device`): `vfunc6` allocates
  them (heap `gTextureSetHeapId`), `vfunc7` creates texture i's surface (`GolTexture::vfunc14` with the
  device), `vfunc11` returns texture i, `vfunc3` destroys them. `vfunc4`/`vfunc5` are what
  `GolRenderDevice` calls on its `unk34` list when the display is lost and restored: release
  the surfaces of textures with `unk22 & 1` (`GolTexture::vfunc15`), then reload the images
  (`GolTextureSet::loadImages__13GolTextureSet`).
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal, `D_800034F0`), `_vt.13N64TextureSet`, junk
  (`pad/main_80003558`); `.data` `gTextureSetHeapId` (-1; `N64TextureSet_SetHeapId` sets it), padding
  (`pad/main_80074094`).
- Types: `N64TextureSet` (`include/types/n64_texture_set.h`, new).
- Versions: identical code (the junk after `.rodata` differs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `createTexture__13N64TextureSetlP16GolSurfaceFormatll` | `vfunc7(i, format, w, h)` | vtable | matching | |
| `getTexture__13N64TextureSetl` | `vfunc11(i)`: texture i | vtable | matching | |
| `N64TextureSet_SetHeapId` | set the heap id | `pak_note_name` | matching | |
| `clear__13N64TextureSet` | `vfunc3`: destroy the textures | vtable, dtor | matching | |
| `restore__13N64TextureSet` | `vfunc5`: reload the images | vtable | matching | |
| `release__13N64TextureSet` | `vfunc4`: release flagged textures' surfaces | vtable | matching | |
| `allocTextures__13N64TextureSet` | `vfunc6`: allocate the textures | vtable | matching | |
| `_._13N64TextureSet`, `__13N64TextureSet` | destructor, constructor | | matching | |
