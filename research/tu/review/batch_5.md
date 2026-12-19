# TU review, batch 5 (seg2 `tu_C2E50` .. `gol_material_database`, 42 TUs)

Method: the `research/tu/review/seg2_*.txt` sheets, plus the asm (`asm/us/src/seg2/`, `asm/us/data/src/seg2/`)
for every candidate that was not obviously inside one vtable. All 42 TUs got a look; the one-class TUs
whose only candidates sit inside one vtable got a paragraph.

The main extra evidence is **junk words at the end of an object's `.rodata` piece**. SN pads each
object's `.rodata` to 0x10 with junk (see `docs/rom_layout.md`), so stale words inside the TU's rodata
show where an object's rodata ends. Examples: words that are not function starts (`0x800F9B64` is in the
middle of a function in game_object), ASCII (`"SGE2"`, `"r\0\0\0goDo"`, `"C%LARIHW"`), and copies of the
last slot pair of a 59-slot vtable (`0, getPosition__14GolWorldEntityP5Vec3f`). The spimdisasm labels include this junk, so
some "tables" in the sheets have one extra pointer that is really padding (see Outside scope). Where
junk appears between the rodata of two classes, the boundary is proven by the bytes themselves.

Class families in this range (the evidence for (c)):
- **C2F00 family (59/60-slot vtables)**: scripted_object is the base class (own vtable _vt.14ScriptedObject). Each
  derived class has a ctor (0x24, stores the vtable, calls _._14ScriptedObject) and a create function (0x34,
  called from game_object_manager). Single-class padded TUs: C2E50, CA7B0, CFE20, D01A0, D03F0, D04A0.
- **D0710 family (6-slot vtables)**: motion_state is the base. Each derived class has a ctor (0x24,
  calls _._11MotionState) and a create function (0x40-0x70, called from the motion_state_factory factory switch).
  Single-class padded TUs: D07B0, D0A00, D0BF0, D1840, D5660, D5D00, D6590, D6680, D71A0, D9020.
- **DE960 family (11/12-slot vtables, deeper base visual)**: each derived class has a ctor
  (0x34, calls __11WorldObject) and a dtor-like function (0x24, calls _._11WorldObject). The factories are
  in world_object_factory. Single-class padded TUs: DDE30, DE740, DE8C0, DFF10, E0080.
- **E1460 family (12-slot vtables)**: each derived class forwards most methods to the E1460 base
  (identical 0x1C forwarders in every class: per-class copies). Factories are in effect_master. Single-class
  padded TUs: E2430, E27E0, E3240, E4F80, E50C0.
- **E3380 family (no vtable)**: each class is a (base-dtor 0x1C, ctor) pair. The factories are in
  effect_database. Single-class padded TUs: E33D0, E4490, E4500, E4560, E4710.

In every family the classes that are fully padded each sit in their own object. Every TU below that
holds two classes of one family also shows a junk rodata pad between them (except CA340 B|C and
E4630, which have nothing to pad).

---

## src/seg2/tu_C2E50
Purpose: one C2F00-derived class, vtable _vt.12Unk_800B8DA0 (all 5 functions are its methods/ctor).
Candidates: reset__12Unk_800B8DA0 (`open`): rejected, it is a vtable slot of the same class.

## src/seg2/scripted_object
Purpose: the C2F00 world-object base class: own vtable _vt.14ScriptedObject, whose methods fill the 59-78-slot
vtables of every object class in seg2/seg3. It also holds the big update interpret__14ScriptedObjectPUc (0x3568) and its
helpers.
Candidates: getState__14ScriptedObject, getGroups__14ScriptedObject, targetObject__14ScriptedObject (`open`): rejected. They sit in the tail run
of unreferenced one-instruction getters/setters (offsets 0xD4-0x148 of the same object). Those are
out-of-line inline accessors of this class.

## src/seg2/pulsing_object
Purpose: three C2F00-derived classes: A (vtable _vt.13PulsingObject, advance__13PulsingObjectl-reset__13PulsingObject), B (_vt.11HouseObject,
render__11HouseObject-reset__11HouseObject), C (_vt.12BrightObject, _._12BrightObject-reset__12BrightObject).
- **Cut before render__11HouseObject: proven.** `open+`. .rodata of A (floats D_800B9500-D_800B9520, vtable,
  floats D_800B9708-D_800B9710, used by advance__13PulsingObjectl/render__13PulsingObject/reset__13PulsingObject) ends with junk
  `0x53474532` ("SGE2") at 0x800B9718, before B's vtable at 0x800B9720. The vtables are disjoint, there are no
  cross calls, and each class has its own ctor/create pair.
- **Cut before _._12BrightObject: proven.** `open+`. Vtable _vt.12BrightObject holds only C's methods. No cross
  calls. Same ctor/create layout as the single-class TUs of the family. No junk is expected: B's vtable
  ends at 0x800B9900, which is already aligned.
- Rejected: reset__13PulsingObject and advance__11HouseObjectl (`open+`), and reset__12BrightObject (`open`). Each is a slot of
  its own class's vtable.

## src/seg2/tu_CA7B0
Purpose: one C2F00-derived class (vtable _vt.12Unk_800B9AE0). Candidate reset__12Unk_800B9AE0 rejected (vtable slot).

## src/seg2/player
Purpose: the player (paperboy) class. Evidence: vtable _vt.6Player and the strings "gopapr", "SCPGIRL",
trick names (SUPERMAN, TABLETOP, HANDSTAND, TAILWHIP), cheat strings (CHEAT, IMPOSSIBLE, INHUMAN...)
and FX names (FXfont, FXquake, FXbundle, FXpowrup).
Candidates: 22 `open` starts, all in the tail isArrowRight__6Player-func_80107A24. Rejected: that run is
unreferenced getters/setters of fields 0x154-0x4FC of this class (out-of-line inline accessors).
Nothing separates them.

## src/seg2/collectable
Purpose: one C2F00-derived class (vtable _vt.11Collectable). Candidate _._11Collectable rejected (the class ctor;
its vtable is the same table).

## src/seg2/vehicle_object
Purpose: one C2F00-derived class (vtable _vt.13VehicleObject). Candidate reset__13VehicleObject rejected (vtable slot).

## src/seg2/newspaper
Purpose: one C2F00-derived class (vtable _vt.9Newspaper). It also has a lead function getThrowDistance__9Newspaper
(called from scripted_object) and two unreferenced vec3 getters/setters at the end (fields 0x14C-0x154).
Candidate advance__9Newspaperl rejected (vtable slot).

## src/seg2/character_object
Purpose: one C2F00-derived class (vtable _vt.15CharacterObject). Candidate reset__15CharacterObject rejected (vtable slot).

## src/seg2/motion_state
Purpose: the D0710 base class. It has vtable _vt.11MotionState, a ctor/dtor (_._11MotionState/__11MotionState,
called by every derived class), and default virtuals that every derived vtable shares.
Candidates: update__11MotionStatel, setParam__11MotionStateG15MotionState_Arg, init__11MotionStatelP14ScriptedObject, reverse__11MotionState (`open`). Rejected: all are
slots of _vt.11MotionState, the base's own vtable.

## src/seg2/aiming_motion
Purpose: one D0710-derived class (vtable _vt.12AimingMotion).
Candidate: _._12AimingMotion (`open+`, the ctor). Rejected: vtable _vt.12AimingMotion holds update__12AimingMotionl on the
left and begin__12AimingMotion/setParam__12AimingMotionG15MotionState_Arg on the right (one class).

## src/seg2/attached_motion
Purpose: one D0710-derived class (vtable _vt.14AttachedMotion). Candidates begin__14AttachedMotion and setParam__14AttachedMotionG15MotionState_Arg
rejected (vtable slots).

## src/seg2/chase_motion
Purpose: one D0710-derived class (vtable _vt.11ChaseMotion; big update update__11ChaseMotionl).
Candidate setParam__11ChaseMotionG15MotionState_Arg rejected (vtable slot).

## src/seg2/motion_state_factory
Purpose: the D0710-family factory. create__18MotionStateFactorylP14ScriptedObject is a switch (jtbl_800BB500) that calls the create
function of every D0710-derived class. It also has a small singleton (.data gMotionStateFactory;
shutdown__18MotionStateFactory/_._18MotionStateFactory/__18MotionStateFactory are called from game_session).
Candidate: _._18MotionStateFactory (`open`). Rejected: functions on both sides use the private gMotionStateFactory
(shutdown__18MotionStateFactory on the left, _._18MotionStateFactory/__18MotionStateFactory on the right).

## src/seg2/forward_motion
Purpose: two D0710-derived classes: A (vtable _vt.13ForwardMotion: update__13ForwardMotionl, ctor _._13ForwardMotion, create
__13ForwardMotion, begin__13ForwardMotion) and B (_vt.10GotoMotion: update__10GotoMotionl .. setParam__10GotoMotionG15MotionState_Arg).
- **Cut before update__10GotoMotionl: proven.** `open+`. A's vtable ends with junk `0x42800000 0x42800000` at
  0x800BB678 (those slots would be outside a 6-slot vtable). B's rodata starts at D_800BB680. Each class
  has its own ctor/create pair. No cross calls.
- Rejected: begin__13ForwardMotion (`open+`, a slot of A's vtable), setSpeed__10GotoMotionf (`open`, an unreferenced
  0x8 stub at the end).

## src/seg2/rotating_motion
Purpose: two D0710-derived classes: A (vtable _vt.14RotatingMotion: ctor _._14RotatingMotion, create __14RotatingMotion,
update__14RotatingMotionl, begin__14RotatingMotion, stub setRotSpeed__14RotatingMotionf) and B (_vt.11SlideMotion: update__11SlideMotionl, begin__11SlideMotion, ctor
_._11SlideMotion, create __11SlideMotion).
- **Cut before update__11SlideMotionl: proven.** `open+`. Junk `0x800F27C4 0x800F26D8 0x800F27C4` at
  0x800BB794-0x800BB79C ends A's rodata (_vt.14RotatingMotion-D_800BB790). B's floats start at D_800BB7A0.
  Separate vtables and ctor pairs.

## src/seg2/smashing_motion
Purpose: two D0710-derived classes: A (vtable _vt.14SmashingMotion: ctor _._14SmashingMotion, create __14SmashingMotion,
update__14SmashingMotionl) and B (_vt.16StationaryMotion: begin__16StationaryMotion, ctor _._16StationaryMotion, create __16StationaryMotion,
update__16StationaryMotionl).
- **Cut before begin__16StationaryMotion: proven.** `open+`. ASCII junk `"r\0\0\0" "goDo"` at
  0x800BB828 ends A's vtable. B's rodata is sStationaryMotionUp/D_800BB840. Separate classes, no cross calls.

## src/seg2/strict_path_motion
Purpose: one D0710-derived class (vtable _vt.16StrictPathMotion; big update update__16StrictPathMotionl).
Candidates: reset__16StrictPathMotion (`open`) rejected (vtable slot). setPath__16StrictPathMotionP4Path (`open`) rejected (an
unreferenced 0x8 stub at the end).

## src/seg2/wander_motion
Purpose: two D0710-derived classes: A (vtable _vt.12WanderMotion: begin__12WanderMotion, update__12WanderMotionl, ctor/create
_._12WanderMotion/__12WanderMotion) and B (_vt.15AnimationMotion: update__15AnimationMotionl, begin__15AnimationMotion, ctor/create
_._15AnimationMotion/__15AnimationMotion).
- **Cut before update__15AnimationMotionl: proven.** `open+`. A's 6-slot vtable is followed by a 7th slot pair
  `0, getPosition__14GolWorldEntityP5Vec3f`. That pair is a stale copy of the last slot of the 59-slot vtables (padding),
  ending at 0x800BB970. B's rodata starts at D_800BB970. Separate classes, no cross calls.

## src/seg2/ground_table
Purpose: two unrelated classes.
(1) __10GroundType-__11GroundTable: a singleton table of 0x2C-byte records with 8-character names.
.data gGroundTable holds the instance. game_session creates it (`new 8`, ctor __11GroundTable), loads it with
load__11GroundTablePCc(this, "LEVELS\\GROUND.PGB"), and frees it (freeEntries__11GroundTable, dtor _._11GroundTable). pgb_scb_reader
allocates and indexes it (allocEntries__11GroundTableUl, getEntry__11GroundTableUl). collision_world_object finds records by name
(findByName__11GroundTablePCc, strnicmp).
(2) attachTo__6RegionP10GameObject-func_801139BC: a 0x18-byte position that can be attached to a parent (vec3, radius
at 0xC, parent at 0x10, flag at 0x14). It has SetParent, IsWithin, Set/GetWorldPos, the trivial dtor
_._6Region and the ctor __6Region (radius = 1.0). Callers: object_table/B78F0/BFF50/BA380/C2F00/
D7A70/8BA90/8D9F0.
- **Cut before attachTo__6RegionP10GameObject: proven.** `open+`. .rodata of (1) (D_800BBA80-D_800BBA88, the floats of
  the record ctor) is followed by junk `0x801004B0` at 0x800BBA8C, which is in the middle of a
  function. (2)'s ctor uses D_800BBA90. The private .data gGroundTable is used only by (1). No cross calls,
  and the two halves have disjoint callers.
- Rejected: getEntry__11GroundTableUl, freeEntries__11GroundTable, load__11GroundTablePCc (`open+`). These are members of (1): the same
  {count, ptr} layout and the same singleton. Also rejected: setWorldPos__6RegionP5Vec3f, getWorldPos__6RegionP5Vec3f,
  copyAttached__6RegionP6Region, release__6Region, _._6Region (`open+`). These are members of (2): its ctor initialises
  exactly the fields (2)'s methods use. Several starts are `open+` only because of this one rodata pad.
  Name evidence: "LEVELS\\GROUND.PGB" for (1).

## src/seg2/visual
Purpose: the deepest base of the DE960 family. Its own vtable _vt.6Visual has 5 slots. init__6Visual is
in every family vtable. __6Visual is the base ctor (called from world_object/E1460).
Candidates: release__6Visual and _._6Visual (`open`). Rejected: vtable slots of D_800BBAA0.

## src/seg2/text_renderer
Purpose: (1) init__12TextRendererll-__12TextRenderer: the game data / front-end text module. Strings "GameData",
"FONTS", "MAINFONT", "PAPER", "TITLE", "Paperboy", "Papergirl", colour codes "%SBLK"/"%SWHT"/...;
large .data tables gMainFontGlyphs/gTitleFontGlyphs/gPaperFontGlyphs; singleton gTextRenderer; called from cinema_state/89A50/
89D80/8A2A0/8A720 and many object TUs.
(2) draw__14BspWorldObject-__14BspWorldObject: a DE960-derived class with vtable _vt.14BspWorldObject (ctor __14BspWorldObject,
called by the world_object_factory factory).
- **Cut before draw__14BspWorldObject: proven.** `open+`. Junk `0x800FF01C 0x800FEFE4` at 0x800BC328 ends
  (1)'s .rodata (last label D_800BC324, used by getAdvance__12TextRendererc), before vtable D_800BC330. Separate
  class, no cross calls. release__14BspWorldObject/load__14BspWorldObjectP10ObjectDescUcl are identical to the same methods in the
  single-class TUs DDE30, DE740, DFF10 and E0080.

## src/seg2/hidden_world_object
Purpose: one DE960-derived class (vtable _vt.17HiddenWorldObject, ctor __17HiddenWorldObject). Candidates release__17HiddenWorldObject and
_._17HiddenWorldObject rejected (vtable slots).

## src/seg2/world_object_factory
Purpose: (1) destroy__18WorldObjectFactoryP11WorldObject-getInstance__18WorldObjectFactory: a singleton manager (.data gWorldObjectFactory; dtor _._18WorldObjectFactory,
ctor __18WorldObjectFactory; its vtable _vt.18WorldObjectFactory at +8 derives from a gol_name_table class). It holds the
factories createCollision__18WorldObjectFactoryP10ObjectDescUc-createStatic__18WorldObjectFactoryP10ObjectDescUc, which `new` + construct the DE960-derived classes of collision_world_object,
DE8C0, DBE20, DDF60 and DE740 (called from game_object_manager/A2C70), state setters for game_session, and
GetInstance func_80115EC0.
(2) load__15AnimWorldObjectP10ObjectDescUcl-getPartData__15AnimWorldObject: a DE960-derived class with vtable _vt.15AnimWorldObject and string "ODB" (ctor
__15AnimWorldObject). player_world_object derives from it.
- **Cut before load__15AnimWorldObjectP10ObjectDescUcl: proven.** `open+` (.rodata: _vt.18WorldObjectFactory for (1), then "ODB"
  D_800BC410 and _vt.15AnimWorldObject for (2), with the boundary at 0x800BC410, which is aligned). The classes
  are separate, the private gWorldObjectFactory is used only by (1), and every other DE960-derived class is
  its own object. The call from (1)'s factory createAnim__18WorldObjectFactoryP10ObjectDescUc to (2)'s ctor __15AnimWorldObject is the same
  call the factory makes into other TUs' ctors.
- Rejected: _._18WorldObjectFactory (`open`), and createCollision__18WorldObjectFactoryP10ObjectDescUc, createBsp__18WorldObjectFactoryP10ObjectDescUc, createStatic__18WorldObjectFactoryP10ObjectDescUc, getInstance__18WorldObjectFactory
  (`open+`). They are all members of the manager (they use this->0x14 or gWorldObjectFactory).

## src/seg2/player_world_object
Purpose: one class derived from world_object_factory's class (2) (vtable _vt.17PlayerWorldObject). Candidate isPlayer__17PlayerWorldObject
rejected (vtable slot).

## src/seg2/world_object
Purpose: the DE960 base class (own vtable _vt.11WorldObject, whose slots fill every family vtable). It has
the large drawing/update Obb_Intersect and the base ctor/dtor __11WorldObject/func_80117AB0.
Candidates: collideSphere__11WorldObjectP14GolWorldEntityPfP5Vec3fT3, draw__11WorldObject, _._11WorldObject (`open+`) and isAnimated__11WorldObject (`open`).
Rejected: all are slots of D_800BC580.

## src/seg2/collision_world_object
Purpose: one DE960-derived class (vtable _vt.20CollisionWorldObject). It looks up names in the ground_table GROUND.PGB table
(load__20CollisionWorldObjectP10ObjectDescUcl → findByName__11GroundTablePCc). Candidates release__20CollisionWorldObject and _._20CollisionWorldObject rejected (vtable slots).

## src/seg2/trail
Purpose: unidentified graphics/2D routines. Floats 1/32, 32 and 0.5; calls into gol_material/23450;
entry points are called from trail_effect and track_obj_manager.
Candidates: lerpPoint__5TrailP5Vec3fT1P9ColorRGBAT3fT1T3 (`open`). Rejected: it is a static-looking helper called only from
addCurve__5TrailP5Vec3fl on the left. clear__5Trail (`open`): rejected, because release__5Trail (left, no
outside callers) is called from _._5Trail on the right. One object.

## src/seg2/effect
Purpose: (1) releaseResource__6Effect-func_801192EC: the E1460 base class. It has a 12-slot vtable _vt.6Effect,
ctor __6Effect, then unreferenced inline accessors of its fields 0x0-0x1C, and the empty virtuals
disable__6Effect/func_801192E8. (2) releaseResource__11EffectType4-__11EffectType4: a trivial derived class (vtable
_vt.11EffectType4) whose methods forward to (1) (dtor _._11EffectType4, ctor __11EffectType4, created by effect_master).
- **Cut before releaseResource__11EffectType4: proven.** `open+`. A's vtable is 12 slots plus junk `0x800F9B64` at
  0x800BC73C (the middle of a function in game_object). Then comes (2)'s vtable D_800BC740. The forwarders
  are the same per-class copies found in each single-class derived TU (E2430, E3240, E4F80...).
- Rejected: draw__6Effect and setup__6EffectlP10GameObjectP12EffectRecord (`open`, slots of _vt.6Effect). Also rejected:
  getPriority__6Effect, getNext__6Effect, disable__6Effect (`open+`), which are (1)'s inline accessors and empty
  virtuals (_vt.6Effect holds disable__6Effect/E8).

## src/seg2/effect_master
Purpose: (1) create__12EffectMasterPCcP10GameObject-__12EffectMaster: the manager of the E1460 family. Strings "OBF", "Master.EDB",
"FX"; singleton .data gEffectMaster and D_80129580. It has factories newTrailEffect__12EffectMaster-newEffectType1__12EffectMaster for the
classes in E50C0/E1460/E27E0/E2430/E3240/E4F80, and entry points for game_session_frame/86D20/8A720 that drive
effect_database/E4DB0. (2) update__11ModelEffectl-__11ModelEffect: an E1460-derived class (vtable _vt.11ModelEffect, ctor
__11ModelEffect).
- **Cut before update__11ModelEffectl: proven.** `open+`. (1)'s rodata (strings D_800BC7B0-D_800BC7C0) ends with
  junk `0x8012253C 0 0x80122520` at 0x800BC7C4. (2)'s rodata starts at D_800BC7D0. The .data order agrees
  (gEffectMaster/80 for (1), gEffectResources for (2)). (1) calls (2)'s ctor __11ModelEffect, the same way it
  calls the ctors in the other family TUs.
- Rejected: requestResource__12EffectMasterP6Effect, newEffectType4__12EffectMaster, newEffectType1__12EffectMaster (`open`). These are inside (1): small getters
  and the factory run.

## src/seg2/palette_cycle_effect
Purpose: one E1460-derived class (vtable _vt.18PaletteCycleEffect). Candidates takeResource__18PaletteCycleEffectP8TrackObj, release__18PaletteCycleEffect and
_._18PaletteCycleEffect rejected (vtable slots).

## src/seg2/particle_effect
Purpose: one E1460-derived class (vtable _vt.14ParticleEffect) and two global helpers. emitText__14ParticleEffectPCcP10GameObject and
emit__14ParticleEffectP10GameObjectP5Vec3fl are called from many object TUs; they use the text_renderer game-data singleton D_80129060.
Candidate emitText__14ParticleEffectPCcP10GameObject (`open`): rejected. The class's first method update__14ParticleEffectl would stay on the
left with the rest of its vtable on the right, and it calls emit__14ParticleEffectP10GameObjectP5Vec3fl, which is on the right.
Candidates getHeight__14ParticleEffect and setWidth__14ParticleEffectf (`open`): rejected, they are unreferenced inline accessors
at the end.

## src/seg2/effect_type2
Purpose: one E1460-derived class (vtable _vt.11EffectType2). Candidates draw__11EffectType2 and update__11EffectType2l
rejected (vtable slots).

## src/seg2/effect_database
Purpose: the manager of the E3380 family. It derives from E3380 (ctor __14EffectDatabase, dtor
_._14EffectDatabase, singleton gEffectDatabase) and holds a pointer array at 0x20/0x24/0x28: Add add__14EffectDatabaseP12EffectRecordPCc,
Find-by-name findByName__14EffectDatabasePCc, Grow func_8011BFD4. Factories addType1__14EffectDatabasePCc-addType4__14EffectDatabasePCc (called from
edb_reader) create the classes of effect_type_records (x2), E4500, E4710, E4560, E4490 and E33D0.
Candidates: releaseParticle__14EffectDatabaseP20ParticleEffectRecord (`open`). Rejected: a helper called only from releaseAll__14EffectDatabase (left), which
also calls releasePaletteCycle__14EffectDatabaseP18PaletteCycleRecord/814/824 on the right. findByName__14EffectDatabasePCc, _._14EffectDatabase, __14EffectDatabase (`open`):
rejected, they are the same class (the fields 0x20-0x28 are used on both sides).

## src/seg2/effect_type_records
Purpose: two E3380-derived classes without vtables. Each is a (dtor _._17EffectType2Record / _._17EffectType1Record
calling the base dtor _._12EffectRecord, ctor __17EffectType2Record / __17EffectType1Record calling __12EffectRecord) pair.
They are created by the separate factories addType2__14EffectDatabasePCc and addType1__14EffectDatabasePCc in effect_database.
- **Cut before _._17EffectType1Record: likely.** `open`; no .rodata/.data, so sections say nothing. Every
  other class of the family (E33D0, E4490, E4500, E4560, E4710) is exactly this pair in its own padded
  object. _._17EffectType2Record is one of 6 identical per-object copies (one in each of those TUs). Each of
  the 7 classes has its own factory.

## src/seg2/effect_resource_list
Purpose: one class: a named-entry list. Ctor __18EffectResourceList sets 0x0 = 7 and clears 0x4-0x10. There is
an array of 16-byte entries at 0x4/0x8/0xC with names at +8 (Find claimByName__18EffectResourceListPCcP6Effect, Add/Grow
addNamed__18EffectResourceListPCcP8TrackObj/add__18EffectResourceListP8TrackObj, Clear clear__18EffectResourceList, trivial dtor _._18EffectResourceList). It is used by
effect_master/E27E0/E50C0/E3450/E4DB0.
Candidates: claimAny__18EffectResourceListP6Effect (`open`). Rejected: it calls claimSlot__18EffectResourceListP6EffectUl, which has no outside callers
and is on the left. update__18EffectResourceListPv and _._18EffectResourceList (`open`): rejected, they are the ctor/dtor and
accessors of the same layout (clear__18EffectResourceList frees 0x4 and resets 0x0 = 7, like the ctor).

## src/seg2/effect_resources
Purpose: wrappers called from effect_master (one call each) that forward to the effect_resource_list list class; they
use the .data gEffectResources of effect_master's class.
Candidates initKinds__15EffectResources and __15EffectResources (`open`) rejected: there is no evidence for a cut, and the
functions are uniform.

## src/seg2/effect_type1
Purpose: one E1460-derived class (vtable _vt.11EffectType1). Candidates draw__11EffectType1 and update__11EffectType1l
rejected (vtable slots).

## src/seg2/gol_bsp_model_entity
Purpose: one class derived from the gol_material/23450 class (25-slot vtable _vt.17GolBspModelEntity).
Candidate setModelTree__17GolBspModelEntityP12GolModelBaseP7BspTreef rejected (vtable slot).

## src/seg2/gol_bounding_volume
Purpose: the ".bvb" file loader/renderer. Private .data gBoundingVolumeHeapId and .bss sRayDelta-D_80129680.
func_80120B94 is a slot of the 21-slot table D_800BCCC0 (shared with gol_text_parser/43DD0/49630). The TU
ends with the usual run of unreferenced inline copies.
Candidate getVertices__17GolBoundingVolume (`open`): rejected, it is in that inline-copy tail.

## src/seg2/gol_image_database
Purpose: (1) load__16GolImageDatabaseP15GolRenderDevicePCcl-setNext__16GolImageDatabaseP16GolImageDatabase: the ".idb" file class. Vtable _vt.16GolImageDatabase, the 21-slot table
D_800BCDC8 with func_80121214, and a tail of unreferenced inline copies hasImages__16GolImageDatabase-setNext__16GolImageDatabaseP16GolImageDatabase
(identical copies in many TUs). (2) open__16GolImgFileWriterPCc-__11PackedColor: a class with vtable _vt.16GolImgFileWriter
(derived from a gol_img_file class). It formats "\nFile: " (open__16GolImgFileWriterPCc); ctor func_80121578.
- **Cut before open__16GolImgFileWriterPCc: proven.** `open+`. ASCII junk `"AL%C" "RIHW"` at 0x800BCEC8 ends (1)'s
  rodata (after vtable _vt.16GolImageDatabase). (2)'s rodata (D_800BCED0, "\nFile: ", _vt.16GolImgFileWriter) follows.
  Separate classes, no cross calls. The structure also matches E7550 (".bvb") and E9AE0 (".mdb"):
  a file class, a 21-slot table member, then inline copies, and there the object ends (per-object
  inline copies, (f)).
- Rejected: hasImages__16GolImageDatabase, setColorKey__16GolImageDatabaseUlP9ColorRGBA, setImageFlags__16GolImageDatabaseUlUs (`open+`): they are inside (1)'s inline-copy
  tail. _._16GolImgFileWriter (`open+`): a slot of (2)'s vtable.
- Weak alternative, not proposed: set__11PackedColorT0/__11PackedColor, two 4-byte colour helpers (copy;
  set to 0xFFFFFFFF) called from movie_light_event/108960/10B1B0. They could be a tiny separate object, but
  nothing positive supports a cut before set__11PackedColorT0 (`open`).

## src/seg2/gol_material_database
Purpose: the ".mdb" file class (vtable _vt.19GolMaterialDatabase; func_80122178 is in the 21-slot table D_800BD0A0),
ending with inline copies.
Candidates: loadMaterials__19GolMaterialDatabase (`open+`). Rejected: a helper called from load__19GolMaterialDatabaseP15GolRenderDevicePCcl (left) and
createFromSource__19GolMaterialDatabaseP15GolRenderDeviceP14MaterialSourceUl (right). reloadMaterials__19GolMaterialDatabase and clear__19GolMaterialDatabase (`open+`): rejected, they are slots of
D_800BD150. findMaterial__19GolMaterialDatabasePCc and setNext__19GolMaterialDatabaseP19GolMaterialDatabase (`open`): rejected, they are in the inline-copy tail.

---

## cuts
src/seg2/pulsing_object	render__11HouseObject	proven	junk "SGE2" at 800B9718 ends class A rodata; vtables _vt.13PulsingObject/_vt.11HouseObject disjoint, no cross calls
src/seg2/pulsing_object	_._12BrightObject	proven	open+; vtable _vt.12BrightObject holds only this side; own ctor/create pair like the single-class C2F00-family TUs
src/seg2/forward_motion	update__10GotoMotionl	proven	junk 42800000x2 after vtable _vt.13ForwardMotion ends class A rodata; class B vtable _vt.10GotoMotion, own ctor/create
src/seg2/rotating_motion	update__11SlideMotionl	proven	junk 800F27C4.. at 800BB794 ends class A rodata; class B vtable _vt.11SlideMotion, own ctor/create
src/seg2/smashing_motion	begin__16StationaryMotion	proven	ASCII junk at 800BB828 after vtable _vt.14SmashingMotion; class B vtable _vt.16StationaryMotion, own ctor/create
src/seg2/wander_motion	update__15AnimationMotionl	proven	stale slot pair (0,getPosition__14GolWorldEntityP5Vec3f) pads vtable _vt.12WanderMotion; class B rodata from D_800BB970, vtable _vt.15AnimationMotion
src/seg2/ground_table	attachTo__6RegionP10GameObject	proven	junk 801004B0 at 800BBA8C ends GROUND.PGB table rodata; private gGroundTable left only; attachable-position class right
src/seg2/text_renderer	draw__14BspWorldObject	proven	junk at 800BC328 ends game-data rodata; DE960-derived class with vtable _vt.14BspWorldObject follows
src/seg2/world_object_factory	load__15AnimWorldObjectP10ObjectDescUcl	proven	open+; singleton manager (gWorldObjectFactory, vtable _vt.18WorldObjectFactory) left, DE960-derived "ODB" class (vtable _vt.15AnimWorldObject) right
src/seg2/effect	releaseResource__11EffectType4	proven	junk 800F9B64 at 800BC73C ends base vtable _vt.6Effect; derived forwarding class (vtable _vt.11EffectType4) right
src/seg2/effect_master	update__11ModelEffectl	proven	junk at 800BC7C4 ends manager rodata (OBF/Master.EDB/FX); E1460-derived class (vtable _vt.11ModelEffect) right; .data order agrees
src/seg2/effect_type_records	_._17EffectType1Record	likely	second E3380-derived dtor/ctor pair; every other class of the family is its own padded object; separate factories
src/seg2/gol_image_database	open__16GolImgFileWriterPCc	proven	ASCII junk at 800BCEC8 ends .idb class rodata after inline-copy tail; "\nFile:" class (vtable _vt.16GolImgFileWriter) right

## purpose
src/seg2/tu_C2E50	C2F00-derived world-object class (vtable _vt.12Unk_800B8DA0)
src/seg2/scripted_object	world-object base class (vtable _vt.14ScriptedObject) shared by all 59-78-slot object vtables; big update interpret__14ScriptedObjectPUc
src/seg2/pulsing_object	three C2F00-derived classes (vtables _vt.13PulsingObject, _vt.11HouseObject, _vt.12BrightObject)
src/seg2/tu_CA7B0	C2F00-derived class (vtable _vt.12Unk_800B9AE0)
src/seg2/player	player (paperboy/papergirl) class: "gopapr", trick names, cheat strings, FX names (vtable _vt.6Player)
src/seg2/collectable	C2F00-derived class (vtable _vt.11Collectable)
src/seg2/vehicle_object	C2F00-derived class (vtable _vt.13VehicleObject)
src/seg2/newspaper	C2F00-derived class (vtable _vt.9Newspaper) plus lead function getThrowDistance__9Newspaper
src/seg2/character_object	C2F00-derived class (vtable _vt.15CharacterObject)
src/seg2/motion_state	D0710 base class (vtable _vt.11MotionState, ctor/dtor, default virtuals) of the 6-slot object family
src/seg2/aiming_motion	D0710-derived class (vtable _vt.12AimingMotion)
src/seg2/attached_motion	D0710-derived class (vtable _vt.14AttachedMotion)
src/seg2/chase_motion	D0710-derived class (vtable _vt.11ChaseMotion)
src/seg2/motion_state_factory	D0710-family factory (switch jtbl_800BB500 over all create functions) and singleton gMotionStateFactory
src/seg2/forward_motion	two D0710-derived classes (vtables _vt.13ForwardMotion, _vt.10GotoMotion)
src/seg2/rotating_motion	two D0710-derived classes (vtables _vt.14RotatingMotion, _vt.11SlideMotion)
src/seg2/smashing_motion	two D0710-derived classes (vtables _vt.14SmashingMotion, _vt.16StationaryMotion)
src/seg2/strict_path_motion	D0710-derived class (vtable _vt.16StrictPathMotion)
src/seg2/wander_motion	two D0710-derived classes (vtables _vt.12WanderMotion, _vt.15AnimationMotion)
src/seg2/ground_table	GROUND.PGB record table singleton (gGroundTable) and a parent-attachable position class
src/seg2/visual	deepest base class (vtable _vt.6Visual) of the DE960 family
src/seg2/text_renderer	game data/front-end text module (GameData, FONTS, Paperboy/Papergirl, colour codes) and a DE960-derived class (vtable _vt.14BspWorldObject)
src/seg2/hidden_world_object	DE960-derived class (vtable _vt.17HiddenWorldObject)
src/seg2/world_object_factory	singleton manager with factories for DE960-derived classes (gWorldObjectFactory) and the "ODB" DE960-derived class (vtable _vt.15AnimWorldObject)
src/seg2/player_world_object	class derived from world_object_factory's "ODB" class (vtable _vt.17PlayerWorldObject)
src/seg2/world_object	DE960 base class (vtable _vt.11WorldObject) of the D_800BC3xx-6xx class family
src/seg2/collision_world_object	DE960-derived class (vtable _vt.20CollisionWorldObject) using the GROUND.PGB table lookup
src/seg2/trail	unidentified graphics/2D routines (1/32 scaling), entry points for trail_effect and track_obj_manager
src/seg2/effect	E1460 base class (vtable _vt.6Effect) and a trivial forwarding subclass (vtable _vt.11EffectType4)
src/seg2/effect_master	E1460-family manager ("OBF", "Master.EDB", "FX"; factories) and an E1460-derived class (vtable _vt.11ModelEffect)
src/seg2/palette_cycle_effect	E1460-derived class (vtable _vt.18PaletteCycleEffect)
src/seg2/particle_effect	E1460-derived class (vtable _vt.14ParticleEffect) plus global helpers emitText__14ParticleEffectPCcP10GameObject/emit__14ParticleEffectP10GameObjectP5Vec3fl
src/seg2/effect_type2	E1460-derived class (vtable _vt.11EffectType2)
src/seg2/effect_database	E3380-derived manager (singleton gEffectDatabase, named pointer array) with factories for the E3380 family
src/seg2/effect_type_records	two E3380-derived classes (dtor/ctor pairs, no vtable)
src/seg2/effect_resource_list	named-entry list class (16-byte entries, Find/Add/Clear)
src/seg2/effect_resources	wrappers for effect_master over the effect_resource_list list class
src/seg2/effect_type1	E1460-derived class (vtable _vt.11EffectType1)
src/seg2/gol_bsp_model_entity	class derived from the gol_material/23450 class (vtable _vt.17GolBspModelEntity)
src/seg2/gol_bounding_volume	".bvb" file loader/renderer class
src/seg2/gol_image_database	".idb" file class and a "\nFile:" class (vtable _vt.16GolImgFileWriter)
src/seg2/gol_material_database	".mdb" file class (vtable _vt.19GolMaterialDatabase)

## Outside scope

- **Misplaced function starts (branch targets split off as functions):**
  - `func_80115EB8` (world_object_factory) is the tail of `attachDevice__18WorldObjectFactory`. `attachDevice__18WorldObjectFactory` branches to it with
    `beqz $v0, func_80115EB8`, and the code falls into it with no return of its own.
  - `func_8011C7E4` and `func_8011C7EC` (effect_resource_list) are the two return paths of `canClaim__18EffectResourceListSc`
    (`bnez .., func_8011C7EC`, `beqz .., func_8011C7E4`).
- **Junk counted as table slots.** spimdisasm's rodata labels include the junk padding at the end of
  an object's .rodata, so `tools/tu_evidence.py` counts junk words that look like function pointers as
  table slots:
  - _vt.12WanderMotion (wander_motion) has 6 real slots. Its 7th pair `0, getPosition__14GolWorldEntityP5Vec3f` is padding (hence the
    spurious "elsewhere gol_world_entity:1").
  - _vt.11EffectType4 (effect) has 12 real slots. Its 13th pair `0, getAxes__14GolWorldEntityP5Vec3fT1` is padding.
  - _vt.6Effect ends in junk `0x800F9B64`.
  - Other vtable labels with trailing junk: _vt.13ForwardMotion, _vt.14SmashingMotion, _vt.16GolImageDatabase and D_800BCEE0.
  - Float labels with trailing junk: D_800BBA88, D_800BB790, D_800B9710, D_800BC324 and D_800BC7C0.

  These junk words are pad bytes. The coordinator may want `sect_split`/`tu_owner` and the sheet tool
  to treat them as padding (and, after these cuts, as `.rodata` piece ends). A quick scan of seg2
  `.rodata` for words that are not function starts, ASCII, or stale vtable pairs right before a 0x10
  boundary would find more hidden boundaries cheaply.
- **Pattern worth exploiting elsewhere:** in the D0710 and C2F00 families, every class's ctor (0x24)
  and create function (0x34-0x70) are emitted next to its methods. In the E7550/E8FD0/E9AE0 file
  classes, the object ends with a run of unreferenced inline accessor copies.
- gEffectDatabase (in effect_master's .data) is the E3450 manager's singleton: E3450's ctor/dtor write it, and
  effect_master's create__12EffectMasterPCcP10GameObject reads it. The ownership is consistent with link order (a global defined in
  the E1810 manager file), so no change is needed. Noted only because the writes are in another TU.
