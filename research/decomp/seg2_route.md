# src/seg2/route — the route: houses, subscriptions, delivery statistics

## Summary
- Purpose: `Route` (one instance `gRoute`, 0xB28 bytes): 32 houses
  (`House`, 0x54 bytes), `count` of them on the route in `order`, and the
  statistics made from them when `dirty` (total, subscribers, delivered, delivered
  subscribers, damaged; `subPct` delivered subscribers in percent, `pct` subscribers in
  percent). At the end of a route (`finish__5Route`) houses become subscribers' by the
  `thresholds`; subscriptions are saved/loaded through a word table (bit 30, bit 31 marks
  the word). `load__5RoutePCc` reads `levels\<name>.scb` (through pgb_scb_reader's
  `Scb_Read`). A house: subscriber, delivered, bonus, damaged, in use, two object lists
  (house_events adds), keys (description name + `unk64` of the object, joined by
  `joinObjects__5House`), a name. `isShownToday__5Housel` is the "shown today" test house_events's
  `hideNotToday__5House` has inlined.
- Also `ByteSet`, a set of bytes (count + array; used by object_table), at the end
  (`_._7ByteSet`..`alloc__7ByteSetl`): the review's possible cut before `_._7ByteSet` has no
  new evidence here (no data of its own, no pad).
- Strings: "levels\\" (in `load__5RoutePCc`'s asm), ".scb" (`D_800B8B68`, `INCLUDE_RODATA`,
  named from C as `extern`; the junk after it stays in the stub).
- Types: `include/types/route.h` (route, house, key, byte set).
- Versions: none.

## Functions (ROM order)
41 matching, 18 `NON_MATCHING` (tiers in `research/nonmatching/tiers.csv`). The destructors
`_._5House`, `_._5Route`, `_._7ByteSet` build under their mangled names with
aliases (renames pending in the atlas notes).

| Function | What |
|---|---|
| `Route_HouseIndex` | route index of a house (free function) |
| `hasKey__5HousePCcl` | house has key |
| `isShownToday__5Housel`, `isShownOnDay__5Housel` | shown-today tests |
| `isHouseObject__5HouseP14ScriptedObject`..`func_800F6974` | house: first object, name, subscriber, messages 0x4C/0x4D/0x49 (damaged, player vfunc43 0x29), player sound 0xF0, rank, variables, materials, empty, remove, keys, release, join |
| `_._5House`, `__5House` | house destructor, constructor |
| `updateStats__5Route`..`statsFromSave__5RoutelP14LevelSlotFlags` | route statistics, end of route, thresholds, searches, subscriptions save/load |
| `leaveHouse__5RouteP14ScriptedObject`..`load__5RoutePCc` | object leaves/joins a house, new house, house by index, remove, count, release, join all, read `.scb` |
| `_._5Route`, `__5Route` | route destructor, constructor |
| `_._7ByteSet`..`alloc__7ByteSetl` | byte set |

## Reported to the coordinator
- Renames: `_._5House -> _._5House`, `_._5Route -> _._5Route`,
  `_._7ByteSet -> _._7ByteSet` (auto), then drop the aliases.
- `RouteMap` (`gRouteMap`, route_map) has a `u8` at 0x2C (saved houses) and a word at
  0x63C (written through `pad0`/`pad64` here).
- The player's vfunc43/vfunc44 take an `s32` (sound/effect id): called through a cast to
  `GameObject` here (`Player_Base::vfunc43()` has no parameter in game.h).
