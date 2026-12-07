# src/main/gol_font_table — GolFontTable, the font table (`.fdb`)

## Summary
- Purpose: `GolFontTable`, an abstract named table of fonts (`GolFontBase`) registered on
  `GolRenderDevice`'s `unk40` list (`addFontSet__15GolRenderDeviceP12GolFontTable`/`removeFontSet__15GolRenderDeviceP12GolFontTable`; the device calls its
  `vfunc7`/`vfunc8`, empty here). `vfunc9(device, name, binary)` loads a `.fdb` (binary or text
  through `GolFontTableTextParser`): `0x27 [count] { 0x27 <name> { tokens } ... }`; per font: 0x28 flag 8
  (clears 0x10), 0x29 flag 0x10 (clears 8; which image file the font is cut from), 0x2A
  `<r g b>` colour (flag 0x20, then 0x800), 0x2B `[ chars ]` its character set (strings of one
  character or codes up to 0xFFFF, `readCharList__12GolFontTableP13GolFileParserPUsT2`), 0x2C `<int>` (→ `GolFontBase::unk1C`),
  0x2D `<r g b>` second colour. The 8-character name goes to `GolFontBase::unk2C` and is the
  font image's file name. Then `buildFonts__12GolFontTable` builds every font from its character set
  (`GolFontBase::createFromTable__11GolFontBaseP15GolRenderDeviceP9GolStringl`).
- The subclass provides the fonts (`vfunc10`) and the arrays (`vfunc4` allocate, `vfunc5(i)`
  allocate character set i, `vfunc6` free): `N64FontSet` (`n64_font_set`).
- Strings: `""` (assert), `".fdb"`.
- Data owned: `.rodata` `""`, `".fdb"` (literals), `jtbl_800013D0`, the local copy of the
  parser's vtable (`_vt.22GolFontTableTextParser`), the vtable (`_vt.12GolFontTable`). The default character set string
  that used to sit at the end of this piece (0x800014F0) is `gol_font_base`'s first literal (its
  `.data` `gDefaultCharSet` points to it): new row `D_800014F0` (gol_font_base), the boundary moved.
- Types: `GolFontTable` (`include/types/gol_font_table.h`, `#pragma interface`; this TU the
  implementation), `GolFontTableTextParser` (`include/types/gol_text_parser.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__12GolFontTableP15GolRenderDevicePCcl` | `vfunc9(device, name, binary)`: load a `.fdb` | vtable | matching | |
| `readCharList__12GolFontTableP13GolFileParserPUsT2` | read a `[ ... ]` character list | `vfunc9` | matching | |
| `restore__12GolFontTable`, `invalidate__12GolFontTable` | `vfunc8`, `vfunc7`: empty | vtable | matching | |
| `clear__12GolFontTable` | `vfunc3`: unregister from the device, clear the names | vtable, dtor | matching | |
| `buildFonts__12GolFontTable` | build every font from its character set | `vfunc9` | matching | |
| `_._12GolFontTable`, `__12GolFontTable` | destructor, constructor (asm label) | `n64_font_set` | matching | `_._12GolFontTable` (rename pending) |
| `_._22GolFontTableTextParser` | local copy of the text parser's implicit destructor | local vtable | matching | `_._22GolFontTableTextParser` |
| `isLoaded__12GolFontTable`…`getNext__12GolFontTable` | inline accessors: loaded, font by name, count, next | (none) | matching (inline) | |

## Reported to the coordinator
- Renames (the compiler already emits the new names): `_vt.22GolFontTableTextParser _vt.22GolFontTableTextParser`,
  `_._22GolFontTableTextParser _._22GolFontTableTextParser`, `_vt.12GolFontTable _vt.12GolFontTable`,
  `_._12GolFontTable _._12GolFontTable`; optionally `__12GolFontTable __12GolFontTable` (then drop
  the constructor's asm label).
- `GolTiledSurfaceSet`: `GolFontTable` is the `unk40` list's node type (its slots 7/8 are the
  `vfunc7`/`vfunc8` `GolRenderDevice` calls); cast at the device calls here.
