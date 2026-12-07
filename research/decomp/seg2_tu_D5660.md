# src/seg2/tu_D5660 — Unk_800BB598, the fly behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x39) whose object flies under `gravity` (key 0x34, else
  -16; divided by 3 while `D_80128620`'s word 0x254 is set): a ray from the old to the new
  position (`Unk_800EFF10::func_800EFAE0`) that hits a surface it moves into puts it at the hit
  and reflects the velocity at a quarter; it turns about its direction by half the distance
  flown (0.3 of that with flags bit 9); a hit with normal z > 0.75 sends key 0x88. `effect`
  (key 0x42): >= 0 a player effect each frame, < 0 one of the object's own every other frame
  (`D_80129030` counts the frames), -0x7F none.
- Data owned: `.rodata` vfunc4's literals, `_vt.12Unk_800BB598` (vtable), then vfunc3's literals (vfunc3
  is an inline tail emitted by `#pragma implementation`); `.data` `D_80129030` (the counter; a
  stub while vfunc4 is asm).
- Types: `Unk_800BB598` (`include/types/unk_800BB598.h`, `#pragma interface`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010D280` | vfunc4: flies | vtable | NON_MATCHING tier 3 (0x4E8 vs 0x4FC) | |
| `_._12Unk_800BB598` | destructor | | matching (`.set` alias) | `_._12Unk_800BB598` |
| `__12Unk_800BB598` | constructor (kind 0x39) | tu_D5370 | matching (asm label) | `__12Unk_800BB598` |
| `func_8010D7E8` | vfunc3: gravity, effect, clears the probe | vtable | matching (inline tail) | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB598 -> _vt.12Unk_800BB598`, `_._12Unk_800BB598 -> _._12Unk_800BB598`,
  `__12Unk_800BB598 -> __12Unk_800BB598`.
- Field needed: `Unk_80128620` (game.h) word at 0x254 (a flag: gravity / 3). vfunc3 reads it
  through a file-local accessor until the struct has it.
- Borrowed `Unk_800EFF10` (G): `func_800EFAE0` (the ray cast).
