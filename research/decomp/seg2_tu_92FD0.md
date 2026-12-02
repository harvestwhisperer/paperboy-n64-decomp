# src/seg2/tu_92FD0 — Unk_800B47B0, base of the script-built level sections

## Summary
- Purpose: `Unk_800B47B0`, a 0x48-byte abstract class: a word, six heap strings (0x4..0x18) that
  the script reader `func_800C4D2C` (tu_8BA90) sets through the setters here, nine more words and
  two pure virtuals. Derived classes: tu_94AA0 (`__12Unk_800B4860`), tu_96EA0 (`Unk_800B4960`),
  tu_98090 (`func_800CFFC0`); their `clear` methods call `func_800CABF0`.
- Data owned: `.rodata` `D_800B47B0`, the compiler's local copy of `_vt.12Unk_800B47B0` (all
  pure virtuals: no key function), then junk (`pad/seg2_800B47C8`, `"Map:"`).
- Types: `include/types/unk_800B47B0.h`. The destructor is not virtual.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CABF0` | frees strings 0x4..0x14 and clears 0x0..0x18 (string 0x18 leaks) | tu_94AA0, tu_96EA0, tu_98090 | matching | |
| `func_800CAC90` | `unk18 = strdup(s)` | none | matching | |
| `func_800CACDC` | `unk14 = strdup(s)` | `func_800C4D2C` | matching | |
| `func_800CAD28` | `unk10 = strdup(s)` | `func_800C4D2C` | matching | |
| `func_800CAD74` | `unkC = strdup(s)` | `func_800C4D2C` | matching | |
| `func_800CADC0` | `unk8 = strdup(s)` | `func_800C4D2C` | matching | |
| `func_800CAE0C` | `unk4 = strdup(s)` | `func_800C4D2C` | matching | |
| `_._12Unk_800B47B0` | destructor | derived destructors | NON_MATCHING tier 1 (matches; needs its rename) | `_._12Unk_800B47B0` |
| `__12Unk_800B47B0` | constructor (asm label) | derived constructors | matching | `__12Unk_800B47B0` |

## Open questions
- `func_800CABF0` never frees `unk18` (set only by the uncalled `func_800CAC90`).

## Reported to the coordinator
- Renames: `_._12Unk_800B47B0 _._12Unk_800B47B0`; `D_800B47B0` is a static local copy (could be
  `_vt.12Unk_800B47B0`); optionally `__12Unk_800B47B0 __12Unk_800B47B0`.
