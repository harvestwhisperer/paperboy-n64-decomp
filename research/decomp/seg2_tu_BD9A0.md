# src/seg2/tu_BD9A0 — the houses of the route: objects, deliveries, scores

## Summary
- Purpose: members of `House` (tu_BE2F0's 0x54-byte slot, one per house:
  `subscriber`, `delivered`, `bonus`, two lists of round objects `objsA`/`objsB` grown by
  20). Adding an object moves it from its previous house (`ScriptedObject::slot`); a
  delivery to a subscriber gives "NICE" / "DELIVERY" and 250 points, a paper thrown into the
  house gives a distance text ("PERFECT" up to 30 ft, then "LONG!", "BIG!", "WOW!", "HUGE!",
  "MASSIVE!", "GRAND!", "PSYCHO! %d FT.") with 500 points and the rank's sound
  (`gPerfectTimeBonus + rank`); both send messages 0x47/0x48 to the house's objects and the player
  and play sounds 0xAB/0xAC. `hideNotToday__5House` hides the objects not shown today (flags
  1/2/4 for subscribers, 0x10/0x20 for the others, in `GameObject::unkCC`).
- Strings: the texts above (all compiled now, `literal`); the floats 30..90 (`literal`); the
  junk after them is `pad/seg2_800B8B5C` (obj_fit).
- Types: `House` filled in (`include/types/route.h`); `Route`
  gets `dirty` (0xB20, set on every change).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `addObject__5HouseP14ScriptedObject` | add an object (list A) | tu_BE2F0 | NON_MATCHING tier 2 |
| `addChild__5HouseP14ScriptedObject` | add an object (list B) | tu_BE2F0 | NON_MATCHING tier 2 |
| `deliver__5House` | delivery: NICE / DELIVERY | tu_C2F00 (interpreter) | matching |
| `perfect__5Housef` | paper in the house: distance text and score | tu_C2F00 (interpreter) | matching |
| `hideNotToday__5House` | hide the objects not shown today | tu_BE2F0 | NON_MATCHING tier 2 |
| `playSound__5Housel` | sound on the objects (vfunc44) | `deliver__5House`, `perfect__5Housef` | matching |
| `playBankSound__5Housel` | vfunc43 on the objects | none found | matching |

## Reported to the coordinator
- The player (`Player`, R3) is a `ScriptedObject` (cast here for `handleEvent__14ScriptedObjectl`) and has
  an object at 0x520 that `func_80107500` (tu_D0250, declared in a new `tu_D0250.h`) shows
  scores with.
- `GameObject::unkCC` (R1) is a `u16` (the days an object is shown).
- New declarations: `gPerfectTimeBonus`/`gDeliveryTimeBonus` (tu_967F0.h), `flashHighlight__8RoundHud` (tu_A2C70.h),
  `Unk_800B49A4::addSeconds__10RoundClockl(sound, level)`.
