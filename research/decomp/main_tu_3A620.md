# src/main/tu_3A620 — Unk_800034F8, the texture table with its own textures

## Summary
- Purpose: `Unk_800034F8`, the `Unk_800023D0` (`tu_29290`) that owns an array of
  `Unk_800037A8` (a `GolTexture` with a palette, 0x4C bytes, `tu_3A950`): `vfunc6` allocates
  them (heap `D_80074090`), `vfunc7` creates texture i's surface (`GolTexture::vfunc14` with the
  device), `vfunc11` returns texture i, `vfunc3` destroys them. `vfunc4`/`vfunc5` are what
  `GolRenderDevice` calls on its `unk34` list when the display is lost and restored: release
  the surfaces of textures with `unk22 & 1` (`GolTexture::vfunc15`), then reload the images
  (`Unk_800023D0::func_80028A38`).
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal, `D_800034F0`), `_vt.12Unk_800034F8`, junk
  (`pad/main_80003558`); `.data` `D_80074090` (-1; `func_80039A94` sets it), padding
  (`pad/main_80074094`).
- Types: `Unk_800034F8` (`include/types/unk_800034F8.h`, new).
- Versions: identical code (the junk after `.rodata` differs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80039A20` | `vfunc7(i, format, w, h)` | vtable | matching | |
| `func_80039A74` | `vfunc11(i)`: texture i | vtable | matching | |
| `func_80039A94` | set the heap id | `tu_7FE0` | matching | |
| `func_80039AA0` | `vfunc3`: destroy the textures | vtable, dtor | matching | |
| `func_80039B34` | `vfunc5`: reload the images | vtable | matching | |
| `func_80039B50` | `vfunc4`: release flagged textures' surfaces | vtable | matching | |
| `func_80039BD8` | `vfunc6`: allocate the textures | vtable | matching | |
| `_._12Unk_800034F8`, `__12Unk_800034F8` | destructor, constructor | | matching | |
