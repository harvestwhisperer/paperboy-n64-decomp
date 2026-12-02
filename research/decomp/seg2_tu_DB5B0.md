# src/seg2/tu_DB5B0 — Unk_801133E8, a name-indexed table

## Summary
- Purpose: `D_80129050`, a table of `Unk_801131D0` entries (two 8-character names and
  parameters) read by `func_800C6F80` (tu_8F360, its file's tags 40-47); tu_E0080 links each
  material of a track object to the entry of the material's name (`GolMaterial::unk10`).
- Data owned: `.rodata` 1.0, 10.0, 30.0 literals (then junk, `pad/seg2_800BBA8C`); `.data`
  `D_80129050` (then junk, `pad/seg2_80129054`). The TU is complete: its object carries them.
- Types: `Unk_801133E8`, `Unk_801131D0` (`include/types/unk_801133E8.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `__12Unk_801131D0` | entry constructor | matching (asm label) |
| `func_80113210` | entry by index | matching |
| `func_80113244` | entry by name (`strnicmp`, 8) | matching |
| `func_801132D0` | frees the entries | matching |
| `func_8011330C` | allocates n entries | matching |
| `func_801133A0` | reads the table (`func_800C6F80`) | matching |
| `_._12Unk_801133E8`, `__12Unk_801133E8` | destructor, constructor | matching (aliases) |

## Reported to the coordinator
- Renames: `_._12Unk_801133E8 -> _._12Unk_801133E8`, `__12Unk_801133E8 -> __12Unk_801133E8`.
- New header `src/seg2/tu_8F360.h` (S2's TU) declaring `func_800C6F80`.
