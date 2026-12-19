# src/seg2/house — the houses of the route: objects, deliveries, scores

## Summary
- Purpose: members of `House` (route's 0x54-byte slot, one per house:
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

## Structure
One `-O3` TU with all of `House` (pass 14; its functions from `Route_HouseIndex` on were in route's file). In place:
`addObject`, `addChild`, `deliver`, `perfect`, `hideNotToday`; the tail of small functions in reverse source order,
`playSound` first, the destructor and constructor last. The large ones inline the small ones: `removeObject`,
`removeChild`, `sendEvent`, `applyMaterials`, `isShownToday`, `getObject` (which puts `hideNotToday` over the limit).
The cut after `__5House` has no pad: the route's large functions start the next object, 16-aligned.

## Functions (ROM order)
All 32 match.

| Function | What |
|---|---|
| `addObject__5HouseP14ScriptedObject`, `addChild__5HouseP14ScriptedObject` | add an object to list A / B, taking it out of its previous house |
| `deliver__5House`, `perfect__5Housef` | delivery (NICE / DELIVERY), paper in the house (distance text and score) |
| `hideNotToday__5House` | hide the objects not shown today |
| `playSound__5Housel`, `playBankSound__5Housel` | vfunc44 / vfunc43 on the objects |
| `Route_HouseIndex` | route index of a house (free function) |
| `hasKey__5HousePCcl` | house has key |
| `isShownToday__5Housel`, `isShownOnDay__5Housel` | shown-today tests |
| `isHouseObject__5HouseP14ScriptedObject`..`init__5House` | first object, name, subscriber, messages 0x4C/0x4D/0x49 (damaged, player vfunc43 0x29), player sound 0xF0, rank, variables, materials, empty, remove, keys, release, join |
| `_._5House`, `__5House` | destructor, constructor |

## Reported to the coordinator
- The player (`Player`, R3) is a `ScriptedObject` (cast here for `handleEvent__14ScriptedObjectl`) and has
  an object at 0x520 that `showAward__12TrickCounterPCcll` (newspaper, declared in a new `newspaper.h`) shows
  scores with.
- `GameObject::unkCC` (R1) is a `u16` (the days an object is shown).
- New declarations: `gPerfectTimeBonus`/`gDeliveryTimeBonus` (game_settings.h), `flashCount__8RoundHud` (ui_manager.h),
  `Unk_800B49A4::addSeconds__10RoundClockl(sound, level)`.
- Pass 14: the file should be `src/seg2/house`; `findObject__12ObjectDescDbPCcl` takes an `s32`
  (`findObject__12ObjectDescDbPCcl`; it has an asm label until then).
