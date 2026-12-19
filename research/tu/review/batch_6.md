# TU review, batch 6 (seg2 EA5D0..EDB10, seg3 F5430..110160)

26 TUs reviewed. Every candidate was checked against its sheet. I read the asm for EAD50, F5430,
FD0A0, 108960, 10B1B0 and 110160, and the .data/.rodata asm for those TUs and for F5C80, FC500,
102110 and 103CB0. TUs whose only `open`/`open+` starts fall inside one class's vtable span, or among
the tiny per-object inline copies at an object's end, got a quick look (one paragraph each).

## A pattern worth knowing: module heap ids

Several seg3/seg2 modules each own one 4-byte `.data` word initialised to -1. It is a heap id: it
is passed to `Heap_PushId` (push heap) before `__builtin_vec_new`, then `Heap_PopId` pops.
Each module also has a one-line setter. `loadSeg3__9GameState` (game_state, the seg3 loader) calls six
setters in turn after it DMAs seg3: `World_SetHeapId`, `MaterialAnim_SetHeapId` (10B1B0), `MovieSet_SetHeapId`,
`Movie_SetHeapId` (108960), `CinemaScene_SetHeapId` (F5C80) and `ScreenFadePool_SetHeapId` (FC500). Each of these words
sits at the start of its own 0x10 `.data` slot. In F5C80 (`gCinemaSceneHeapId`), FC500 (`gScreenFadePoolHeapId`) and
FD0A0 (`gParticleEffectSetHeapId`), the other 12 bytes of the slot are **linker junk** (code fragments such as
`0x8FB00010 0x03E00008`). So the word is 4 bytes and an object boundary follows it. Two such words in
one TU therefore mean two objects. This explains the extra cuts in EAD50, FD0A0, 108960 and 10B1B0.

## seg2

### src/seg2/gol_world_entity
Purpose: the root base class of the game-object/UI hierarchy. Its vtable `_vt.14GolWorldEntity` (19 slots)
is the prefix of about 40 derived vtables in main, seg2 and seg3 (all the 76-slot UI-screen vtables
included). It also holds non-virtual base methods called from many TUs.
Rejected: `adjustColors__14GolWorldEntityP17VertexColorAdjust` and `getRotation__14GolWorldEntityP5Mat3f` (`open`) are both slots of `_vt.14GolWorldEntity`. One object.

### src/seg2/gol_entity_group — 3 objects
- **Cut `init__14ParticleSystemP11N64PlatformP15GolRenderDevicelUl` (proven).** `open+`, `.rodata`/`.data` ok. Left: the class with vtable
  `_vt.14GolEntityGroup`. All 16 of its slots in this TU lie left (80122970..801230D8, 80123264), plus its
  helper/new/delete trio 8012318C/801231D0/80123264 and its heap id `gEntityGroupHeapId` (setter
  `EntityGroup_SetHeapId`). Right: a module with its own heap id `gParticleSystemHeapId` (setter `ParticleSystem_SetHeapId`,
  called from pak_note_name). Its main function `init__14ParticleSystemP11N64PlatformP15GolRenderDevicelUl` sets up an array of 0x44-byte elements
  (`__8Particle` constructs each one). The two heap ids sit in separate 0x10 slots (d). No calls
  cross the cut (b). The left part ends in tiny inline-looking copies 80123304..80123334 (f, weak:
  3-instruction bodies).
- **Cut `load__15GolSkeletonBasePCcl` (proven).** `open+`. Right: the ".sdb" database class. Its vtable
  `_vt.15GolSkeletonBase` (10 slots, 80124840..80125060) lies wholly right, and `_vt.11N64Skeleton` (n64_skeleton, a
  derived class in main) reuses three of its slots (c). Right also has 80124D58, 80124E90/80124F2C
  (called from F5430) and the object's own tail copies (`_._12Unk_800BD370` = per-object copy behind
  `_vt.12Unk_800BD370`, 80125104..80125170). Left: the element-array module, called from FCA00, E27E0, E3450
  and 90C10 (e). No calls cross the cut (b).
- Rejected: `release__14ParticleSystem` (`open+`) is called only by `init__14ParticleSystemP11N64PlatformP15GolRenderDevicelUl` and `_._14ParticleSystem`, both
  left. `getNodeMatrix__15GolSkeletonBaselPf`, `poseAffine__15GolSkeletonBasePf`, `directionToRoot__15GolSkeletonBaselP5Vec3fT2` and `_._15GolSkeletonBase` lie inside the
  `_vt.15GolSkeletonBase` span. `isLoaded__15GolSkeletonBase` and `getFrame__15GolSkeletonBase` are tail inline copies.

### src/seg2/gol_billboard
Purpose: one class derived from the EA5D0 base. Its vtable is `_vt.12GolBillboard`; `_vt.12N64Billboard` in
n64_platform is a derived class in main.
Rejected: `setMaxDistSq__12GolBillboardf` and `setPosition__12GolBillboardP5Vec3f`. `setPosition__12GolBillboardP5Vec3f` is a slot of `_vt.12GolBillboard`, so the
class would straddle the cut. `setMaterial__12GolBillboardP11GolMaterial` and `hasImage__12GolBillboard` are tail inline copies. One object.

### src/seg2/gol_surface_device
Purpose: one small class with vtable `_vt.16GolSurfaceDevice` (75 slots; base classes in gol_render_device/tu_109C0;
`_vt.18N64OffscreenDevice` in n64_offscreen_device derives from it).
Rejected: all four `open` starts fall inside the `_vt.16GolSurfaceDevice` span. One object.

## seg3

### src/seg3/cinema_element
Purpose: the base class of scene elements. Its vtable `_vt.13CinemaElement` provides the base slots of the
F9800/FA220/FA860/FB4B0/FB9B0/FBD10 vtables. The TU also holds model lookup (": unable to find
model", ": unable to find bsp model", ": unable to find jointed model"), plus eight small dispatchers
(8012D630..8012D934). Each dispatcher calls a pointer-to-member on `this->4` and is called only from
F5C80.
Rejected: `onModelEvent__12CinemaEffectP10MovieEvent`, `onLightEvent__12CinemaEffectP10MovieEvent`, `onAmbientEvent__12CinemaEffectP10MovieEvent` and `onPlaceEvent__12CinemaEffectP10MovieEvent` (`open`). The
sections are silent, and the dispatchers have no data of their own. The only argument for a cut is
that their callers (F5C80 only) differ from those of the left part (FA220/FA860/FB9B0/FBD10). That is
not enough, so **`onModelEvent__12CinemaEffectP10MovieEvent` is a weak alternative only**. 8012D700, 8012D750 and 8012D8D8 are
identical to each other (distinct methods with the same body, not inline copies).

### src/seg3/cinema_scene
Purpose: the scene/effect loader (".ceb", ".srf", "Unable to open: ", ": Unable to find effect").
It creates the F5430-derived element objects; its heap id is `gCinemaSceneHeapId`, junk-padded.
Rejected: `func_80131400`, `getStringTable0__11CinemaScene`, `getEmbSetCount__11CinemaScene` and `getSoundBankCount__11CinemaScene` are the object's tail
of per-object inline copies (`func_80131400` behind the shared-layout table `D_80129940`). One object.

### src/seg3/cinema_screen_element
Purpose: the image scene element (": Unable to find image"), a subclass of F5430's base (vtables
`_vt.19CinemaScreenElement`, `_vt.11CinemaImage`).
Rejected: `stop__19CinemaScreenElement` and `drawContent__11CinemaImageP15GolRenderDevicellllff` (`open+`) split vtables whose slots lie on both sides.
`initScreen__19CinemaScreenElement` (`open+`) is called by 80131B84/80131C98/80131E44, and its twin 80131AA4 is called by
80131B3C. `parseScreenToken__19CinemaScreenElementP13GolFileParserUlP11CinemaSceneP15GolRenderDevice` is called by `parseImage__11CinemaImageP13GolFileParserP11CinemaSceneP15GolRenderDevice`. One object.

### src/seg3/cinema_sound
Purpose: a scene-element subclass with two vtables, `_vt.11CinemaSound` and `_vt.21CinemaPositionalSound`.
Rejected: `stop__11CinemaSound` lies inside the `_vt.11CinemaSound` span (80132530..80132944). `parsePositional__21CinemaPositionalSoundP13GolFileParserP11CinemaScene`
(`open+`) calls `parseSoundToken__11CinemaSoundP13GolFileParserP11CinemaScenel`, a static-looking helper that 80132800 (left) also calls. One object.

### src/seg3/cinema_fade
Purpose: a scene-element subclass (vtable `_vt.10CinemaFade`) that uses FC500.
Rejected: `pollFade__10CinemaFade`, `begin__10CinemaFade` and `__10CinemaFade` all fall inside the `_vt.10CinemaFade`
span (80133854..801339BC). One object.

### src/seg3/cinema_color_ramp
Purpose: a scene-element subclass (vtable `_vt.15CinemaColorRamp`).
Rejected: `resetRamp__15CinemaColorRamp`, `parseRamp__15CinemaColorRampP13GolFileParserP11CinemaScene` and `_._15CinemaColorRamp` all fall inside or end the
`_vt.15CinemaColorRamp` span (80133AF4..80133DC0). One object.

### src/seg3/screen_fade
Purpose: helpers called only by FC500 (no vtable, no data).
Rejected: `start__10ScreenFadeUllP11GolMaterialP13GolCameraBase`. `stop__10ScreenFade`, on its left, is used by `release__10ScreenFade`, on its right.
One object.

### src/seg3/screen_fade_pool
Purpose: a module with heap id `gScreenFadePoolHeapId` (junk-padded, setter `ScreenFadePool_SetHeapId`). It is created
from F5C80, uses FC110 and serves FB9B0.
Rejected: `stopFade__14ScreenFadePoolP10ScreenFade` and `startFade__14ScreenFadePoolUllP11GolMaterialP13GolCameraBase` (`open`). Both sides use FC110 and have the same
clients, and the sections are silent. One object.

### src/seg3/particle_emitter
Purpose: helpers that operate on instances of the EAD50 element-array module. They are called
from FD0A0 (".emb") and FA220.
Rejected: `update__15ParticleEmitterl`, `draw__15ParticleEmitterP15GolRenderDevice` and `_._11EmitterSlot` (`open`): one subsystem with the same
callers and callees, and the sections are silent. `release__15ParticleEmitter` calls `reset__15ParticleEmitter` (left) and
is called by `_._15ParticleEmitter`. One object.

### src/seg3/particle_effect_set — 2 objects
- **Cut `parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable` (proven).** `open+`, `.rodata` ok, `.data` ok. The `.data` piece is the
  decisive evidence. The heap id `gParticleEffectSetHeapId` (used by 80134D70, 80135300 (setter) and 801357CC) is
  followed by junk (`0xAFB00010 0x00022100 0x0C0190EC`), which is a linker pad. The next slot,
  `gEmitterDescHeapId`, is a second heap id used only by `parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable` (d). The left object ends with its
  per-object inline copies: `func_801357B0` is the copy behind `D_80129E20`, then 801357CC..801357F4
  (f). Left: the ".emb" loader. Right: a class with load 80135800, destructor pair 80135C28/80135C68,
  and 80135B74/80135B90, which FCA00 calls.
  **Against (b):** the left calls `parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable`, `_._11EmitterDesc` and `__11EmitterDesc`, which have no
  other callers. They must be non-static methods of the right-hand class. The `.data` pad outweighs
  this.

### src/seg3/menu_slider
Purpose: the base UI-screen class (76-slot vtable `_vt.10MenuSlider`, derived from EA5D0). FF430 and
107570 derive from it and call its methods.
Rejected: `setSliderValue__10MenuSliderUc` and `applyStep__10MenuSlider` (`open+`) would put `applyStep__10MenuSlider` on the right,
and it is called only by `stepAndPose__10MenuSlider` (left). `focusOut__10MenuSlider`, `_._10MenuSlider` and the `open`
starts 801360D0..80136130 are inside the `_vt.10MenuSlider` span or at its tail. One object.

### src/seg3/menu_text_scroller
Purpose: one UI-screen class (vtable `_vt.16MenuTextScroller`).
Rejected: all `open` starts (80136500..80136540) are slots of `_vt.16MenuTextScroller`. One object.

### src/seg3/menu_name_entry
Purpose: a UI screen for player/character entry ("PAPERBOY", "PAPERGIRL", " END", "%c", "SCEC",
"NGN", "NGG"; vtable `_vt.13MenuNameEntry`).
Rejected: `setName__13MenuNameEntryPCc` (`open+`). `deleteLetter__13MenuNameEntry` (right) is called only by `select__13MenuNameEntry`
(left). `focusOut__13MenuNameEntry` (`open+`) splits `_vt.13MenuNameEntry`. The remaining `open` starts are inside the
vtable span. One object.

### src/seg3/level_sign
Purpose: the level-complete/medal screen ("LEVEL", "COMPLETE!", "BRONZE", "SILVER", "GOLD",
"SCORE", "INFO", "STTutor"; vtable `_vt.9LevelSign`).
Rejected: `setNextLevelName__9LevelSignPCc` lies inside the `_vt.9LevelSign` span. One object.

### src/seg3/ui_scroll_list — 2 objects
- **Cut `render__12UiLevelIntro` (proven).** `open+`. The TU holds two 76-slot UI-screen vtables that do not
  overlap: every `_vt.12UiScrollList` slot in this TU lies in 80139DE0..8013ADF8, and every `_vt.12UiLevelIntro` slot
  lies in 8013AE00..8013B970 (c). No calls cross the cut (b). `.data` `gLevelIntroStartRequest`/`gLevelGoalTexts` is
  used only by the right; the left has no `.data` (d). The same inline virtual is emitted on each
  side, `release__12UiScrollList` ≡ `release__12UiLevelIntro` (the 12-TU copy; f). The strings change from "UI Static" /
  "UI BUTTON" to "LEVEL", "COMPLETE!", "FIREFLIES", "POINTS", "BRAINS", "FROGS", "ALIENS", "GOLD:" (e).
- Rejected: `release__12UiScrollList` and `pressCDown__12UiScrollList`..`releaseRight__12UiScrollList` (`open+`) lie inside the
  `_vt.12UiScrollList` span. `releaseDown__12UiLevelIntro` and `releaseRight__12UiLevelIntro` lie inside the `_vt.12UiLevelIntro` span.

### src/seg3/ui_title_screen
Purpose: a UI screen with a Rumble Pak prompt ("If Using a Rumble Pak%Cinsert it now", "%VABT:GO";
vtable `_vt.13UiTitleScreen`).
Rejected: all `open` starts (8013C620..8013C670) are slots of `_vt.13UiTitleScreen`. One object.

### src/seg3/ui_vertical_slider
Purpose: a UI screen derived from FE010's screen class (vtable `_vt.16UiVerticalSlider`).
Rejected: `pressDown__16UiVerticalSlider`, `_._16UiVerticalSlider` and `reset__16UiVerticalSlider` are slots of `_vt.16UiVerticalSlider`. One object.

### src/seg3/movie_camera_event
Purpose: a subclass of the 108960 object base, created by 108960 (": Unable to find named camera";
vtable `_vt.16MovieCameraEvent`). Tentatively a named camera.
Rejected: `_._16MovieCameraEvent` is a slot of `_vt.16MovieCameraEvent`. One object.

### src/seg3/movie_light_event
Purpose: another subclass of the 108960 base, created by `readLights__5MovieP13GolFileParser` (108960); vtable
`_vt.15MovieLightEvent`.
Rejected: `stop__15MovieLightEventP5MovieP13MovieListener` is a slot of `_vt.15MovieLightEvent`. One object.

### src/seg3/movie_event — 2 objects
- **Cut `load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl` (likely).** `open+` (`.rodata` ok, `.data` ok). The TU has two module heap
  ids: `gMovieHeapId` (setter `Movie_SetHeapId`; users 80140BE0, 80141C18..801420D4) and `gMovieSetHeapId`
  (setter `MovieSet_SetHeapId`; users 8014266C, 80142C0C). Both are set separately by the seg3 loader
  `loadSeg3__9GameState`, and each sits in its own 0x10 slot (d). By the pattern above, they belong to two
  objects. The cut must fall between `readCameras__5MovieP13GolFileParser` and `readMovies__11GolMovieSetP13GolFileParser`, and 80142320 is the only
  legal start there. Right: the ".cdb" loader (e), the class behind `_vt.11GolMovieSet`, accessors for
  1077B0/108210/F5C80, and the object's tail copies (`_._21GolMovieSetTextParser` behind `_vt.21GolMovieSetTextParser`).
  **Against (b):** the right calls four functions that have no other callers: `read__5MovieP11GolMovieSetP13GolFileParser` (the
  left's object-set builder), `findModels__5Movie`, `_._5Movie` and `__5Movie`. They would have to
  be non-static methods. The left, which tentatively manages camera/object sets, creates the 1077B0,
  108210, 108580 and 10B1B0 subclasses. The getter twins 801407F0 ≡ 80142E08 and 80140810 ≡ 80142DF4
  are trivial 3-instruction bodies, too weak to count. This rates `likely` rather than `proven` only
  because of the (b) items.
- Rejected: `func_80140660`, `stop__10MovieEventP5MovieP13MovieListener` and `_._10MovieEvent` (`open`). `MovieEvent_CompareEnd` and
  `MovieEvent_CompareStart` are called only by `read__5MovieP11GolMovieSetP13GolFileParser`, and `clear__10MovieEvent` only by
  80140750/801407A0. `_._21GolMovieSetTextParser` and `setListener__11GolMovieSetP13MovieListener` are tail inline copies.

### src/seg3/movie_placement_event — 3 objects
- **Cut `load__5WorldP15GolRenderDevicePCclf` (proven).** `open+`. Left: a subclass of the 108960 base. Its creator
  `read__19MoviePlacementEventP13GolFileParser` is called from 108960 (`readLights__5MovieP13GolFileParser`/`readPlacements__5MovieP13GolFileParser`), its vtable is `_vt.19MoviePlacementEvent`
  (3 slots, all left), and it has helpers 801430B4/801430E4. It has the same shape as 108210 and
  108580, which are separate TUs (c, e). The getters `getOrientation__19MoviePlacementEventP5Vec3fT1` and `getPosition__19MoviePlacementEventP5Vec3f` read fields
  0x20..0x40, which `read__19MoviePlacementEventP13GolFileParser` writes, so they stay left. Right: the ".wdb" world class (vtable
  `_vt.5World`, slots 801431F0..801471F0; `_vt.8N64Scene` in n64_scene derives from it). No calls cross
  the cut (b). Each side's `.rodata` is in order (left 8012CB30..8012CB70, right from `D_8012CB70`).
- **Cut `load__12MaterialAnimP15GolRenderDevicePCcl` (proven).** `open+`. The `.rodata` piece is the decisive evidence.
  `D_8012D000` is a 4-byte -1.0f used by `__16DirectionalLight`; it is followed by `0, 0, 0x8012249C` (a
  stale vtable slot, i.e. pad junk). Only then does `D_8012D010`/".mab" (used by 80147710..) begin. So
  an object ends between them. Further evidence: the two heap ids `gWorldHeapId` (setter 801468DC) and
  `gMaterialAnimHeapId` (setter 80147C64) (d), and two copies of the same inline-vtable function,
  `func_80147398` (behind `D_8012CE90`) ≡ `_._25GolMaterialAnimTextParser` (behind `_vt.25GolMaterialAnimTextParser`) (f). Right: the
  ".mab" loader (vtable `_vt.12MaterialAnim`, 80147710/80147CF8/80147D50), creators 80147864/801479E4 that
  build 110160 keyframe tracks, and `update__12MaterialAniml` (update all tracks).
  **Against (b):** `update__12MaterialAniml` (right) is called only by `update__5Worldl` (left, itself
  unreferenced). It operates on the right-hand class's track set, so it must be a non-static method.
- **Weak alternative: an extra cut at `setDirection__16DirectionalLightP5Vec3f` (`open+`).** 801476B0 and 801476D4 are global
  (called from 108580/108960) and come after the left object's inline-copy tail (80147398..801476A4).
  They would form a 2-function object whose `.rodata` is `D_8012D000` alone. 108960 shows that inline
  copies are not always last in an object, so I do not propose it.
- Rejected: `getPosition__19MoviePlacementEventP5Vec3f` (getter of the left class). `readMafNames__5WorldP13GolFileParser`..`_._5World` (`open+`)
  are inside the `_vt.5World` span and called by `load__5WorldP15GolRenderDevicePCclf`. `findBspModel__5WorldPCc`..`getAnimSetCount__5World`
  (`open+`) would put `setDirection__16DirectionalLightP5Vec3f`/`__16DirectionalLight`, which `build__5World`/`allocObjects__5World` call, on
  the far side of an empty-sectioned boundary. `update__12MaterialAniml` and `_._12MaterialAnim` split
  `_vt.12MaterialAnim`. `getKeyCount__12MaterialAnim` and `getTrackCount__12MaterialAnim` are tail inline copies.

### src/seg3/material_anim_track
Purpose: evaluation of keyframe-animation tracks. Every function works on one 0x18-byte record (key
array ptr, u16 counts at 4/6/8/A, float rate at 0xC, time at 0x10, flags at 0x14). `update__17MaterialAnimTracklP11MaterialKeyl`
is called by the 10B1B0 ".mab" class and by 1077B0.
Rejected: `update__17MaterialAnimTracklP11MaterialKeyl`, `func_80148000`, `stop__17MaterialAnimTrack` and `copyTiming__17MaterialAnimTrackP17MaterialAnimTrack` (`open`): same
record type throughout. `copyTiming__17MaterialAnimTrackP17MaterialAnimTrack` calls `clear__17MaterialAnimTrack`. One object.

## cuts
```
src/seg2/gol_entity_group	init__14ParticleSystemP11N64PlatformP15GolRenderDevicelUl	proven	open+; class _vt.14GolEntityGroup entirely left; separate heap ids gEntityGroupHeapId|gParticleSystemHeapId in own .data slots; no cross calls
src/seg2/gol_entity_group	load__15GolSkeletonBasePCcl	proven	open+; .sdb class (vtable _vt.15GolSkeletonBase) entirely right with its own tail copies; no cross calls with left element-array module
src/seg3/particle_effect_set	parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable	proven	open+; junk pad in .data after heap id gParticleEffectSetHeapId; right has own heap id gEmitterDescHeapId; left ends with per-object inline copies
src/seg3/ui_scroll_list	render__12UiLevelIntro	proven	open+; two disjoint 76-slot screen vtables _vt.12UiScrollList|_vt.12UiLevelIntro; right-only .data; same inline virtual emitted on both sides
src/seg3/movie_event	load__11GolMovieSetP11N64PlatformP15GolRenderDevicePCcl	likely	open+; two module heap ids gMovieHeapId|gMovieSetHeapId each with own setter called by seg3 loader; .cdb loader; but right calls 4 left-only functions
src/seg3/movie_placement_event	load__5WorldP15GolRenderDevicePCclf	proven	open+; 108960-base subclass (vtable _vt.19MoviePlacementEvent, like movie_camera_event/108580) vs .wdb world class (vtable _vt.5World); no cross calls
src/seg3/movie_placement_event	load__12MaterialAnimP15GolRenderDevicePCcl	proven	open+; junk pad in .rodata after D_8012D000 before .mab; separate heap ids gWorldHeapId|gMaterialAnimHeapId; duplicate inline-vtable copy 80147398=80147DC4
```

## purpose
```
src/seg2/gol_world_entity	root base class of the game-object/UI-screen hierarchy (vtable _vt.14GolWorldEntity prefixes ~40 derived vtables)
src/seg2/gol_entity_group	class _vt.14GolEntityGroup | element-array module with heap id gParticleSystemHeapId | ".sdb" database class (vtable _vt.15GolSkeletonBase)
src/seg2/gol_billboard	one class derived from the EA5D0 base (vtable _vt.12GolBillboard)
src/seg2/gol_surface_device	one small class (75-slot vtable _vt.16GolSurfaceDevice) derived from a main class
src/seg3/cinema_element	scene-element base class (vtable _vt.13CinemaElement), model lookup by name, member-pointer dispatchers used by F5C80
src/seg3/cinema_scene	scene/effect loader (".ceb", ".srf") creating the F5430-derived elements; heap id gCinemaSceneHeapId
src/seg3/cinema_screen_element	image scene element (": Unable to find image"), F5430 subclass
src/seg3/cinema_sound	scene-element subclass with two vtables (_vt.11CinemaSound, _vt.21CinemaPositionalSound)
src/seg3/cinema_fade	scene-element subclass (vtable _vt.10CinemaFade) using FC500
src/seg3/cinema_color_ramp	scene-element subclass (vtable _vt.15CinemaColorRamp)
src/seg3/screen_fade	helper routines used only by FC500
src/seg3/screen_fade_pool	module with heap id gScreenFadePoolHeapId, created from F5C80, uses FC110
src/seg3/particle_emitter	helpers on EAD50 element-array instances, used by FD0A0 and FA220
src/seg3/particle_effect_set	".emb" loader with heap id gParticleEffectSetHeapId | class with own heap id gEmitterDescHeapId
src/seg3/menu_slider	base UI-screen class (vtable _vt.10MenuSlider) reused by FF430 and 107570
src/seg3/menu_text_scroller	one UI-screen class (vtable _vt.16MenuTextScroller)
src/seg3/menu_name_entry	UI screen for player/character entry (PAPERBOY/PAPERGIRL, END)
src/seg3/level_sign	level-complete / medal screen (LEVEL COMPLETE!, BRONZE/SILVER/GOLD, SCORE)
src/seg3/ui_scroll_list	UI screen ("UI Static"/"UI BUTTON") | level results screen (FIREFLIES/POINTS/BRAINS/FROGS/ALIENS)
src/seg3/ui_title_screen	UI screen with Rumble Pak prompt
src/seg3/ui_vertical_slider	UI screen derived from FE010's screen class
src/seg3/movie_camera_event	108960-base subclass, tentatively a named camera ("Unable to find named camera")
src/seg3/movie_light_event	108960-base subclass created by 108960
src/seg3/movie_event	object-set manager creating 1077B0/108210/108580/10B1B0 subclasses (heap id gMovieHeapId) | ".cdb" loader (heap id gMovieSetHeapId)
src/seg3/movie_placement_event	108960-base subclass (vtable _vt.19MoviePlacementEvent) | ".wdb" world class | ".mab" loader of keyframe-animated objects
src/seg3/material_anim_track	keyframe-animation track evaluation (0x18-byte track records)
```

## Outside scope

- **`func_80148000` (material_anim_track) is not a function start.** Its only reference is
  `beqz $v0, func_80148000` inside `seekEnd__17MaterialAnimTrack`. It is the `count == 0` branch of 80147FE4
  (`this->0x10 = 0; return`). GCC does not branch across functions, so 80148000 should be absorbed
  into `seekEnd__17MaterialAnimTrack` (check pal: `seekEnd__17MaterialAnimTrack` pal 801481F4, `func_80148000` pal 80148210).
- **`gLevelGoalTexts` (ui_scroll_list `.data`) is an unsymbolized pointer table.** Its 0x74 bytes of words
  `0x8012B1A8`, `0x8012B1AC`, `0x8012B1DC`, ... `0x8012B3EC` point into ui_scroll_list's `.rodata`. The
  targets are strings ("RACE...", "The ..."), which splat shows as `.float`. They are raw words, not
  symbols, so a shifted build would break and the target strings have no labels. It is used by
  `drawGoalAndTargets__12UiLevelIntro`. The table ends with `0, 0x0C011888, 0x02202021`: junk after the table's end.
- **Labels that include pad junk:** `D_8012D000` (10B1B0 `.rodata`, 0x10 shown, should be 4 bytes;
  `0x8012249C` at +0xC is junk), `gCinemaSceneHeapId`, `gScreenFadePoolHeapId` and `gParticleEffectSetHeapId` (`.data`, 4-byte words
  followed by 12 junk bytes). These pads are object-boundary evidence, as in `docs/rom_layout.md`.
  The `.data`/`.rodata` piece cuts for FD0A0 and 10B1B0 should fall right after them.
- **`D_80129690` (cinema_element `.rodata`) is the string ": unable to find jointed model"**, shown as
  `.word`s. The neighbouring model strings decode as `.asciz`.
- **Inline-copy placement is not strictly "last in the object".** 108960 has accessor copies at
  801407D4..80140824, in the middle of an object (80140830 is `ro-no`). Treat "after the tail copies"
  as weak evidence when reviewing other TUs.
- **The heap-id idiom could be checked project-wide.** Look for a -1 `.data` word passed to
  `Heap_PushId`, with a one-line setter. Every TU holding two such words that are not adjacent most
  likely holds two objects, which makes this a cheap detector for hidden cuts.
