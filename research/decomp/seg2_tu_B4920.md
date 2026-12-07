# src/seg2/tu_B4920 — the collision grid of the game objects

## Summary
- Purpose: `Unk_800EF238`, the broad phase of object collisions (the member at 4 of the
  session's collision manager `Unk_80111504`, tu_D9810; one instance at `D_80129040`): 32
  bands of 64 units along y over -1024..1024 (`BAND(y) = (s32)(2y + 2048) >> 7`), each band
  (`Unk_800EF4EC`) a list of the game objects whose y range starts or ends in it, sorted by
  their low x (`func_800FA2A0`) through the object's grid link (`Unk_801113AC` at 0x38 of
  `Unk_800B8BC8`, tu_D9670: one node for even and one for odd bands). An object covering more
  than two bands leaves the grid, one outside it is removed (vfunc38).
- The narrow phase: `func_800EC540` tests a moved object against its band neighbours whose x
  ranges can overlap (`func_800FA330` → tu_BFF50's `func_800F7DC0`, sphere/shape contact with
  depth, normal and point); `func_800ED9B8` handles a contact: records both objects' state in
  the grid's two stand-ins (`entries`, which the grid's getters return while the contact is
  handled), works out each object's share of the push from vfunc29 (a mass) and the
  pushable flag (0x40), lets a falling object rebound (z speed below -10 → ×-0.8), sends hit
  messages 0x2C..0x2F through the dispatcher (`D_80127304`) at most once per pair every 333
  ticks of the grid's clock (`unk4`, advanced by `func_800EF14C`), scores a delivery
  ("GIcon", the house flags and `D_8006AB10`), and separates the pair (`func_800ED448` /
  `func_800ED604`), putting pushed objects back on the ground (tu_B78F0, tu_98F50).
- Strings: "GIcon" (`D_800B860C`): the icon an object shows when a delivery scores.
- Data owned: `.rodata` `D_800B85E0` (an unreferenced word 5 at the head), float literals,
  `D_800B8600` (the icon offset {0, 20, 0}); `.data` `D_801286A0` (the nesting depth of
  `func_800ED448`, reset to 0 at the outermost level).
- Types: `include/types/unk_800EF238.h` (`Unk_800EF238`, the band `Unk_800EF4EC`, the stand-in
  `Unk_800EF238_Entry`); stand-ins of other workers' classes: `unk_801113AC.h` (tu_D9670's
  grid link, E), `unk_80111504.h` (tu_D9810's manager, E), fields and slots of
  `Unk_800B8BC8` (tu_BFF50, R1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800EC540` | band: collide an object with its neighbours (depth ≤ 6) | `func_800EE6E8` | tier 2 | |
| `func_800EC77C` | band: first object touching a sphere | `func_800EEBC4` | tier 2 | |
| `func_800EC9D4` | band: re-sort an object (2nd argument passed, unused) | `func_800EE6E8`, `func_800EF344` | tier 2 | |
| `func_800ECC60` | band: insert sorted | `func_800EE6E8`, `func_800EF01C` | matching | |
| `func_800ECE04` | band: unlink | `func_800EE6E8`, `func_800EEF4C` | tier 1 | |
| `func_800ECE90` | band: nearest object accept() takes within range | `func_800EE994` | tier 2 | |
| `func_800ED16C` | push two objects apart along a normal | `func_800ED448` | tier 2 | |
| `func_800ED448` | separate after a contact, then ground the pushed objects | `func_800ED9B8`, `func_800EF3F4` | tier 2 | |
| `func_800ED604` | separate two touching spheres; kinds 6/20 against 24 move a target point | `func_800ED9B8` | tier 3 | |
| `func_800ED9B8` | handle a contact (see above) | `func_800EF3C0` | tier 3 | |
| `func_800EE6E8` | update an object's bands after it moved; collide if moved | tu_BFF50 (`vfunc32`), tu_C2F00 | tier 1 | |
| `func_800EE994` | nearest object accept() takes around an object (searches band lo twice: a bug, the second search was meant for hi) | tu_CA860 | tier 2 | |
| `func_800EEBC4` | first object touching a sphere, skipping one | tu_D0BF0 | matching | |
| `func_800EEDC0`, `func_800EEE38`, `func_800EEEC4` | an object's vfunc33 / vfunc30 / position, or its stand-in's | tu_C2F00, tu_D0250 | matching | |
| `func_800EEF24` | an object's stand-in | none | matching | |
| `func_800EEF4C` | take an object out of the grid | tu_BFF50 | matching | |
| `func_800EF01C` | put an object into the grid | tu_BFF50 | matching | |
| `func_800EF134`, `func_800EF14C` | per-band empty calls; the latter advances the clock | tu_D9810 | matching | |
| `func_800EF170` | reset the bands | tu_D9810 | matching | |
| `_._12Unk_800EF238` | destructor | tu_D9810 | matches; parked for its name | `_._12Unk_800EF238` |
| `func_800EF238` | constructor | tu_D9810 | matching | |
| `func_800EF29C` | distance from a point to an object's sphere | none | matching | |
| `func_800EF344` | band: re-sort (wrapper) | none | matching | |
| `func_800EF360` | band: contact test (a pair that last hit each other both ways is skipped when nested) | `func_800EC540` | matching | |
| `func_800EF3C0` | band: hand a contact to the grid | `func_800EC540` | matching | |
| `func_800EF3F4` | `Unk_800EFF10`: test and separate a pair (this unused) | tu_98F50 | matching | |
| `func_800EF490__12Unk_800EF4EC`..`__12Unk_800EF4EC` | the band's inline members, out of line (two empty, set, destructor, constructor) | none | asm (need their mangled names) | `func_800EF490__12Unk_800EF4EC`, `func_800EF498__12Unk_800EF4EC`, `set__12Unk_800EF4ECl`, `_._12Unk_800EF4EC`, `__12Unk_800EF4EC` |

## Open questions
- `Unk_800B8BC8::flags` (0x94) is a bitfield in the ROM (bit 16 read with `lhu`, bit 7 with
  `lbu` in tu_BFF50); here a `u32` with shifts.
- Fields used raw in the drafts: the player's 0x1CC (set on a rebound), 0x234 (the object it
  stands on/carries, flag 0x100 vs 0x200), 0x270 (a target point); `Unk_800C79C0` (the object
  description at the game object's 0x70) 0x74/0x78 (hit limits, compared with the contact
  distance).
- `func_800EF3F4` ignores `this`; it is called on `D_80129040` (so on `Unk_80111504`), maybe
  its own method.

## Reported to the coordinator
- Renames: `_._12Unk_800EF238 _._12Unk_800EF238`; the inline tail above (then
  `#pragma interface`/`implementation` for `unk_800EF238.h`).
