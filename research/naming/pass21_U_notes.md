# Pass 21, worker U: notes

Fields and functions are in `pass21_U_fields.tsv` and `pass21_U_names.tsv`. Line numbers are those of the working tree while
the coordinator was editing it.

## Names already given that the code contradicts (renames to decide)
`method_rename.py` takes only `func_`/`vfunc` names, so these are not in the names file.

| Now | Should be | Proof |
|---|---|---|
| `GameObject::keepsSoundVolume` | `isPlayerObject` | flag 0x200 is set only by `Player::reset`; `CollisionGrid::handleContact` uses it to tell the player from the other object; `SfxVoice::fadeOut` is one more user |
| `GameObject::canPlaySounds` | `isRunning` | `GameObjectManager::update` and `ScriptedObject::advance` run the object only when it is true (awake or always active, not retired) |
| `GameObject::soundsEnabled`, `enableSounds`, `disableSounds` | `isAlwaysActive`, `setAlwaysActive`, `clearAlwaysActive` | flag 0x8, set by `makeObject` for `OBB_VAR_ALWAYSACTIVE` |
| `UiManager::setTrickScore`, `getTrickScore` | `setTrickTime`, `getTrickTime` | OBB `ADDTIME` passes the seconds it adds to the clock; `RoundHud::draw` prints "+n" on "TIME"; the score is `trickPoints` |
| `RoundHud::offsetScoreText`, `offsetSubText` | `offsetTimeText`, `offsetPointsText` | the texts they move: `unkAA` on "TIME", `unk9E` on "SUB" or "SCOR" |
| `RoundHud::flashHighlight` | `flashCount` | `unk0` scales and colours the count on "SUB" (`drawScore`); the "IHLT" icon never reads it |
| `UiRoundResults::countMissedHouses` | `countGainedSubscribers` | counts `unkE8` (subscriber now) without `unk70` (subscriber at the start) |
| `UiCommandRegistry::clearFlag` | `clearCommandCount` | `unk8C4` is the number of commands `Ldb_ReadCommand` read |
| `LevelTable::isScoredLevel` (G) | `showsTargetArrow` | `Player::render` draws the arrow to the nearest target when it is true; it tests the "Arrows" option |
| `TrickCounter::unk2C`, `showAward(lbl, a2, a3)` (P) | `seconds`, `(label, points, seconds)` | `showAward` prints `a3` through `setTrickScore` |
| `GameSettings::unk1E` (G) | `turnSensitivity` | "Turning Sensitivity" slider "SE4"; `DrivingMotion::unk44` (P) is the factor made from it |
| `GameSubContext::unk5C8` (G) | `skipMovie` | `func_800D966C` sets it, `CinemaState::update` moves to the next movie |
| `UiTitleScreen::target`, `startTarget`, `axis` | `up`-like, `startUp`, `forward` (`GameObject::up` is taken: `viewUp`, `startViewUp`, `viewDir`) | `placeCamera` calls `setForwardUp(&axis, &look)`, `look` being `target` turned about `axis`: the camera rolls about its view direction |
| `ObjectRecord_Props7::color2` | `clearColor` | LDB keyword ClearColor; `UiBackgroundItem::render` clears with it |
| `UiLevelDb::name` | `dirName` | `load` copies `dir` into it; the database's name is at 0x6C |

`GameObject::flags`: `GAMEOBJ_SOUND_4` is awake, `GAMEOBJ_SOUND_8` always active, `GAMEOBJ_LISTED` (0x80) the opposite of its comment
(`setPassThrough` takes the object out of the collision grid and sets it: `GAMEOBJ_PASS_THROUGH`), `GAMEOBJ_NO_Z` is `isOnGround`,
0x10 slowed (`freeze`), 0x100 collide object, 0x200 the player, 0x400 house object, 0x4000 variant set, 0x10000 paper, 0x20000 scored.

## Type changes
- `RouteMap` 0x000: `u8 pad0[4]` is `s32` (`RouteMap_Init` 0, `loadHouses` 1; never read): `loaded`.
- `RouteMap` 0x064: `u8 pad64[4]` is `s32 miniMapShown` (option "PAGM" "Map: On"/"Map: Off" in game_session_frame; `RoundHud::drawMiniMap`).
- `RouteMap` 0x648: in `pad647`, `Vec2f mapOffset` (`MAP_OFFSET`, `applyLevelPlacement`, `drawSubscriberHits`); `pad647` is one byte.
- `RouteMap` 0x03C: `void*` is `GameObject*` (`placeHersHouse`, `findHersHouse`).
- `GameSubContext` 0x188 `f32 mapAngle`, 0x18C `Vec3f mapEye`, 0x198 `Vec3f mapScreenEye`, 0x1A4 `Vec3f miniMapOffset` (route_map reads all four through casts).
- `UiLevelIntro` 0x194, 0x1AC, 0x1B8: `Vec3f`; 0x1A4: `Vec2f` (copies of the above). `UiLevelIntro_Pair` then has no use.
- `ObjectRecord_Props4` 0x88: `Vec3f unk88` is `f32 mapAngle; Vec2f mapOffset;`, 0x94 `unk94` is `Vec3f miniMapOffset`, 0xA4..0xAC `unkA4/A8/AC` are `Vec3f mapScreenEye`
  (`Ldb_ReadProps` case 4; `RouteMap::applyLevelPlacement`). LDB keyword 0x90 can be named MiniMapOffset.
- `ObjectRecord_Props3` 0x54: `rowSpacing` is `f32` (`Ldb_ReadProps` writes, `UiScrollList::getRowSpacing` reads it as one); `UiManager::get/setTimeValue` use the word as an `s32` of "TIME"'s block.
- `ObjectRecord_Props6_Entry`: `char text[0x20]`, not `u8` and padding.
- `ObjectRecord_Props7` 0x54: `ColorRGBA`.
- `UiCommandRegistry` 0x8C5: `ColorRGBA colors[4]`, then 3 bytes (`setColor` in ldb_reader).
- `UiLevelDb` 0x48: `UiManager*`. `ObjectTable` 0x1C: `CameraRig*`.
- `RoundHud` 0x24, 0x2C, 0x34: pairs (x, y), could be three `Vec2f`; only single-component reads, so left as floats.
- `GameObject` 0xC8: `s32`, 0xA0 when built, never read.

## Wrong comments
- `route_map.cpp:338` (`drawMarkers`): the colours are: blue off the route (bonus levels), green a subscriber still waiting, grey a served one or a
  non-subscriber. `unk5E8` gates the served ones, `unk5E4` the non-subscribers.
- `game.h`, `RouteMap::unk4`: the "igmap" model is drawn with the fixed screen camera (`setScreenCamera`); the map camera draws `unk8`. `unk60` is not only
  `ModelEffect::draw`'s: it is the "Arrows" option.
- `ui_round_results.h:26`: 0x198 "houses marked but not delivered to" is the subscribers gained. `houses` (0x1A8) is the subscribers at the round's start, not
  "houses delivered to"; `subscribers` (0x1A9) those after it.
- `ui_round_results.cpp:208`, `:222`, `:477`, `:498`: the same: the rating is chosen by the subscribers gained (local `missed`), the mailbox "+n" is their
  number, the local `delivered` is "was a subscriber".
- `round_hud.h`: `unk0` is the "SUB" count's flash, `unk14` the boss's remaining, `unk18` the health, `unk20` the level's remaining count at the start.
- `round_hud.cpp:336`, `:567`, `:575` and the locals `subscribers` of `drawCrashQuip`, `drawPowerUp`, `blinkOn`: `GameSubContext::unkFE` is the health (`resetHealth`,
  `takeDamage`), so the quips show with no health left, and "IHLT" is the health icon and blinks as the health falls.
- `ui_manager.cpp:1428`: the time a trick or `ADDTIME` gave, not a score. `scripted_object.cpp`, case `OBB_ADDTIME`: "shown as a trick score", the same.
- `ui_title_screen.h`: "eye, target and up" are eye, up and direction (docs/resources.md, LDB Camera). `timer` counts up to 2 s and wraps: the prompt appears
  at the first wrap, then "%VABT:GO" blinks (shown while `timer` > 1000).
- `level_sign.cpp:53`, `:55`, `:60`: three comments stand above the wrong functions: 53 is `beatenLevel`'s; 60, "is open", should say "is not open yet".
- `level_table.cpp:745`: see `isScoredLevel` above.
- `game_object.h:29`, `:98`: see the flags above; 0xD0 is set by `retire`, and stops the object, not only its sounds.
- `ui_manager.cpp` 1167..1284 and `ui_manager.h:21`, `:39`: the tables are `gFrontEndActions`, `gLevelActions`, `gCinemaActions`, `gPakCheckActions`, `gPreGameActions`, `gPaperActions`.
- Old `D_`/`func_` names of vtables, constructors and destructors stand in the class comments of `level_sign.h`, `menu_name_entry.h`, `menu_slider.h`, `menu_text_scroller.h`,
  `ui_command_registry.h`, `ui_level_db.h` (`D_80127530` is `gUiLevelDb`), `ui_level_intro.h`, `ui_round_results.h`, `ui_scroll_list.h`, `ui_title_screen.h`, `ui_vertical_slider.h`;
  `game_object.h:21`, `:34` (`remove`, `hide`). Old `vfuncN`: `ui_element.h:12`, `ui_scroll_list.h:9`, `level_sign.h:18`, `menu_name_entry.h:10`, `object_table.cpp`, `game_object.cpp:173`, `:325`, `game_object_manager.cpp`.

## Odd code
- `TextRenderer::getGlyphBearing` indexes `objs` (one object per colour) with a glyph index.
- `drawMarkers`: `blink` is never set, so the 100 ms blink (`unk40`) has no effect.
- MenuInput's R button (codes 20/21) sends actions 9/10, which `handleAction` does not handle.

## Left unnamed
- `RouteMap` 0x0C..0x1A: layout numbers by screen width, never read. 0x640, 0x645, 0x646: only zeroed.
- `UiElement::unk14C`: only zeroed. `UiLevelIntro::unk188` (0), `unk18C` (1000): only set when built.
- `UiManager::unk20`: the third argument of `LevelDb::createObject` (what `makeObject` calls `fromTrackObjDir`), passed on to the parts and used for nothing.
- `UiManager::unk60`, `unk64`, `unk68`, `unk6C` (-1), `unkB0`, `unkB8`, `unkBC` (1), `unkC0`: set by `setup` and by accessors nothing calls; so `func_800DFB48`, `6C`, `78`,
  `A8`, `func_800DFC54`, `5C`, `64`, `7C`, `84`, `8C` stay.
- `UiRoundResults::unk194`, `unk19C`, `unk1A4`, `unk1AC`, `unk1B8`: zeroed or untouched. `UiTitleScreen::unk1A0`, `unk1AC` (0.05), `unk1E8`: set, never read.
- `HighScoreEntry::unk4`: -1, never read. `TextRenderer_Glyph::unk2`: never read.
- `CheatEntry::unk4`: 1 when the cheat's own name was enough (no text stored) and on reset; saved to the pak, never read back.
- `CheatCodes::unk22C`, `unk230`, `unk234`, `unk23C` and their setters `func_800E89D4`, `C4`, `B4`, `func_800E8A80`; `func_800E89A4`, `E4`, `F4`, `func_800E8A04` (GameSubContext fields): no caller, not in the
  table, no string. `unk23C` makes `TrackObjManager::drawWorld` call the device's empty `vfunc50`.
- `MenuNameEntry::unk19C` and `func_80137080`/`func_80137088` (clear, set): set when the focus goes down from the field to the keys, cleared at " END"; never read.
- `ObjectRecord::unkA`, `unkC`, `unkE`, `unk44`: only zeroed. `unk4B`: LDB 0x3C, never read.
- `ObjectRecord_Props4::unk64`, `unk68`, `unkA0` (-1): only set when built.
- `GameObjectManager::unk4D8` and `func_800F40D4`: 1 when built, 0 each `runFrame`, never read.
- Flag 0x2000 (`GAMEOBJ_2000`, `bit13`, `func_800FA900`, `func_800FA910`, `func_800F153C`, `func_800F1548`): its setters have no caller; when set the cheats give the player no power-up.
- `D_8012795C`, `func_80139D74`: only ever set to 0. `D_80127B18`, `D_80127B1C`: nothing refers to them.
- Empty bodies: `func_800DC160`, `func_800E38A8` (takes a map point in and out, does nothing), `func_800F1F4C`, `func_800F9EE4` (called); `func_800D9FAC`, `func_800DA580`, `func_800DC1EC`,
  `func_800EB834`, `func_800F40DC`, `func_80139A7C`, `func_80139BF4`, `func_80139C90`, `func_8013B6AC`, `func_8013EFB4` (not called). `func_800F97B0` returns 0, not called.
