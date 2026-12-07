# src/seg2/tu_D9670 — Unk_801113AC, a requested/current value pair

## Summary
- Purpose: a 0x24-byte object embedded at 0x38 of tu_BFF50's class (`Unk_800B8BC8`, which
  constructs and destroys it): two zeroed 8-byte words (`Unk_8011141C[2]`), a current value
  (0x10), a requested one (0x14) and flags (0x18): 0x8/0x10 mirror bit 0 of the current value,
  0x20 is set while the two differ. tu_B4920 (`func_800EE6E8`, `func_800EEF4C`,
  `func_800EF01C`) reads and sets both values.
- Types: `Unk_801113AC`, `Unk_8011141C` (`include/types/unk_801113AC.h`, `#pragma interface`;
  this TU is its `#pragma implementation`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80111290` | requested value | tu_B4920 | matching | |
| `func_8011129C` | sets the requested value, flag 0x20 | tu_B4920 | matching | |
| `func_801112CC` | current value | tu_B4920 | matching | |
| `func_801112D8` | sets the current value, flags 0x8/0x10/0x20 | tu_B4920 | matching | |
| `func_8011133C` | clears everything (values -1) | tu_B4920 | matching | |
| `_._12Unk_801113AC` | destructor (empty array loop of the inline element destructor) | tu_BFF50 | matching (`.set` alias) | `_._12Unk_801113AC` |
| `__12Unk_801113AC` | constructor | tu_BFF50 | matching (asm label) | `__12Unk_801113AC` |
| `func_801113EC__12Unk_8011141C` | element: clears both words | none | matching (`#pragma implementation` copy) | `func_801113EC__12Unk_8011141C` |
| `_._12Unk_8011141C` | element destructor | none | matching (`#pragma implementation` copy) | `_._12Unk_8011141C` |
| `__12Unk_8011141C` | element constructor | none | matching (`#pragma implementation` copy) | `__12Unk_8011141C` |

The element's three members are in-class inline bodies, inlined into the outer constructor and
destructor and emitted after the ordinary functions in reverse order (pattern log).

## Reported to the coordinator
- Renames (auto, compiler names): `_._12Unk_801113AC -> _._12Unk_801113AC`,
  `__12Unk_801113AC -> __12Unk_801113AC`, `func_801113EC__12Unk_8011141C -> func_801113EC__12Unk_8011141C`,
  `_._12Unk_8011141C -> _._12Unk_8011141C`, `__12Unk_8011141C -> __12Unk_8011141C`; then drop the
  `.set` aliases at the end of the TU.
