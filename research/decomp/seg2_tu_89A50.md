# src/seg2/tu_89A50 — game state 4: the pre-game screen (Unk_800B1D20)

## Summary
- Purpose: "PREGAME.LDB", screen "NEIG" (the neighbourhood). Every state makes the same five
  objects: the UI hub screen (`Unk_800B6950`, tu_A2C70), the state's level database reader
  (`Unk_800B4A38`, tu_98090), `Unk_800D991C` (tu_9FDA0), `Unk_801158A8` (tu_DBE20) and the name
  table `Unk_800CC5A0` (tu_94390); `vfunc4` deletes them.
- Types: `include/types/unk_800B1D20.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C1670` | `vfunc3` | NON_MATCHING tier 1: levelName's address kept in $s0 |
| `func_800C1840`, `func_800C1848` | `vfunc5` empty, `vfunc6` the base's | matching |
| `func_800C1864` | `vfunc4` | matching |
| `_._12Unk_800B1D20`, `__12Unk_800B1D20` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1D20 -> _vt.12Unk_800B1D20`, `__12Unk_800B1D20 -> __12Unk_800B1D20`,
  `_._12Unk_800B1D20 -> _._12Unk_800B1D20`.
