# src/seg2/route — the route: houses, subscriptions, delivery statistics

## Summary
- Purpose: `Route` (one instance `gRoute`, 0xB28 bytes): 32 houses
  (`House`, 0x54 bytes), `count` of them on the route in `order`, and the
  statistics made from them when `dirty` (total, subscribers, delivered, delivered
  subscribers, damaged; `subPct` delivered subscribers in percent, `pct` subscribers in
  percent). At the end of a route (`finish__5Routel`) houses become subscribers' by the
  `thresholds`; subscriptions are saved/loaded through a word table (bit 30, bit 31 marks
  the word). `load__5RoutePCc` reads `levels\<name>.scb` (through pgb_scb_reader's
  `Scb_Read`). A house: subscriber, delivered, bonus, damaged, in use, two object lists
  (house_events adds), keys (description name + `unk64` of the object, joined by
  `joinObjects__5House`), a name. `isShownToday__5Housel` is the "shown today" test house_events's
  `hideNotToday__5House` has inlined.
- `House`'s own functions are in house_events (one TU with them, pass 14); `ByteSet` (a set of bytes:
  count + array, used by object_table) is `src/seg2/byte_set`.
- Strings: "levels\\", ".scb" (in `load__5RoutePCc`), then linker junk (`RODATA_JUNK`).
- Types: `include/types/route.h` (route, house, key, byte set).
- Versions: none.

## Structure
Pass 4's TU (59 functions: House, Route, ByteSet) was three `-O3` objects, not one. An `-O3` object is its large
functions in source order, then the small ones reversed:
- `updateStats`, `restoreSaved` and `finish` (92, 117, 84 instructions) stand between `__5House` and the small
  `setThreshold`: they begin an object. One tail cannot go around them.
- The House part before them is the tail of house_events: its large functions inline `removeObject`, `removeChild`,
  `isShownToday`, and compiled together they give the ROM's order at once.
- `ByteSet`'s 7 functions come after the Route constructor, the end of a tail (the constructor is written first). In one
  object they would stand first in Route's source, which no code contradicts; the sibling `TokenList` with the same
  functions in the same order is an object of its own, and the cut falls on 16.
Both cuts are 16-aligned, like every object, so they left no pad.

## Functions (ROM order)
All 27 match, and the 7 of byte_set.

| Function | What |
|---|---|
| `updateStats__5Route`..`statsFromSave__5RoutelP14LevelSlotFlags` | route statistics, end of route, thresholds, searches, subscriptions save/load |
| `leaveHouse__5RouteP14ScriptedObject`..`load__5RoutePCc` | object leaves/joins a house, new house, house by index, remove, count, release, join all, read `.scb` |
| `_._5Route`, `__5Route` | route destructor, constructor |

`restoreSaved` and `subscribeFirst` end in a loop over the houses whose body (the slot's address, `getHouse(i)`) has no
effect; the ROM keeps the empty loops.

## Reported to the coordinator
- Renames: `_._5House -> _._5House`, `_._5Route -> _._5Route`,
  `_._7ByteSet -> _._7ByteSet` (auto), then drop the aliases.
- `RouteMap` (`gRouteMap`, route_map) has a `u8` at 0x2C (saved houses) and a word at
  0x63C (written through `pad0`/`pad64` here).
- The player's vfunc43/vfunc44 take an `s32` (sound/effect id): called through a cast to
  `GameObject` here (`Player_Base::vfunc43()` has no parameter in game.h).
