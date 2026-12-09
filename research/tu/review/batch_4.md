# TU review, batch 4 (seg2 input_handler .. game_object)

26 TUs, all read against the sheets and the asm (us; pal only where a section question needed it).
Every TU got at least a look at the functions around each `open`/`open+` candidate; the
big ones (menu_input, input_router, object_table, world_collision, house_events) were read in full around the cuts.

Result: 4 cuts (2 proven, 2 likely). 22 TUs look like one object each.

Two patterns recur in this batch:

- **Singleton classes end their file.** A class whose ctor stores `this` in a private `.data`
  word (and whose dtor clears it) has its dtor+ctor pair as the last two functions of the
  object: input_router (gInputRouter), headline_db (gHeadlineDb), route_map (gRouteMap), screen_table
  (gScreenTable), tutorial (gTutorial), script_cache (gScriptCache), object_record_list (gObjectRecordList), object_desc_db,
  house_events (gRoute), ui_commands (gUiCommandRegistry). Only per-object copies of small inline helpers
  come after the pair (e.g. input_router 0x800D5E90/0x800D5EB4).
- **Vtables close each object's `.rodata`** and are followed by junk padding up to the next
  0x10 boundary (input_handler D_800B55D8, menu_input both vtables, object_table _vt.11ObjectTable).

## src/seg2/input_handler
Purpose: a small class with a vtable (D_800B55D8; dtor 0x800D4898, ctor 0x800D48F4, base class
from input_event_queue). It has setter pairs for 2- or 3-element arrays at +0x1C/+0x34/+0x44, plus handle
accessors through func_80041834. Most callers are in game_session.
No cut. Rejected: 0x800D4740, 0x800D4760 and 0x800D47B0 are tiny setters on the same field
block (the 0x1C..0x4C arrays) as their neighbours. 0x800D4860 is not a function: it is the
return tail of 0x800D483C (see Outside scope).

## src/seg2/camera_input
Purpose: one class. All 5 functions are in vtable D_800B56C8. It uses input_handler's 0x800D483C.
No cut. Rejected: 0x800D4C60 is in the same vtable as its neighbours.

## src/seg2/input_router
Purpose: a singleton manager (gInputRouter, ctor 0x800D5E54, dtor 0x800D5E04) for 4 slots at
+0x4 and per-slot flag records at +0x14 (stride 0xC). this->0 points to an object with
+0x38/+0x3C/+0x40 members. At the end are 0x800D5E90/0x800D5EB4: a trivial dtor and a 3-word
zeroing ctor, which are per-object copies (0x800D5E90's code occurs 29 times).
No cut. Rejected:
- 0x800D5760 (`open+`): same class on both sides, with calls across the cut both ways
  (0x800D5224→0x800D5914, 0x800D5668/0x800D5A30→0x800D4DA0).
- 0x800D4DA0, 0x800D5A20, 0x800D5A30, 0x800D5B20: same field layout as the code around them.
- 0x800D5E90: an inline copy emitted at the end of the object.

## src/seg2/menu_input — cut at 0x800D6150 (proven)
Purpose:
- Object A, 0x800D5ED0–0x800D6148: a class with vtable D_800B57B8. 0x800D5ED0 is a state
  update that switches on 0x800D483C's result and posts codes through func_800DD8D8.
  0x800D60E8 resets the object.
- Object B, 0x800D6150–0x800D71D0: a class with vtable _vt.11PlayerInput (0x800D69CC, 0x800D6EAC,
  0x800D6F44, 0x800D6F4C, 0x800D6F9C). It holds two 0x94-byte sub-records of 18+18 words at
  +0x68 and +0xFC. Their methods are 0x800D7140–0x800D71AC at the end of B.

Evidence for the cut at 0x800D6150 (`open+`):
- **Sections:** A's .rodata is NULL, A's jump table, then vtable _vt.9MenuInput, which ends at
  0x800B57E8. Junk follows: us `64000000 53706C69` ("d...Spli"), pal `00000000 800D6210`
  (a stale vtable slot). B's .rodata starts at the 0x10 boundary 0x800B57F0, with the same 8
  bytes `0x12C, 0xAF` in both versions, then B's jump tables, floats and vtable _vt.11PlayerInput,
  which is itself followed by junk ("FACEPATHNULL...").
- **Call graph:** no call crosses the cut. 0x800D6150 is called only by B
  (0x800D69CC, 0x800D7030).
- **Classes:** each vtable lies wholly on its own side.

Rejected:
- 0x800D60D0, 0x800D60E0 (`open+`): both are inside vtable A.
- 0x800D6B40 (`open+`): vtable B has methods on both sides of it.
- 0x800D7030: it calls 0x800D6150, which has no other caller outside B.
- 0x800D7110–0x800D7180: methods of B's sub-record, whose layout 0x800D6F4C (a vtable B
  method) initialises.

## src/seg2/ui_background_item
Purpose: one class with vtable _vt.12Unk_800B5968 (76 slots). It is derived from ui_element's base
(menu/UI element hierarchy, see ui_element). Only 0x800D7214 is outside the vtable.
No cut. Rejected: 0x800D71F0 is a vtable method like its neighbours.

## src/seg2/ui_command_item
Purpose: one class (vtable _vt.13UiCommandItem; cheat_codes's _vt.12UiOptionItem derives from it). Strings
"Name: " and "NGN" with sprintf: a name entry or display element.
No cut. Rejected: 0x800D7750 (`open+`) and 0x800D78A0 are both in the vtable, which has entries
on both sides of them.

## src/seg2/ui_commands
Purpose: a script/event-command dispatcher. Singleton gUiCommandRegistry (ctor 0x800D991C, dtor
0x800D9898) holds 0x6F entries of 0x14 bytes (8-character name, id, key, handler).
0x800D8C28 binds handlers from the 41-pair table D_80127974. The handlers are this TU's
functions 0x800D79C0..0x800D9880, keyed by 4-character codes (DID1, YSC1, BHAR, NHAL, SDSE,
OHT1, ...). 0x800D8A64 finds an entry by name with strcmp and calls its handler.
No cut. Rejected:
- 0x800D9870, 0x800D9880: handlers in gUiCommandHandlers, which spans the whole TU.
- 0x800D9890: the singleton class's element ctor 0x800D8A54 is called only by 0x800D991C and
  sits mid-TU.

## src/seg2/headline_list
Purpose: a headline-entry class that owns a vector of 0x14-byte records: alloc 0x800D9FB4 and
free 0x800D9F34 via `__builtin_vec_new`/`__builtin_vec_delete`; element ctor 0x800D9EF4 and
element dtor copy 0x800D9ED0; class dtor 0x800DA050 and ctor 0x800DA074 at the end. It is used
by headline_db.
No cut. Rejected: 0x800D9ED0 and 0x800DA050 are the element's and the class's own dtors, next
to their ctors.

## src/seg2/headline_db
Purpose: the headline manager ("headline.hdb", "GENERAL.HLB"; reads its strings). Singleton
gHeadlineDb (ctor 0x800DA834, dtor 0x800DA808) with 0x1C slots of headline_list objects.
No cut. Rejected: 0x800DA770 creates a headline_list entry in the same slot array (+0x10[i],
+0x80 count).

## src/seg2/route_map
Purpose: the track/level session manager. Singleton gRouteMap (dtor 0x800E3F14, ctor
0x800E3F40). Strings "GAMEDATA\TRACKS\…", "NON SUBSCRIBER", "DELIVERED", "HAPPY"/"ANGRY",
"igmap": customer and delivery state per track.
No cut. Rejected:
- 0x800DFE00: 0x800DFCD0 is called from 0x800E2AC0 in the same TU and uses the same fields.
- 0x800E3F40: the singleton's ctor, paired with its dtor at the end of the file.

## src/seg2/screen_table
Purpose: a small singleton (gScreenTable) with a lookup table pointer gScreenEntries (a
0x39-terminated list of key/value pairs).
No cut. Rejected: 0x800E3FA0 reads the same private gScreenEntries as 0x800E3FD4.

## src/seg2/ui_element
Purpose: the base class of the UI/menu element hierarchy (vtable _vt.9UiElement). 0x800E7B84 and
0x800E7C0C are inherited by 16 derived vtables in seg2 and seg3. Strings " END", "EB1".
No cut. Rejected: 0x800E7AE0 and 0x800E7CB0 are inside vtable _vt.9UiElement
(0x800E7A60..0x800E7CCC).

## src/seg2/ui_model_item
Purpose: two derived UI element classes, vtables _vt.11UiModelItem (0x800E92A0–0x800E98D8) and
_vt.9UiCaption (0x800E98E0–0x800E9E2C). Strings "EOVAL", "BY", "SBBY", "BYWV".
No cut. The class boundary 0x800E98E0 is `ro-no` (rodata alignment), so the sections forbid
it. Rejected: 0x800E9C30, 0x800E9D00 and 0x800E9D80 are inside vtable D_800B7DD8.

## src/seg2/tutorial
Purpose: a text box / message manager ("TBOX"). 0x800E9E40 dispatches to about 10 local
handlers; 0x800EA884 is a shared helper of the callback group 0x800EAACC–0x800EAD4C.
Singleton gTutorial (dtor 0x800EADA4, ctor 0x800EADD0).
No cut. Rejected:
- 0x800EAC20: a member of the group that all calls 0x800EA884.
- 0x800EADD0: the singleton ctor, paired with its dtor.

## src/seg2/script_cache
Purpose: a named-resource list manager. Singleton gScriptCache (dtor 0x800EB344, ctor
0x800EB370) with a linked list of 0x18-byte named nodes, each holding two vectors of 0x10-byte
records. 0x800EADF0–0x800EAEE4 are the record methods.
No cut. Rejected:
- 0x800EAE40: a record accessor like 0x800EADF0.
- 0x800EAF40: it frees records through 0x800EAE9C, which has no other caller and sits before
  the cut.
- 0x800EB2A0: a sibling of 0x800EB098/0x800EB19C (same find-or-add-node loop).
- 0x800EB370: the singleton ctor.

## src/seg2/object_table — cut at 0x800EB860 (likely)
Purpose:
- Part 1, 0x800EB4E0–0x800EB858: a polymorphic object list, class Unk_800B85A8. Vtable
  _vt.11ObjectTable, ctor 0x800EB688, dtor 0x800EB664; the base class comes from long_name_table. It keeps a
  growable pointer array (+0xC array, +0x10 capacity, +0x14 count). 0x800EB57C, 0x800EB5F0 and
  0x800EB710 call a virtual on every element. game_object_manager's class derives from it.
- Part 2, 0x800EB860–0x800EC4E0: a model/scene data holder filled by obb_loader (the loader).
  Ctor 0x800EC440 zeroes +0x0..+0x54. Part 2 has:
  - array accessors 0x800EC2B0–0x800EC4A0;
  - teardown 0x800EB860;
  - a name copy to +0x58 at 0x800EC4C8.
  Its members are behavior_state records (+0x8), house_events's byte-set object (+0x18) and script_cache
  lists.

Evidence for the cut at 0x800EB860 (`open`; the sections say nothing because part 2 has no
.rodata or .data):
- (b) No call crosses the cut, and no function in this TU calls another in it.
- (c) Vtable _vt.11ObjectTable is wholly in part 1; part 2 has none.
- (e) Different classes, field layouts and users. Part 1 is called by ui_manager, player,
  world_level_db, ui_title_screen, route_map and game_object_manager (base-class use). Part 2 is called by obb_loader,
  scripted_object, game_object_manager and player, and calls behavior_state, script_cache and house_events's byte-set class.

Rejected inside part 2: 0x800EBB70, 0x800EC0B0, 0x800EC2B0, 0x800EC2E0, 0x800EC310,
0x800EC3D0, 0x800EC3E0, 0x800EC440, 0x800EC4A0 and 0x800EC4B0 all work on the one layout the
ctor 0x800EC440 initialises. Rejected inside part 1: 0x800EB5F0, 0x800EB6F0 and 0x800EB700 use
the same array fields (0x800EB700 is a vtable slot).

## src/seg2/behavior_state
Purpose: a tiny 0xC-byte record class: dtor copy, ctor (+0x4=0, +0x8=0x27), an empty method and
a setter. It is the element type of object_table part 2's +0x8 array.
No cut. Rejected: 0x800EC530 is a setter on the same record.

## src/seg2/collision_grid
Purpose: movement/collision maths (sqrtf, vector routines) for game objects. Callers are
game_object, scripted_object, player, chase_motion, collision_manager and chase_camera.
No cut. Rejected: 0x800EF490 and 0x800EF4A0. The tail 0x800EF490–0x800EF4EC is unreferenced
small helpers: empty methods, a 0x10-byte setter, a dtor copy and the ctor of a 0x18-byte
record. Nothing ties them to another object, and the same pattern of helper-class methods at
the end of a file occurs in menu_input and input_router. Weak alternative only: 0x800EF490.

## src/seg2/world_collision — cut at 0x800EFF20 (proven)
Purpose:
- Side 1, 0x800EF510–0x800EFF1C: physics/contact for game objects (floats D_800B8640..866C).
  0x800EFE30/0x800EFEBC are the ctor of a 0x68-byte contact record. Singleton gWorldCollision
  (dtor 0x800EFEE4, ctor 0x800EFF10).
- Side 2, 0x800EFF20–0x800F1C38: a model/scene-node data module. It contains:
  - the 0x14-byte name+buffer record: ctor 0x800F097C, dtor copy 0x800F0958, cleanup
    0x800F0920, copy 0x800F089C;
  - the 0x10-byte two-array record (0x800F0C34–0x800F0CF8);
  - node visibility/iteration code (0x800EFF20–0x800F0708, 0x800F0994, 0x800F0A64; uses object_desc_db);
  - a 0xBC-byte node class: teardown 0x800F0D10, init 0x800F0EBC (copies "NULL" names),
    accessors 0x800F12F0–0x800F1B78.

Evidence for the cut at 0x800EFF20 (`open+`):
- (a) Side 1 owns floats D_800B8640..D_800B866C, which end exactly at the 0x10 boundary
  0x800B8670, and .data D_801286B0. Side 2's .rodata starts at 0x800B8670 with "NULL", the
  jump table and D_800B8694.
- (b) No call crosses the cut.
- (d) Private gWorldCollision, the singleton set by side 1's ctor, is also used by chase_camera,
  player, driving_motion, falling_motion, forward_motion, rotating_motion and wander_motion. Those are exactly the TUs that
  call side 1's functions; none of them calls side 2.
- (e) Side 1 calls math/tu_E5AB0. Side 2 calls object_desc_db, ground_table and path, and is
  called by scripted_object, ldb_reader, obb_loader, game_object_manager, object_record_list and game_object.
- The singleton dtor/ctor pair closes side 1, the batch-wide end-of-file pattern.
- 0x800EFF20 already works on side 2's 0x14-byte record (stride 0x14, +0x10 byte).

Rejected:
- 0x800EFC40, 0x800EFF10 (`open+`): inside side 1. 0x800EFF10 is the singleton ctor and
  belongs before the cut.
- 0x800F01B0, 0x800F0850, 0x800F0880, 0x800F0920 (`open+`): 0x800F0994 (after them) calls
  0x800F0708 (before them), which has no other caller.
- 0x800F09E0, 0x800F0B50 (`open+`): the 0x800F0994/0x800F0A64/0x800F0B50/0x800F0B74 group has
  the same callers (scripted_object, collectable). 0x800F09E0 is one function with 0x800F09F0/0x800F09F8.
- 0x800F0C80 (`open+`): it splits the 0x10-byte record's methods (0x800F0B7C/0x800F0C34 before
  it, 0x800F0C80–0x800F0CF8 after).
- 0x800F0D10 (`open+`): the node class's teardown. Its members are the 0x14-byte records whose
  methods sit before it, and 0x800F1744 (node class) allocates them too, so the record code
  and the node code are one class family.
- 0x800F09F0: not a function start.

## src/seg2/object_record_list
Purpose: a singleton (gObjectRecordList, dtor 0x800F1F54, ctor 0x800F1F80) holding a vector of
world_collision nodes; it tears them down with 0x800F0D10/0x800F1B54.
No cut. Rejected:
- 0x800F1EA0: uses the same +0/+4/+8 layout as the ctor.
- 0x800F1F80: the singleton ctor.

## src/seg2/game_object_manager
Purpose: the track-object manager ("TrackObj", "OBF", "COLLIDE"). It is a class derived from
object_table part 1: vtable _vt.17GameObjectManager, dtor 0x800F461C, ctor 0x800F4648. 0x800F252C is the big
object-type switch with per-type spawn helpers 0x800F3710–0x800F3EE4.
No cut. Rejected: 0x800F21C0, 0x800F3FF0, 0x800F42F0 and 0x800F4400. Vtable _vt.17GameObjectManager has
entries at 0x800F1FA0 and at 0x800F461C, so every candidate splits it. 0x800F4078 is called
only by 0x800F4558, which comes after all of them.

## src/seg2/object_desc
Purpose:
- A small record (0x800F46C0–0x800F47B4): name, an object at +0x8, and a vector of 0x30-byte
  entries.
- The 0xBC-byte scene-node record managed by object_desc_db: ctor 0x800F4AF0, dtor copy 0x800F4ACC,
  linked list at +0xA8/+0xAC/+0xB0/+0x88, name fields +0x0/+0x8/+0x10/+0x2C[3]/+0x9E.
No cut. The boundary between the two records, 0x800F47CC, is `no`. Rejected:
- 0x800F4710: same record as 0x800F46DC.
- 0x800F4880: same list as 0x800F4854/0x800F48CC.
- 0x800F4A10: same name fields as 0x800F49BC–0x800F49F4.
- 0x800F4AF0: the record's own ctor.

## src/seg2/object_desc_db
Purpose: a singleton manager of object_desc 0xBC-byte nodes (+0 count, +4 capacity, +8 pointer
array), with name lookup 0x800F5120 used everywhere. Ctor/dtor 0x800F537C/0x800F5350 at the end.
No cut. Rejected: 0x800F4E70, 0x800F5120 and 0x800F5350 all use the same +0/+4/+8 layout.

## src/seg2/billboard_object
Purpose: one derived game-object class. All functions but 0x800F5514 are in vtable _vt.15BillboardObject
(base: game_object).
No cut. Rejected: 0x800F54F0 and 0x800F55A0 are vtable methods.

## src/seg2/house_events — cut at 0x800F7A40 (likely)
Purpose:
- 0x800F55C0–0x800F7A3C: the delivery/score message system. Strings "NICE", "DELIVERY",
  "PSYCHO! %d FT.", "LONG! %d FT", "levels\". Singleton gRoute (dtor 0x800F7924, ctor
  0x800F79A8) with 0x20 slots of 0x54 bytes.
- 0x800F7A40–0x800F7B64: a byte-set class {u8 n; s8 *data} with dtor copy, ctor, free,
  contains, index-of, set and alloc.

Evidence for the cut at 0x800F7A40 (`open`; the tail uses no .rodata or .data):
- (b) No call crosses the cut. The byte-set methods are called only from object_table part 2
  (0x800EB860, 0x800EC354, 0x800EC374) and obb_loader, never from this TU.
- The singleton dtor/ctor pair 0x800F7924/0x800F79A8 closes the main class, the batch-wide
  end-of-file pattern.
- (f) token_list is its own object between pads and holds a sibling byte-array class with
  identical code for 0x800F7A64 and 0x800F7B20. Such classes live in tiny files of their own.

Rejected:
- 0x800F5E20, 0x800F5F10, 0x800F5FD0, 0x800F6040, 0x800F60D0, 0x800F6200, 0x800F6480,
  0x800F6540, 0x800F6A30, 0x800F6BA0, 0x800F6ED0, 0x800F6EE0, 0x800F77A0, 0x800F7800 (all
  `open+`): the call graph is interleaved across the whole main part. For example 0x800F5E20
  is called by 0x800F5858/0x800F59C4; 0x800F55C0/0x800F5708 by 0x800F7628/0x800F75D8;
  0x800F5F3C by 0x800F6F38; 0x800F6974/0x800F697C/0x800F69CC by 0x800F785C/0x800F7924/
  0x800F79A8. Each of these helpers has no caller outside the TU.
- 0x800F6F30, 0x800F70A0 (`open+`): not function starts (see Outside scope).
- 0x800F7B20: inside the byte-set class.

## src/seg2/game_object
Purpose: the base game-object class (vtable _vt.10GameObject, 56 slots). Its methods
0x800F88F8–0x800FA644 fill about 30 derived vtables in seg2 and seg3. It has collision and
collectible code ("GIcoin", "GBOX", "BOSS", "SCRYU") and a long tail of trivial
getters/setters (0x800FA768–0x800FAA5C), many with identical copies elsewhere.
No cut. Rejected:
- 0x800F7DC0, 0x800F7F70: they come before the vtable slot 0x800F8064; the vtable starts at
  0x800F7B70.
- 0x800FA7F0..0x800FA9E0: they come before the last vtable slot 0x800FAA60.
- 0x800FA880: a vtable slot itself.
- 0x800FA960: not a function start.

## Quick-look TUs
camera_input, ui_background_item, ui_command_item, screen_table, ui_element, ui_model_item, behavior_state, billboard_object and game_object
were settled by their vtables or callback tables alone, with only spot reads of the asm.

## cuts
```
src/seg2/menu_input	handleEvent__11PlayerInputlUl	proven	open+; rodata junk pad 0x800B57E8 (us "d..Spli", pal stale word) right after vtable _vt.9MenuInput and the next object's rodata at 0x800B57F0; no cross calls; vtables _vt.9MenuInput/_vt.11PlayerInput on separate sides
src/seg2/object_table	freeAll__14ObjectBehavior	likely	sections silent; vtable _vt.11ObjectTable class (object list) wholly before, the model-data holder used by obb_loader after; no calls inside the TU at all; different field layouts and callers
src/seg2/world_collision	ObjectGroup_BuildAll	proven	open+; side 1 floats end at 0x800B8670 and own gWorldCollision, whose external users (chase_camera, driving_motion..wander_motion, player) are exactly side 1's callers; singleton dtor/ctor closes side 1; no cross calls
src/seg2/house_events	_._7ByteSet	likely	sections silent; byte-set class never called from the TU (only object_table, obb_loader); follows the singleton dtor/ctor that closes the main class; sibling class in its own tiny TU token_list
```

## purpose
```
src/seg2/input_handler	small vtable class (D_800B55D8) with field-array setters and handle accessors, used by game_session
src/seg2/camera_input	one class, vtable _vt.11CameraInput (uses input_handler)
src/seg2/input_router	singleton manager gInputRouter of 4 slots with per-slot flag records
src/seg2/menu_input	two classes: state updater (vtable _vt.9MenuInput) | 2x18-entry tracker (vtable _vt.11PlayerInput); cut at 0x800D6150
src/seg2/ui_background_item	UI element class, vtable _vt.12Unk_800B5968 (derived from ui_element)
src/seg2/ui_command_item	UI name-display element class ("Name: "), vtable _vt.13UiCommandItem
src/seg2/ui_commands	script/event-command dispatcher: singleton gUiCommandRegistry, 4-char command handlers table gUiCommandHandlers
src/seg2/headline_list	headline entry class with 0x14-byte record vector (used by headline_db)
src/seg2/headline_db	headline manager singleton gHeadlineDb ("headline.hdb", "GENERAL.HLB")
src/seg2/route_map	track/delivery session manager singleton gRouteMap (GAMEDATA\TRACKS, subscriber states)
src/seg2/screen_table	small singleton gScreenTable with key/value lookup table
src/seg2/ui_element	base class of the UI element hierarchy, vtable _vt.9UiElement
src/seg2/ui_model_item	two derived UI element classes, vtables _vt.11UiModelItem and _vt.9UiCaption
src/seg2/tutorial	text box / message manager singleton gTutorial ("TBOX")
src/seg2/script_cache	named-resource list manager singleton gScriptCache with 0x10-byte record vectors
src/seg2/object_table	polymorphic object list class (vtable _vt.11ObjectTable) | model/scene data holder; cut at 0x800EB860
src/seg2/behavior_state	tiny 0xC-byte record class, element type of object_table part 2
src/seg2/collision_grid	movement/collision vector maths for game objects
src/seg2/world_collision	object physics/contact singleton gWorldCollision | scene-node data records and node class; cut at 0x800EFF20
src/seg2/object_record_list	singleton gObjectRecordList owning a vector of world_collision nodes
src/seg2/game_object_manager	track-object manager ("TrackObj"), vtable _vt.17GameObjectManager, derived from object_table part 1
src/seg2/object_desc	scene-node records: small named record and 0xBC-byte linked node record
src/seg2/object_desc_db	singleton manager of object_desc nodes with name lookup
src/seg2/billboard_object	derived game-object class, vtable _vt.15BillboardObject
src/seg2/house_events	delivery/score message system singleton gRoute ("PSYCHO! %d FT.") | byte-set helper class; cut at 0x800F7A40
src/seg2/game_object	base game-object class, vtable _vt.10GameObject (inherited by ~30 vtables)
```

## Outside scope

- **False function starts** (splitter artefacts). Each is a branch target of the preceding
  function, which continues there; some use registers set in the caller's delay slot. They
  should be folded into the function before them. Three of them carry spurious `open`/`open+`
  verdicts (0x800F6F30, 0x800F70A0, 0x800FA960).
  - input_handler: func_800D4860 (in 0x800D483C).
  - menu_input: func_800D6DB8, func_800D6DD0, func_800D6DE0, func_800D6DF4, func_800D6E08
    (all in 0x800D6D84).
  - collision_grid: func_800EEF08 (in 0x800EEEC4); func_800EEF44 (in 0x800EEF24).
  - world_collision: func_800F09F0 and func_800F09F8 (in 0x800F09E0); func_800F130C, func_800F1334,
    func_800F135C, func_800F1384 (tails of 0x800F12F0, 0x800F1318, 0x800F1340, 0x800F1368).
  - house_events: func_800F6F30 (in 0x800F6EE0); func_800F70A0 (in 0x800F7054).
  - game_object: func_800FA82C (in 0x800FA810); func_800FA960 (in 0x800FA948).
- **.data owner of D_80127950..D_80127974** (atlas tu = ui_manager):
  - gUiCommandRegistry is ui_commands's singleton (set by ctor 0x800D991C, cleared by 0x800D9898).
  - gUiCommandHandlers is ui_commands's 41-pair handler table, used only by 0x800D8C28.
  - gHeadlineDb is headline_db's singleton (ctor 0x800DA834).

  As a result ui_commands, headline_list and headline_db have no .data piece. Their order (0x...50 used
  by headline_db before 0x...70/74 used by ui_commands) conflicts with .text order, so at least one
  of these is defined elsewhere. Worth a look by whoever owns ui_manager / tu_owner.py.
- **The "NULL" .rodata marker:** an unreferenced string "NULL" is the first .rodata label of
  23 TUs (15 in seg2, 8 in seg3). Main game_sub_context also has one, but not first. It probably comes
  from a common header (e.g. a string in an inline function), so it marks an object start. A "NULL" in the middle of a TU's
  .rodata could flag a hidden boundary. The one mid-TU "NULL" in this batch (world_collision,
  D_800B8670) is referenced by 0x800F0EBC. It happens to coincide with the proven cut there,
  but it is not used as evidence.
- menu_input: the 8 bytes `0x12C, 0xAF` at 0x800B57F0 (pal 0x800B58B0) are unlabeled,
  unreferenced data at the start of object B's .rodata. Splat currently folds them into
  vtable _vt.9MenuInput, as it does the junk before them. After the cut they belong to the new TU's
  .rodata piece, and the vtable label should end at 0x800B57E8.
- input_handler: vtable D_800B55D8 likewise absorbs 8 junk bytes (`0x800C51E8` ×2) at 0x800B5608.
