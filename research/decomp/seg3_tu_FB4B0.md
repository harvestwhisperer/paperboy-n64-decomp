# src/seg3/tu_FB4B0 — the text scene element

## Summary
- Purpose: `Unk_80129D10` (vtable `_vt.12Unk_80129D10`, ": Unable to find font"), a screen element
  (`Unk_80129AF0`, tu_F9800) that draws a text with the device's font named by token 0x42:
  its own text (token 0x41, copied to the module's heap `D_801481B0`) or entry `unk6C` of the
  cinema player's string table `unk50` (token 0x40), copied into a `GolString`. Draws through
  `GolRenderDevice::vfunc26` (text) / `vfunc27` (GolString), measures through
  `GolFontBase::func_80019408` / `func_80019520`, tinted by the element's colour (font 0x38).
- Strings: ": Unable to find font", `""`.
- Data owned: `.rodata`: the strings, the vtable (stub, `#pragma interface`); `.data`: the heap id
  `D_801481B0` (-1, then linker junk; still asm while the vtable is a stub), set by
  `func_8013366C` (from the seg3 loader).
- Types: `include/types/unk_80129D10.h`. Uses `Unk_80129AF0::name` (0x48) as the font name and
  `unk50` as the string table. Reads the cinema player's string-table count (0x78) through a
  stand-in `include/types/unk_8012D950.h` (worker A owns the class).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80133180` | parses the text's block (0x40, 0x41, 0x42, screen-element tokens) | F5C80 `func_8012FC5C` | matching | |
| `func_80133328` | vfunc9: draws the text | vtable | matching | |
| `func_80133418` | vfunc8: measures the text | vtable | matching | |
| `func_80133464` | reset: frees the text, clears the fields (and the bases') | destructor | matching | |
| `func_801334D0` | fetches the string-table entry, finds the font (asserts) | F5C80 `func_80130F98` | matching | |
| `func_801335A8` | init | constructor | matching | |
| `_._12Unk_80129D10` | destructor (destroys the GolString member) | vtable | parked: matches; needs `_._12Unk_80129D10` | |
| `__12Unk_80129D10` | constructor | F5C80 | matching (asm label) | |
| `func_8013366C` | sets the heap id | seg3 loader `func_800C01F0` | matching | |

## Reported to the coordinator
- Renames (auto): `_._12Unk_80129D10 -> _._12Unk_80129D10`, `__12Unk_80129D10 -> __12Unk_80129D10`,
  `_vt.12Unk_80129D10 -> _vt.12Unk_80129D10`.
- `include/types/unk_8012D950.h` is a stand-in for worker A's cinema player (only 0x78
  `stringTableCount`, 0x7C `stringTables`); keep A's definition and add those two fields.
- Added to `src/seg3/tu_F5C80.h`: `GolStringTable* func_80130858(Unk_8012D950*, u16)`.
