# TU review, batch 4 (seg2 tu_9CA70 .. tu_BFF50)

26 TUs, all read against the sheets and the asm (us; pal only where a section question needed it).
Every TU got at least a look at the functions around each `open`/`open+` candidate; the
big ones (tu_9E2B0, tu_9D0B0, tu_B38C0, tu_B78F0, tu_BD9A0) were read in full around the cuts.

Result: 4 cuts (2 proven, 2 likely). 22 TUs look like one object each.

Two patterns recur in this batch:

- **Singleton classes end their file.** A class whose ctor stores `this` in a private `.data`
  word (and whose dtor clears it) has its dtor+ctor pair as the last two functions of the
  object: tu_9D0B0 (gInputRouter), tu_A2470 (gHeadlineDb), tu_A80B0 (gRouteMap), tu_AC370
  (gScreenTable), tu_B2220 (gTutorial), tu_B31D0 (gScriptCache), tu_BA020 (gObjectRecordList), tu_BCFA0,
  tu_BD9A0 (gRoute), tu_9FDA0 (gUiCommandRegistry). Only per-object copies of small inline helpers
  come after the pair (e.g. tu_9D0B0 0x800D5E90/0x800D5EB4).
- **Vtables close each object's `.rodata`** and are followed by junk padding up to the next
  0x10 boundary (tu_9CA70 D_800B55D8, tu_9E2B0 both vtables, tu_B38C0 _vt.11ObjectTable).

## src/seg2/tu_9CA70
Purpose: a small class with a vtable (D_800B55D8; dtor 0x800D4898, ctor 0x800D48F4, base class
from tu_41770). It has setter pairs for 2- or 3-element arrays at +0x1C/+0x34/+0x44, plus handle
accessors through func_80041834. Most callers are in tu_86D20.
No cut. Rejected: 0x800D4740, 0x800D4760 and 0x800D47B0 are tiny setters on the same field
block (the 0x1C..0x4C arrays) as their neighbours. 0x800D4860 is not a function: it is the
return tail of 0x800D483C (see Outside scope).

## src/seg2/tu_9CD20
Purpose: one class. All 5 functions are in vtable D_800B56C8. It uses tu_9CA70's 0x800D483C.
No cut. Rejected: 0x800D4C60 is in the same vtable as its neighbours.

## src/seg2/tu_9D0B0
Purpose: a singleton manager (gInputRouter, ctor 0x800D5E54, dtor 0x800D5E04) for 4 slots at
+0x4 and per-slot flag records at +0x14 (stride 0xC). this->0 points to an object with
+0x38/+0x3C/+0x40 members. At the end are 0x800D5E90/0x800D5EB4: a trivial dtor and a 3-word
zeroing ctor, which are per-object copies (0x800D5E90's code occurs 29 times).
No cut. Rejected:
- 0x800D5760 (`open+`): same class on both sides, with calls across the cut both ways
  (0x800D5224→0x800D5914, 0x800D5668/0x800D5A30→0x800D4DA0).
- 0x800D4DA0, 0x800D5A20, 0x800D5A30, 0x800D5B20: same field layout as the code around them.
- 0x800D5E90: an inline copy emitted at the end of the object.

## src/seg2/tu_9E2B0 — cut at 0x800D6150 (proven)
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

## src/seg2/tu_9F5C0
Purpose: one class with vtable D_800B5968 (76 slots). It is derived from tu_AFA30's base
(menu/UI element hierarchy, see tu_AFA30). Only 0x800D7214 is outside the vtable.
No cut. Rejected: 0x800D71F0 is a vtable method like its neighbours.

## src/seg2/tu_9F7C0
Purpose: one class (vtable _vt.13UiCommandItem; tu_B00E0's _vt.12UiOptionItem derives from it). Strings
"Name: " and "NGN" with sprintf: a name entry or display element.
No cut. Rejected: 0x800D7750 (`open+`) and 0x800D78A0 are both in the vtable, which has entries
on both sides of them.

## src/seg2/tu_9FDA0
Purpose: a script/event-command dispatcher. Singleton gUiCommandRegistry (ctor 0x800D991C, dtor
0x800D9898) holds 0x6F entries of 0x14 bytes (8-character name, id, key, handler).
0x800D8C28 binds handlers from the 41-pair table D_80127974. The handlers are this TU's
functions 0x800D79C0..0x800D9880, keyed by 4-character codes (DID1, YSC1, BHAR, NHAL, SDSE,
OHT1, ...). 0x800D8A64 finds an entry by name with strcmp and calls its handler.
No cut. Rejected:
- 0x800D9870, 0x800D9880: handlers in gUiCommandHandlers, which spans the whole TU.
- 0x800D9890: the singleton class's element ctor 0x800D8A54 is called only by 0x800D991C and
  sits mid-TU.

## src/seg2/tu_A1D70
Purpose: a headline-entry class that owns a vector of 0x14-byte records: alloc 0x800D9FB4 and
free 0x800D9F34 via `__builtin_vec_new`/`__builtin_vec_delete`; element ctor 0x800D9EF4 and
element dtor copy 0x800D9ED0; class dtor 0x800DA050 and ctor 0x800DA074 at the end. It is used
by tu_A2470.
No cut. Rejected: 0x800D9ED0 and 0x800DA050 are the element's and the class's own dtors, next
to their ctors.

## src/seg2/tu_A2470
Purpose: the headline manager ("headline.hdb", "GENERAL.HLB"; reads its strings). Singleton
gHeadlineDb (ctor 0x800DA834, dtor 0x800DA808) with 0x1C slots of tu_A1D70 objects.
No cut. Rejected: 0x800DA770 creates a tu_A1D70 entry in the same slot array (+0x10[i],
+0x80 count).

## src/seg2/tu_A80B0
Purpose: the track/level session manager. Singleton gRouteMap (dtor 0x800E3F14, ctor
0x800E3F40). Strings "GAMEDATA\TRACKS\…", "NON SUBSCRIBER", "DELIVERED", "HAPPY"/"ANGRY",
"igmap": customer and delivery state per track.
No cut. Rejected:
- 0x800DFE00: 0x800DFCD0 is called from 0x800E2AC0 in the same TU and uses the same fields.
- 0x800E3F40: the singleton's ctor, paired with its dtor at the end of the file.

## src/seg2/tu_AC370
Purpose: a small singleton (gScreenTable) with a lookup table pointer gScreenEntries (a
0x39-terminated list of key/value pairs).
No cut. Rejected: 0x800E3FA0 reads the same private gScreenEntries as 0x800E3FD4.

## src/seg2/tu_AFA30
Purpose: the base class of the UI/menu element hierarchy (vtable _vt.9UiElement). 0x800E7B84 and
0x800E7C0C are inherited by 16 derived vtables in seg2 and seg3. Strings " END", "EB1".
No cut. Rejected: 0x800E7AE0 and 0x800E7CB0 are inside vtable _vt.9UiElement
(0x800E7A60..0x800E7CCC).

## src/seg2/tu_B1680
Purpose: two derived UI element classes, vtables _vt.11UiModelItem (0x800E92A0–0x800E98D8) and
_vt.9UiCaption (0x800E98E0–0x800E9E2C). Strings "EOVAL", "BY", "SBBY", "BYWV".
No cut. The class boundary 0x800E98E0 is `ro-no` (rodata alignment), so the sections forbid
it. Rejected: 0x800E9C30, 0x800E9D00 and 0x800E9D80 are inside vtable D_800B7DD8.

## src/seg2/tu_B2220
Purpose: a text box / message manager ("TBOX"). 0x800E9E40 dispatches to about 10 local
handlers; 0x800EA884 is a shared helper of the callback group 0x800EAACC–0x800EAD4C.
Singleton gTutorial (dtor 0x800EADA4, ctor 0x800EADD0).
No cut. Rejected:
- 0x800EAC20: a member of the group that all calls 0x800EA884.
- 0x800EADD0: the singleton ctor, paired with its dtor.

## src/seg2/tu_B31D0
Purpose: a named-resource list manager. Singleton gScriptCache (dtor 0x800EB344, ctor
0x800EB370) with a linked list of 0x18-byte named nodes, each holding two vectors of 0x10-byte
records. 0x800EADF0–0x800EAEE4 are the record methods.
No cut. Rejected:
- 0x800EAE40: a record accessor like 0x800EADF0.
- 0x800EAF40: it frees records through 0x800EAE9C, which has no other caller and sits before
  the cut.
- 0x800EB2A0: a sibling of 0x800EB098/0x800EB19C (same find-or-add-node loop).
- 0x800EB370: the singleton ctor.

## src/seg2/tu_B38C0 — cut at 0x800EB860 (likely)
Purpose:
- Part 1, 0x800EB4E0–0x800EB858: a polymorphic object list, class Unk_800B85A8. Vtable
  _vt.11ObjectTable, ctor 0x800EB688, dtor 0x800EB664; the base class comes from tu_96380. It keeps a
  growable pointer array (+0xC array, +0x10 capacity, +0x14 count). 0x800EB57C, 0x800EB5F0 and
  0x800EB710 call a virtual on every element. tu_BA380's class derives from it.
- Part 2, 0x800EB860–0x800EC4E0: a model/scene data holder filled by tu_8D9F0 (the loader).
  Ctor 0x800EC440 zeroes +0x0..+0x54. Part 2 has:
  - array accessors 0x800EC2B0–0x800EC4A0;
  - teardown 0x800EB860;
  - a name copy to +0x58 at 0x800EC4C8.
  Its members are tu_B48D0 records (+0x8), tu_BD9A0's byte-set object (+0x18) and tu_B31D0
  lists.

Evidence for the cut at 0x800EB860 (`open`; the sections say nothing because part 2 has no
.rodata or .data):
- (b) No call crosses the cut, and no function in this TU calls another in it.
- (c) Vtable _vt.11ObjectTable is wholly in part 1; part 2 has none.
- (e) Different classes, field layouts and users. Part 1 is called by tu_A2C70, tu_CA860,
  tu_96EA0, tu_103CB0, tu_A80B0 and tu_BA380 (base-class use). Part 2 is called by tu_8D9F0,
  tu_C2F00, tu_BA380 and tu_CA860, and calls tu_B48D0, tu_B31D0 and tu_BD9A0's byte-set class.

Rejected inside part 2: 0x800EBB70, 0x800EC0B0, 0x800EC2B0, 0x800EC2E0, 0x800EC310,
0x800EC3D0, 0x800EC3E0, 0x800EC440, 0x800EC4A0 and 0x800EC4B0 all work on the one layout the
ctor 0x800EC440 initialises. Rejected inside part 1: 0x800EB5F0, 0x800EB6F0 and 0x800EB700 use
the same array fields (0x800EB700 is a vtable slot).

## src/seg2/tu_B48D0
Purpose: a tiny 0xC-byte record class: dtor copy, ctor (+0x4=0, +0x8=0x27), an empty method and
a setter. It is the element type of tu_B38C0 part 2's +0x8 array.
No cut. Rejected: 0x800EC530 is a setter on the same record.

## src/seg2/tu_B4920
Purpose: movement/collision maths (sqrtf, vector routines) for game objects. Callers are
tu_BFF50, tu_C2F00, tu_CA860, tu_D0BF0, tu_D9810 and tu_98F50.
No cut. Rejected: 0x800EF490 and 0x800EF4A0. The tail 0x800EF490–0x800EF4EC is unreferenced
small helpers: empty methods, a 0x10-byte setter, a dtor copy and the ctor of a 0x18-byte
record. Nothing ties them to another object, and the same pattern of helper-class methods at
the end of a file occurs in tu_9E2B0 and tu_9D0B0. Weak alternative only: 0x800EF490.

## src/seg2/tu_B78F0 — cut at 0x800EFF20 (proven)
Purpose:
- Side 1, 0x800EF510–0x800EFF1C: physics/contact for game objects (floats D_800B8640..866C).
  0x800EFE30/0x800EFEBC are the ctor of a 0x68-byte contact record. Singleton gWorldCollision
  (dtor 0x800EFEE4, ctor 0x800EFF10).
- Side 2, 0x800EFF20–0x800F1C38: a model/scene-node data module. It contains:
  - the 0x14-byte name+buffer record: ctor 0x800F097C, dtor copy 0x800F0958, cleanup
    0x800F0920, copy 0x800F089C;
  - the 0x10-byte two-array record (0x800F0C34–0x800F0CF8);
  - node visibility/iteration code (0x800EFF20–0x800F0708, 0x800F0994, 0x800F0A64; uses tu_BCFA0);
  - a 0xBC-byte node class: teardown 0x800F0D10, init 0x800F0EBC (copies "NULL" names),
    accessors 0x800F12F0–0x800F1B78.

Evidence for the cut at 0x800EFF20 (`open+`):
- (a) Side 1 owns floats D_800B8640..D_800B866C, which end exactly at the 0x10 boundary
  0x800B8670, and .data D_801286B0. Side 2's .rodata starts at 0x800B8670 with "NULL", the
  jump table and D_800B8694.
- (b) No call crosses the cut.
- (d) Private gWorldCollision, the singleton set by side 1's ctor, is also used by tu_98F50,
  tu_CA860, tu_D1840, tu_D5660, tu_D5D70, tu_D67B0 and tu_D7A70. Those are exactly the TUs that
  call side 1's functions; none of them calls side 2.
- (e) Side 1 calls tu_E2C0/tu_E5AB0. Side 2 calls tu_BCFA0, tu_DB5B0 and tu_D9920, and is
  called by tu_C2F00, tu_8BA90, tu_8D9F0, tu_BA380, tu_BA020 and tu_BFF50.
- The singleton dtor/ctor pair closes side 1, the batch-wide end-of-file pattern.
- 0x800EFF20 already works on side 2's 0x14-byte record (stride 0x14, +0x10 byte).

Rejected:
- 0x800EFC40, 0x800EFF10 (`open+`): inside side 1. 0x800EFF10 is the singleton ctor and
  belongs before the cut.
- 0x800F01B0, 0x800F0850, 0x800F0880, 0x800F0920 (`open+`): 0x800F0994 (after them) calls
  0x800F0708 (before them), which has no other caller.
- 0x800F09E0, 0x800F0B50 (`open+`): the 0x800F0994/0x800F0A64/0x800F0B50/0x800F0B74 group has
  the same callers (tu_C2F00, tu_CFE20). 0x800F09E0 is one function with 0x800F09F0/0x800F09F8.
- 0x800F0C80 (`open+`): it splits the 0x10-byte record's methods (0x800F0B7C/0x800F0C34 before
  it, 0x800F0C80–0x800F0CF8 after).
- 0x800F0D10 (`open+`): the node class's teardown. Its members are the 0x14-byte records whose
  methods sit before it, and 0x800F1744 (node class) allocates them too, so the record code
  and the node code are one class family.
- 0x800F09F0: not a function start.

## src/seg2/tu_BA020
Purpose: a singleton (gObjectRecordList, dtor 0x800F1F54, ctor 0x800F1F80) holding a vector of
tu_B78F0 nodes; it tears them down with 0x800F0D10/0x800F1B54.
No cut. Rejected:
- 0x800F1EA0: uses the same +0/+4/+8 layout as the ctor.
- 0x800F1F80: the singleton ctor.

## src/seg2/tu_BA380
Purpose: the track-object manager ("TrackObj", "OBF", "COLLIDE"). It is a class derived from
tu_B38C0 part 1: vtable _vt.17GameObjectManager, dtor 0x800F461C, ctor 0x800F4648. 0x800F252C is the big
object-type switch with per-type spawn helpers 0x800F3710–0x800F3EE4.
No cut. Rejected: 0x800F21C0, 0x800F3FF0, 0x800F42F0 and 0x800F4400. Vtable _vt.17GameObjectManager has
entries at 0x800F1FA0 and at 0x800F461C, so every candidate splits it. 0x800F4078 is called
only by 0x800F4558, which comes after all of them.

## src/seg2/tu_BCAA0
Purpose:
- A small record (0x800F46C0–0x800F47B4): name, an object at +0x8, and a vector of 0x30-byte
  entries.
- The 0xBC-byte scene-node record managed by tu_BCFA0: ctor 0x800F4AF0, dtor copy 0x800F4ACC,
  linked list at +0xA8/+0xAC/+0xB0/+0x88, name fields +0x0/+0x8/+0x10/+0x2C[3]/+0x9E.
No cut. The boundary between the two records, 0x800F47CC, is `no`. Rejected:
- 0x800F4710: same record as 0x800F46DC.
- 0x800F4880: same list as 0x800F4854/0x800F48CC.
- 0x800F4A10: same name fields as 0x800F49BC–0x800F49F4.
- 0x800F4AF0: the record's own ctor.

## src/seg2/tu_BCFA0
Purpose: a singleton manager of tu_BCAA0 0xBC-byte nodes (+0 count, +4 capacity, +8 pointer
array), with name lookup 0x800F5120 used everywhere. Ctor/dtor 0x800F537C/0x800F5350 at the end.
No cut. Rejected: 0x800F4E70, 0x800F5120 and 0x800F5350 all use the same +0/+4/+8 layout.

## src/seg2/tu_BD780
Purpose: one derived game-object class. All functions but 0x800F5514 are in vtable _vt.15BillboardObject
(base: tu_BFF50).
No cut. Rejected: 0x800F54F0 and 0x800F55A0 are vtable methods.

## src/seg2/tu_BD9A0 — cut at 0x800F7A40 (likely)
Purpose:
- 0x800F55C0–0x800F7A3C: the delivery/score message system. Strings "NICE", "DELIVERY",
  "PSYCHO! %d FT.", "LONG! %d FT", "levels\". Singleton gRoute (dtor 0x800F7924, ctor
  0x800F79A8) with 0x20 slots of 0x54 bytes.
- 0x800F7A40–0x800F7B64: a byte-set class {u8 n; s8 *data} with dtor copy, ctor, free,
  contains, index-of, set and alloc.

Evidence for the cut at 0x800F7A40 (`open`; the tail uses no .rodata or .data):
- (b) No call crosses the cut. The byte-set methods are called only from tu_B38C0 part 2
  (0x800EB860, 0x800EC354, 0x800EC374) and tu_8D9F0, never from this TU.
- The singleton dtor/ctor pair 0x800F7924/0x800F79A8 closes the main class, the batch-wide
  end-of-file pattern.
- (f) tu_B3770 is its own object between pads and holds a sibling byte-array class with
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

## src/seg2/tu_BFF50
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
tu_9CD20, tu_9F5C0, tu_9F7C0, tu_AC370, tu_AFA30, tu_B1680, tu_B48D0, tu_BD780 and tu_BFF50
were settled by their vtables or callback tables alone, with only spot reads of the asm.

## cuts
```
src/seg2/tu_9E2B0	handleEvent__11PlayerInputlUl	proven	open+; rodata junk pad 0x800B57E8 (us "d..Spli", pal stale word) right after vtable _vt.9MenuInput and the next object's rodata at 0x800B57F0; no cross calls; vtables _vt.9MenuInput/_vt.11PlayerInput on separate sides
src/seg2/tu_B38C0	freeAll__14ObjectBehavior	likely	sections silent; vtable _vt.11ObjectTable class (object list) wholly before, the model-data holder used by tu_8D9F0 after; no calls inside the TU at all; different field layouts and callers
src/seg2/tu_B78F0	ObjectGroup_BuildAll	proven	open+; side 1 floats end at 0x800B8670 and own gWorldCollision, whose external users (tu_98F50, tu_D1840..tu_D7A70, tu_CA860) are exactly side 1's callers; singleton dtor/ctor closes side 1; no cross calls
src/seg2/tu_BD9A0	_._7ByteSet	likely	sections silent; byte-set class never called from the TU (only tu_B38C0, tu_8D9F0); follows the singleton dtor/ctor that closes the main class; sibling class in its own tiny TU tu_B3770
```

## purpose
```
src/seg2/tu_9CA70	small vtable class (D_800B55D8) with field-array setters and handle accessors, used by tu_86D20
src/seg2/tu_9CD20	one class, vtable _vt.11CameraInput (uses tu_9CA70)
src/seg2/tu_9D0B0	singleton manager gInputRouter of 4 slots with per-slot flag records
src/seg2/tu_9E2B0	two classes: state updater (vtable _vt.9MenuInput) | 2x18-entry tracker (vtable _vt.11PlayerInput); cut at 0x800D6150
src/seg2/tu_9F5C0	UI element class, vtable D_800B5968 (derived from tu_AFA30)
src/seg2/tu_9F7C0	UI name-display element class ("Name: "), vtable _vt.13UiCommandItem
src/seg2/tu_9FDA0	script/event-command dispatcher: singleton gUiCommandRegistry, 4-char command handlers table gUiCommandHandlers
src/seg2/tu_A1D70	headline entry class with 0x14-byte record vector (used by tu_A2470)
src/seg2/tu_A2470	headline manager singleton gHeadlineDb ("headline.hdb", "GENERAL.HLB")
src/seg2/tu_A80B0	track/delivery session manager singleton gRouteMap (GAMEDATA\TRACKS, subscriber states)
src/seg2/tu_AC370	small singleton gScreenTable with key/value lookup table
src/seg2/tu_AFA30	base class of the UI element hierarchy, vtable _vt.9UiElement
src/seg2/tu_B1680	two derived UI element classes, vtables _vt.11UiModelItem and _vt.9UiCaption
src/seg2/tu_B2220	text box / message manager singleton gTutorial ("TBOX")
src/seg2/tu_B31D0	named-resource list manager singleton gScriptCache with 0x10-byte record vectors
src/seg2/tu_B38C0	polymorphic object list class (vtable _vt.11ObjectTable) | model/scene data holder; cut at 0x800EB860
src/seg2/tu_B48D0	tiny 0xC-byte record class, element type of tu_B38C0 part 2
src/seg2/tu_B4920	movement/collision vector maths for game objects
src/seg2/tu_B78F0	object physics/contact singleton gWorldCollision | scene-node data records and node class; cut at 0x800EFF20
src/seg2/tu_BA020	singleton gObjectRecordList owning a vector of tu_B78F0 nodes
src/seg2/tu_BA380	track-object manager ("TrackObj"), vtable _vt.17GameObjectManager, derived from tu_B38C0 part 1
src/seg2/tu_BCAA0	scene-node records: small named record and 0xBC-byte linked node record
src/seg2/tu_BCFA0	singleton manager of tu_BCAA0 nodes with name lookup
src/seg2/tu_BD780	derived game-object class, vtable _vt.15BillboardObject
src/seg2/tu_BD9A0	delivery/score message system singleton gRoute ("PSYCHO! %d FT.") | byte-set helper class; cut at 0x800F7A40
src/seg2/tu_BFF50	base game-object class, vtable _vt.10GameObject (inherited by ~30 vtables)
```

## Outside scope

- **False function starts** (splitter artefacts). Each is a branch target of the preceding
  function, which continues there; some use registers set in the caller's delay slot. They
  should be folded into the function before them. Three of them carry spurious `open`/`open+`
  verdicts (0x800F6F30, 0x800F70A0, 0x800FA960).
  - tu_9CA70: func_800D4860 (in 0x800D483C).
  - tu_9E2B0: func_800D6DB8, func_800D6DD0, func_800D6DE0, func_800D6DF4, func_800D6E08
    (all in 0x800D6D84).
  - tu_B4920: func_800EEF08 (in 0x800EEEC4); func_800EEF44 (in 0x800EEF24).
  - tu_B78F0: func_800F09F0 and func_800F09F8 (in 0x800F09E0); func_800F130C, func_800F1334,
    func_800F135C, func_800F1384 (tails of 0x800F12F0, 0x800F1318, 0x800F1340, 0x800F1368).
  - tu_BD9A0: func_800F6F30 (in 0x800F6EE0); func_800F70A0 (in 0x800F7054).
  - tu_BFF50: func_800FA82C (in 0x800FA810); func_800FA960 (in 0x800FA948).
- **.data owner of D_80127950..D_80127974** (atlas tu = tu_A2C70):
  - gUiCommandRegistry is tu_9FDA0's singleton (set by ctor 0x800D991C, cleared by 0x800D9898).
  - gUiCommandHandlers is tu_9FDA0's 41-pair handler table, used only by 0x800D8C28.
  - gHeadlineDb is tu_A2470's singleton (ctor 0x800DA834).

  As a result tu_9FDA0, tu_A1D70 and tu_A2470 have no .data piece. Their order (0x...50 used
  by tu_A2470 before 0x...70/74 used by tu_9FDA0) conflicts with .text order, so at least one
  of these is defined elsewhere. Worth a look by whoever owns tu_A2C70 / tu_owner.py.
- **The "NULL" .rodata marker:** an unreferenced string "NULL" is the first .rodata label of
  23 TUs (15 in seg2, 8 in seg3). Main tu_8EB0 also has one, but not first. It probably comes
  from a common header (e.g. a string in an inline function), so it marks an object start. A "NULL" in the middle of a TU's
  .rodata could flag a hidden boundary. The one mid-TU "NULL" in this batch (tu_B78F0,
  D_800B8670) is referenced by 0x800F0EBC. It happens to coincide with the proven cut there,
  but it is not used as evidence.
- tu_9E2B0: the 8 bytes `0x12C, 0xAF` at 0x800B57F0 (pal 0x800B58B0) are unlabeled,
  unreferenced data at the start of object B's .rodata. Splat currently folds them into
  vtable _vt.9MenuInput, as it does the junk before them. After the cut they belong to the new TU's
  .rodata piece, and the vtable label should end at 0x800B57E8.
- tu_9CA70: vtable D_800B55D8 likewise absorbs 8 junk bytes (`0x800C51E8` ×2) at 0x800B5608.
