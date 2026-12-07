# src/seg2/tu_DBE20 — Unk_801158A8, the text drawer (FU* colour tags)

## Summary
- Purpose: the 0x334-byte object every game state makes (`D_80129060` while it lives): three
  fonts (`font` 0..2), each a glyph table in `.data` (`D_80129080`, `D_801291F4`,
  `D_80129368`: 124 three-byte entries by character, {image index, width in tenths of the
  scale, ?}) and 64 images (`images0` 0x34, `images2` 0x134, `images1` 0x234); `scale` at 8.
  It measures strings (`func_801152C4`, `func_8011562C`), counts their lines ("%C"), and draws
  them character by character (`func_8011450C`, `func_801148F4`; clipped `func_8011549C`;
  `func_801156B4`, `func_801157BC`). `func_80113A40(this, a, b)` sets it up (the tag names
  "NULL", "F_BLACK" .. "F_PURPLE", "FUA", "FUB" through `D_800BBCD4`; the factory
  `D_801294E0`), `func_80113FE0` releases it.
- Data owned: `.rodata` the tag-name strings and tables (all `INCLUDE_RODATA` stubs still);
  `.data` the instance pointer and the glyph tables (stubs; declared in `tu_DBE20.h`).
- Types: `Unk_801158A8`, `Unk_801158A8_Glyph` (`include/types/unk_801158A8.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80113A40` | set-up (fonts, tags) | asm |
| `func_80113FE0` | release | asm |
| `func_801141E8` | glyph index of a character | NON_MATCHING tier 3 |
| `func_801142A0` | | asm |
| `func_8011450C` | draws a character | asm |
| `func_801148F4` | draws a character (other layout) | asm |
| `func_80114BB0` | | asm |
| `func_80115248` | number of lines ("%C") | matching |
| `func_801152B8` | current font | matching |
| `func_801152C4` | width of a string | NON_MATCHING tier 3 |
| `func_801153F4` | image of a character | matching |
| `func_8011549C` | draws the characters within [lo, hi] | NON_MATCHING tier 1 |
| `func_801155A8` | a glyph's extent (negated) | asm |
| `func_8011562C` | advance of a character | NON_MATCHING tier 2 |
| `func_801156B4` | draws a string | NON_MATCHING tier 3 |
| `func_801157BC` | draws a string (other layout) | NON_MATCHING tier 2 |
| `_._12Unk_801158A8` | destructor | matching (`.set` alias; tu_88A80/89D80/8A2A0 call it by its atlas name) |
| `__12Unk_801158A8` | constructor | matching (asm label) |

## Reported to the coordinator
- Renames (auto): `_._12Unk_801158A8 -> _._12Unk_801158A8`, `__12Unk_801158A8 -> __12Unk_801158A8`;
  then tu_88A80/tu_89D80/tu_8A2A0 can `delete` it instead of calling `_._12Unk_801158A8(p, 3)`.
- Left as asm: `func_80113A40`, `func_80113FE0`, `func_801142A0`, `func_8011450C`,
  `func_801148F4`, `func_80114BB0`, `func_801155A8` (no drafts).
