# src/seg3/cinema_text — the text scene element

## Summary
- Purpose: `CinemaText` (vtable `_vt.10CinemaText`, ": Unable to find font"), a screen element
  (`CinemaScreenElement`, cinema_screen_element) that draws a text with the device's font named by token 0x42:
  its own text (token 0x41, copied to the module's heap `gCinemaTextHeapId`) or entry `unk6C` of the
  cinema player's string table `unk50` (token 0x40), copied into a `GolString`. Draws through
  `GolRenderDevice::vfunc26` (text) / `vfunc27` (GolString), measures through
  `GolFontBase::measureCString__11GolFontBasePUcPlT2` / `measureString__11GolFontBaseP9GolStringPlT2`, tinted by the element's colour (font 0x38).
- Strings: ": Unable to find font", `""`.
- Data owned: `.rodata`: the strings, the vtable (stub, `#pragma interface`); `.data`: the heap id
  `gCinemaTextHeapId` (-1, then linker junk; still asm while the vtable is a stub), set by
  `CinemaText_SetHeapId` (from the seg3 loader).
- Types: `include/types/cinema_text.h`. Uses `CinemaScreenElement::name` (0x48) as the font name and
  `unk50` as the string table. Reads the cinema player's string-table count (0x78) through a
  stand-in `include/types/unk_8012D950.h` (worker A owns the class).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parseText__10CinemaTextP13GolFileParserP11CinemaSceneP15GolRenderDevice` | parses the text's block (0x40, 0x41, 0x42, screen-element tokens) | F5C80 `readTexts__11CinemaSceneP13GolFileParser` | matching | |
| `drawContent__10CinemaTextP15GolRenderDevicellllff` | vfunc9: draws the text | vtable | matching | |
| `measure__10CinemaTextPlT1` | vfunc8: measures the text | vtable | matching | |
| `resetText__10CinemaText` | reset: frees the text, clears the fields (and the bases') | destructor | matching | |
| `bindText__10CinemaTextP11CinemaSceneP15GolRenderDevice` | fetches the string-table entry, finds the font (asserts) | F5C80 `bindTexts__11CinemaScene` | matching | |
| `initText__10CinemaText` | init | constructor | matching | |
| `_._10CinemaText` | destructor (destroys the GolString member) | vtable | parked: matches; needs `_._10CinemaText` | |
| `__10CinemaText` | constructor | F5C80 | matching (asm label) | |
| `CinemaText_SetHeapId` | sets the heap id | seg3 loader `loadSeg3__9GameState` | matching | |

## Reported to the coordinator
- Renames (auto): `_._10CinemaText -> _._10CinemaText`, `__10CinemaText -> __10CinemaText`,
  `_vt.10CinemaText -> _vt.10CinemaText`.
- `include/types/unk_8012D950.h` is a stand-in for worker A's cinema player (only 0x78
  `stringTableCount`, 0x7C `stringTables`); keep A's definition and add those two fields.
- Added to `src/seg3/cinema_scene.h`: `GolStringTable* getStringTable__11CinemaSceneUl(Unk_8012D950*, u16)`.
