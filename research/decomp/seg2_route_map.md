# src/seg2/route_map — RouteMap, the route map

## Summary
- Purpose: the round's map (one instance, `gRouteMap`; `GameSubContext::unkAC`, built in
  game_sub_context): the subscribers' houses (`houses[50]`, from `gRoute`'s list or the "HVhers3"
  object), their states (`shown`, `unk70`, `unkE8`, `unk480`, `unk4F8`), the world objects that
  mark them (`markers`, those of `gGameObjectManager`'s list with flags bit 5 and key 0x41), the house
  nearest the player (`nearest`; within 40 units (1600 squared) it starts tutorial step 9 or 7),
  blinking flags (100 ms and 500 ms timers `sFastBlinkTime`, `sSlowBlinkTime`; a "NEIG" sound 0xEA on
  each blink), the map screen drawn with its own camera (`lookAt__13GolCameraBasePfN21`, far clip 3000) and the
  markers projected into the map frame (`toMapFrame__8RouteMapP5Vec3fT1`: origin `originX`/`originY`, scale
  16x12, then 0.64/0.66). `readScbFloats` reads three floats from `LEVELS\<level>.scb`
  (GameData).
- Strings: "RRAR", "DUMY", "x", "HVhers3", "GameData", "LEVELS\%s.scb", "NEIG", and the
  track names of `loadLevelMap__8RouteMap`/`loadNeighborhoodMap__8RouteMap`.
- Data owned: `.data` `gRouteMap` (the instance), `sFastBlinkTime`, `sSlowBlinkTime` (timers);
  `.rodata` literals (the compiled ones scope `literal`).
- Types: `RouteMap` in `include/types/game.h` (layout from the constructor and the
  functions here; size 0x658).
- Versions: identical.

## Functions (ROM order)
Free functions take the map (`RouteMap*`); their placeholder-free names are pass 4's (tentative).

| Function | What | Status | Proposed name |
|---|---|---|---|
| `loadHouseStates__8RouteMapl` | house states from the level's save slots (flag 30): with `start` into unk70/shown and the route's counts, else unkE8/shown | matching (pass 13) | |
| `drawMap__8RouteMap` | the map model (unk8) with the map camera, turned by GameSubContext 0x188 | matching (pass 13) | |
| `setMapCamera` | screen camera looking down at GameSubContext 0x18C, far clip 3000 | matching (pass 13) | |
| `updateNearest` | nearest house still waiting for its paper | matching (pass 13) | |
| `drawArrow` | the "RRAR" arrow pointing to the nearest house, relative to the camera's heading | matching (pass 13) | |
| `drawMarkers` | mini map markers: screen-triangle quads, grey/green/blue by house state | matching (pass 13) | |
| `drawMarkerText` | "TEXT" for damaged subscribers (a debug leftover) | matching (pass 13) | |
| `drawMiniMap` | mini map: model, player arrow, markers (called by `RoundHud::drawMiniMap`) | matching (pass 13) | `RouteMap::drawMiniMap` |
| `drawLegend` | legend icons "SBNO"/"SBHP"/"SBAN"/"PAPR" with "NON SUBSCRIBER", "HAPPY", "ANGRY", "DELIVERED" | matching (literals compiled) | |
| `drawHouses` | house icons on the map screen, blinking, then `drawPlayerIcon` | matching (pass 13) | |
| `drawPlayerIcon` | "BFAC"/"GFAC" face while unk58 blinks | matching (pass 13) | |
| `RouteMap_Init` | clears the map, layout by screen width | matching (pass 13) | |
| `loadLevelMap__8RouteMap` | "igmap" object from `GAMEDATA\TRACKS\<track>` (bonus levels use their track) | matching (pass 13) | |
| `loadNeighborhoodMap__8RouteMap` | "nhmap" object in kind-0 levels | matching (pass 13) | |
| `readScb` | `LEVELS\<level>.scb`: floats, then per house a name, ints and position | matching (pass 13) | |
| `applyLevelPlacement__8RouteMap` | map placement from the start object's props (GameSubContext 0x188..0x1AC, RouteMap 0x648) | matching (pass 13) | |
| `loadHouses__8RouteMap` | houses by level kind, route from the save, states | matching (inlines `readScbFloats`, `placeHersHouse`, `updateMarkers`) | |
| `updateMarkerKeys` | markers' states and nearest shown marker | matching (pass 13) | |
| `update__8RouteMapUl` | per frame by state and level kind | matching (pass 13) | |
| `checkNearHouse` | fast blink; nearest house; tutorial steps 9/7 within 40 units | matching (pass 13) | |
| `countShownHouses__8RouteMap` | counts the shown houses | matching | |
| `markLostSubscribers__8RouteMap` | unk4F8: damaged subscribers | matching | `RouteMap::markLostSubscribers` (tentative) |
| `markDeliveries__8RouteMap` | unk480: 1 hit, 2 missed, 0 delivered | matching | `RouteMap::markDeliveries` (tentative) |
| `updateBlinks__8RouteMapl` | the 500 ms blinks, "NEIG" sound | matching | |
| `findHersHouse` | "HVhers3"'s house, nearest | matching | |
| `countNewSubscribers__8RouteMap`, `countLostSubscribers__8RouteMap` | counts | matching | |
| `readScbFloats` | the `.scb`'s three floats | matching | |
| `updateMarkers__8RouteMap` | markers' positions; shown = key 0x41 | matching | |
| `placeHersHouse__8RouteMapl` | the "HVhers3" house | matching | |
| `RouteMap_Release`, `func_800E38A8` | empty | matching | |
| `toMapFrame__8RouteMapP5Vec3fT1` | map-screen point to map frame | matching | |
| `drawScreen__8RouteMap` | map, player, houses | matching | |
| `drawPointer` | `drawArrow(map, device)` | matching | |
| `getNearestHouse__8RouteMapP5Vec3f` | nearest house's position | matching | |
| `findNearestShown__8RouteMapP5Vec3f` | nearest shown marker | matching (pass 13) | |
| `collectMarkers__8RouteMapl` | collects the markers | matching | |
| `drawModel__8RouteMap` | `unk8->render()` | matching | |
| `resetCamera` | the device's camera back to the screen camera | matching | |
| `setScreenCamera` | fixed screen camera at the map model | matching (pass 13) | |
| `drawMapModel` | map model (unk4) with the screen camera | matching (pass 13) | |
| `loadSubscriberStates__8RouteMap` | unkE8 from the save slots | matching | |
| `_._8RouteMap`, `__8RouteMap` | destructor, constructor | matching (pass 13) | |

## Open questions
- `GolRenderDevice::drawScreenTriangle` takes a fifth argument (both mini map calls pass 0 on the
  stack); the header has four. `drawMarkers` gets `gRoundClock->running` as an unused second argument.
- RouteMap 0x0 (loaded flag), 0x64 (pause menu "Map" option) and 0x648/0x64C (the houses' map
  offset) are written through `pad0`/`pad64`/`pad647` casts, as route.cpp and ui_level_intro.cpp
  already do; typing them needs those TUs changed in the same commit.
- `GameSubContext` 0x188 is a float (an angle for `vec3_rotate_axis_angle`) and 0x18C/0x1A4 hold Vec3f
  positions as this TU reads them; game.h has them as u32 / `GameSubContext_Sub`.

## Pass 13: built `-O3`, 44 of 45 functions match, `.rodata` complete
- The methods written twice (`placeHersHouse`, `updateMarkers`, `readScbFloats`, `findNearestShown`, `findHersHouse`) are
  the methods themselves, inlined; the constant vectors are local initialisers, which the compiler shares across the TU
  (the eye and target stand after `setMapCamera`'s literal because `aimScreenCamera`, inlined in `setScreenCamera` and
  `drawMarkers`, is defined there).
- `setMapCamera` and `applyLevelPlacement` stay in place only with getters (64 and 72 RTL instructions).
- `setScreenCamera` and `func_800E38A8` take arguments they ignore (the map; two vectors). Most free functions here pass the map
  as their first argument and are probably `RouteMap` methods.
- `drawMarkers` draws a small "x" on each house when a local flag is set; it is always 0. Its two triangles stand two loops
  deeper than the rest (two nested macros): with `cc1pln64 -dl -dg`, the references of the device and the two vertices
  need a weight of 4 to come before `sub`, `onRoute` and `house` in the allocator's order, as in the ROM.
- `drawArrow` computes the player's heading and drops it.
- Parked: `updateMarkerKeys` (tier 1, 10 of 99 instructions). The inlined `findNearestShown` sets its -1 in `$v0` after the copy of
  the player's position; the ROM has it in `$v1`, before the copy. The ROM's order (load of the count, `&pos` into `$s3`, the store of
  -1 last) is the scheduler's when the pseudo of `&pos` has two sets: an insn that sets a pseudo's only value gets top priority and
  would stand last (`birthing_insn_p`). `p = &gPlayer->pos; pos = *p; p = &pos;` gives the ROM's order with one register too many
  (pass 16: 50 wordings; a by-value `Vec3f` gives the order without `$s3`).
  Pass 17, 120 more: a `DEBUG_ASSERT` at the head of `findNearestShown`, or before its call with `p = &pos` set first, splits the block and leaves
  3 instructions (the -1 in `$v1` and stored last, as in the ROM, but `&pos` before the copy and the `li` after it); `findNearestShown` still
  matches with it. Not in the source: the ROM's `li` before the copy and `&pos` after the count's load speak against a note there. Setting the pseudo of `&pos` in the first loop too (the loops written in
  place) does nothing: combine removes that set before the scheduler counts them. An `if (gPlayer != NULL)` around the copy gives the same 3.
- Layout requests: `RouteMap` 0x648 is a `Vec2f` (the houses' offset; `ui_level_intro` reads it too), `pad0` and `pad64` are
  `s32`; `GameSubContext` 0x188 is an `f32`, 0x18C, 0x198 and 0x1A4 are `Vec3f`.
- The literal rows `D_800B699C`, `D_800B69AC`, `D_800B69B8` should take `D_<vram>` names.
