# src/main/tu_29290 — Unk_800023D0, the texture table (`.tdb`)

## Summary
- Purpose: `Unk_800023D0`, an abstract named table of `GolTexture`s registered on
  `GolRenderDevice`'s `unk34` list (the list `func_800265CC` searches by name). Set up three
  ways: from a `.tdb` binary or text file (`vfunc8`), from an image source interface
  (`vfunc9`, `Unk_80028A38`), or with a bare count (`vfunc10`). The subclass allocates the
  textures (`vfunc6`), creates texture i's surface (`vfunc7`) and returns texture i (`vfunc11`);
  `Unk_800034F8` (`tu_3A620`) is the one in main.
- File format: `0x27 [count] { 0x27 <name> { tokens } ... }`; per texture: 0x28 flag 4, 0x29
  `<int>` (→ `unk34`, flag 1), 0x2A flag 8 (clears 0x10: image from `D_8006F630`), 0x2B flag
  0x10 (clears 8: image from `D_80070508`), 0x2C `<r> <g> <b>` (→ `unk30`, flag 0x20), 0x2D
  flag 0x100, 0x2E flag 0x200; every texture gets flag 0x800. A name already on the device's
  list is not added again (the texture's name is cleared).
- `func_80028A38` loads the images: from the source interface (with the device's surface format
  for the texture, `GolRenderDevice::vfunc4`, flags 0x40 when `vfunc68`, 0x80 when flag 0x20 and
  device flag 0x200), else from the image file named by each texture (`GolImgFile::vfunc3`,
  `GolTexture::vfunc16`). Skips textures with surface flag `unk22 & 1`. Runs at load when
  `D_80070B80` is set (initially 1; `func_80028CE8`, called from seg3 `tu_10B520`).
- Strings: `""` (assert), `".tdb"`.
- Data owned: `.rodata` `""`, `".tdb"` (literals), `jtbl_80002300`, the local copy of
  `_vt.12Unk_80002320` (the text parser), `_vt.12Unk_800023D0`; `.data` `D_80070B80` then
  padding (`pad/main_80070B84`).
- Types: `Unk_800023D0` (`include/types/unk_800023D0.h`, `#pragma interface`, this TU the
  implementation), `Unk_80028A38` and `Unk_80028A38_Info` (`include/types/unk_80028A38.h`),
  `Unk_80002320` (`include/types/unk_800400C0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80028690` | `vfunc8(device, name, binary)`: load a `.tdb` | vtable | matching | |
| `func_80028A38` | load the texture images | `vfunc8`/`vfunc9`, `tu_3A620` | matching | |
| `func_80028CE8` | set `D_80070B80` | seg3 | matching | |
| `func_80028CF4`, `func_80028CFC` | `vfunc5`, `vfunc4`: empty | vtable | matching | |
| `func_80028D04` | `vfunc3`: unregister from the device, clear the names | vtable, dtor | matching | |
| `func_80028D50` | `vfunc10(device, count)` | vtable | matching | |
| `func_80028DD8` | `vfunc9(device, source, count)` | vtable | matching | |
| `_._12Unk_800023D0`, `__12Unk_800023D0` | destructor, constructor | `tu_3A620` | matching | |
| `_._12Unk_80002320` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `func_80028F24`…`func_80028F70` | inline accessors: has device, texture by name, count, next, set next | (none) | matching (inline) | |

## Open questions
- `Unk_80024F30` (`gol_render_device.h`) is the type of all four device lists, but its slots
  6-8 cannot be this class's (slot 8 here takes three arguments; the `unk40` list's slot 8 is
  called with none). The common part is `GolNameTable` + device (0xC) + next (0x10).

## Reported to the coordinator
- `Unk_80024F30`: split into a list-node base (`GolNameTable`, `GolRenderDevice* device` at
  0xC, `next` at 0x10, `vfunc4`/`vfunc5`) and per-list subclasses; `Unk_800023D0` is the
  `unk34` list's. Worked around here: `Unk_800023D0` derives from `GolNameTable` with the same
  prefix and is cast to `Unk_80024F30*` for `func_8002668C`/`func_80026630`.
