# src/seg2/tu_8A720 — game state 3: the paper screen (Unk_800B1EE8)

## Summary
- Purpose: "PAPER.LDB", then `LEVELS\<name>.LDB` (the level name in `Unk_800DA834::unkC4`)
  loaded into `Unk_800CEBB4` (tu_96EA0) with "STBASIC"; screen "SPNP".
- Types: `include/types/unk_800B1EE8.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C2340` | `vfunc3` | NON_MATCHING tier 2: one more saved register; D_801272D0 loaded early |
| `func_800C25B0`, `func_800C25B8` | `vfunc5`, `vfunc6` | matching |
| `func_800C25D4` | `vfunc4` | matching |
| `_._12Unk_800B1EE8`, `__12Unk_800B1EE8` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1EE8 -> _vt.12Unk_800B1EE8`, `__12Unk_800B1EE8 -> __12Unk_800B1EE8`,
  `_._12Unk_800B1EE8 -> _._12Unk_800B1EE8`.
