# src/seg2/tu_BD9A0 — the houses of the route: objects, deliveries, scores

## Summary
- Purpose: members of `Unk_800F7678_Entry` (tu_BE2F0's 0x54-byte slot, one per house:
  `subscriber`, `delivered`, `bonus`, two lists of round objects `objsA`/`objsB` grown by
  20). Adding an object moves it from its previous house (`Unk_800B9300::slot`); a
  delivery to a subscriber gives "NICE" / "DELIVERY" and 250 points, a paper thrown into the
  house gives a distance text ("PERFECT" up to 30 ft, then "LONG!", "BIG!", "WOW!", "HUGE!",
  "MASSIVE!", "GRAND!", "PSYCHO! %d FT.") with 500 points and the rank's sound
  (`D_80127494 + rank`); both send messages 0x47/0x48 to the house's objects and the player
  and play sounds 0xAB/0xAC. `func_800F5CF8` hides the objects not shown today (flags
  1/2/4 for subscribers, 0x10/0x20 for the others, in `Unk_800B8BC8::unkCC`).
- Strings: the texts above (all compiled now, `literal`); the floats 30..90 (`literal`); the
  junk after them is `pad/seg2_800B8B5C` (obj_fit).
- Types: `Unk_800F7678_Entry` filled in (`include/types/unk_800F7678.h`); `Unk_800F7678`
  gets `dirty` (0xB20, set on every change).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `func_800F55C0` | add an object (list A) | tu_BE2F0 | NON_MATCHING tier 2 |
| `func_800F5708` | add an object (list B) | tu_BE2F0 | NON_MATCHING tier 2 |
| `func_800F5858` | delivery: NICE / DELIVERY | tu_C2F00 (interpreter) | matching |
| `func_800F59C4` | paper in the house: distance text and score | tu_C2F00 (interpreter) | matching |
| `func_800F5CF8` | hide the objects not shown today | tu_BE2F0 | NON_MATCHING tier 2 |
| `func_800F5E20` | sound on the objects (vfunc44) | `func_800F5858`, `func_800F59C4` | matching |
| `func_800F5E98` | vfunc43 on the objects | none found | matching |

## Reported to the coordinator
- The player (`Unk_80128FD8`, R3) is a `Unk_800B9300` (cast here for `func_800FB8D0`) and has
  an object at 0x520 that `func_80107500` (tu_D0250, declared in a new `tu_D0250.h`) shows
  scores with.
- `Unk_800B8BC8::unkCC` (R1) is a `u16` (the days an object is shown).
- New declarations: `D_80127494`/`D_80127498` (tu_967F0.h), `func_800DBFD0` (tu_A2C70.h),
  `Unk_800B49A4::func_800CFA4C(sound, level)`.
