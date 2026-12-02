# src/seg2/tu_85BC0 — the game session's frame (Unk_800B1938, part 1)

## Summary
- Purpose: first part of the game session `Unk_800B1938` (vtable in tu_86D20): `vfunc13`
  (func_800BD7E0: the pause menu, "PARG"/"PAGA"/"PAGM" UI items, "TUDY") and `vfunc14`
  (func_800BDC7C: the session's per-frame work, a 110-case switch on the UI's commands,
  "Map: On/Off", "Arrows: On/Off", "SBTY", "SPNP", "TITLES"), the level start
  (func_800BE768) and accessors.
- Strings: "NULL" first (D_800B1700, used by no function here: a header's inline literal),
  "PARG", "PAGA", "PAGM", "TUDY", "TOP", "NMC0", "NMD0", ... (stubs with the asm).
- Data: `.rodata` jtbl_800B1780 runs to 0x800B1938 in us: its last two words were split off
  as `D_800B1930` and given to tu_86D20 (us only); they belong to this TU's jump table.
  `.data` `D_80125880`: one 0 word, then 12 bytes of junk (code).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_800BD7E0` | `vfunc13`: pause menu | asm (needs the UI hub, D_80128010/D_801282B0/D_801274A0 fields) | |
| `func_800BDC7C` | `vfunc14`: the frame | asm (same) | |
| `func_800BE768` | start the current level (state 6 cinema for a kind-7 level, else state 5 with a random music track 0x26..0x30) | NON_MATCHING tier 2 | |
| `func_800BE8D8` | GameSubContext::unk100 = 1 | matching | |
| `func_800BE8EC` | `vfunc18`: vfunc13 | matching | |
| `func_800BE914`, `func_800BE91C` | set unk88, get unk90 | matching | |
| `func_800BE928` | the instance `D_80125894` | matching | |

## Open questions
- `D_800B1930` (us) is the tail of `jtbl_800B1780`; once func_800BDC7C is C its row's `tu` must
  move to tu_85BC0 (or the label be absorbed into the table).
