# src/seg2/tu_8A2A0 — game state 7: the start-up Controller Pak check (Unk_800B1E60)

## Summary
- Purpose: "MEMCARD.LDB"/".LDF"; then screen "LIC0" (licence) when
  `D_80127954->func_800E6510()`, "NC00" when no controller is connected, the front end (state 1)
  when func_800E47AC, state 6 unless func_800E6750, else screen "MCB0".
- Versions: pal takes the licence screen when func_800E6510 returns 0 (us: non-zero).
- Types: `include/types/unk_800B1E60.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C1EC0` | `vfunc3` | NON_MATCHING tier 2: levelName's address in a saved register |
| `func_800C2178` | `vfunc6` | matching |
| `func_800C2194` | leave for state 1 (or 6, 5 as in tu_88330) | matching |
| `func_800C2204`, `func_800C220C` | `vfunc5`, `vfunc4` | matching |
| `_._12Unk_800B1E60`, `__12Unk_800B1E60` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1E60 -> _vt.12Unk_800B1E60`, `__12Unk_800B1E60 -> __12Unk_800B1E60`,
  `_._12Unk_800B1E60 -> _._12Unk_800B1E60`.
