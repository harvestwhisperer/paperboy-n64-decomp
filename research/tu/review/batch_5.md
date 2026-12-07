# TU review, batch 5 (seg2 `tu_C2E50` .. `tu_E9AE0`, 42 TUs)

Method: the `research/tu/review/seg2_*.txt` sheets, plus the asm (`asm/us/src/seg2/`, `asm/us/data/src/seg2/`)
for every candidate that was not obviously inside one vtable. All 42 TUs got a look; the one-class TUs
whose only candidates sit inside one vtable got a paragraph.

The main extra evidence is **junk words at the end of an object's `.rodata` piece**. SN pads each
object's `.rodata` to 0x10 with junk (see `docs/rom_layout.md`), so stale words inside the TU's rodata
show where an object's rodata ends. Examples: words that are not function starts (`0x800F9B64` is in the
middle of a function in tu_BFF50), ASCII (`"SGE2"`, `"r\0\0\0goDo"`, `"C%LARIHW"`), and copies of the
last slot pair of a 59-slot vtable (`0, func_8012249C`). The spimdisasm labels include this junk, so
some "tables" in the sheets have one extra pointer that is really padding (see Outside scope). Where
junk appears between the rodata of two classes, the boundary is proven by the bytes themselves.

Class families in this range (the evidence for (c)):
- **C2F00 family (59/60-slot vtables)**: tu_C2F00 is the base class (own vtable _vt.12Unk_800B9300). Each
  derived class has a ctor (0x24, stores the vtable, calls _._12Unk_800B9300) and a create function (0x34,
  called from tu_BA380). Single-class padded TUs: C2E50, CA7B0, CFE20, D01A0, D03F0, D04A0.
- **D0710 family (6-slot vtables)**: tu_D0710 is the base. Each derived class has a ctor (0x24,
  calls _._12Unk_800BB200) and a create function (0x40-0x70, called from the tu_D5370 factory switch).
  Single-class padded TUs: D07B0, D0A00, D0BF0, D1840, D5660, D5D00, D6590, D6680, D71A0, D9020.
- **DE960 family (11/12-slot vtables, deeper base tu_DBDA0)**: each derived class has a ctor
  (0x34, calls __12Unk_800BC580) and a dtor-like function (0x24, calls _._12Unk_800BC580). The factories are
  in tu_DDF60. Single-class padded TUs: DDE30, DE740, DE8C0, DFF10, E0080.
- **E1460 family (12-slot vtables)**: each derived class forwards most methods to the E1460 base
  (identical 0x1C forwarders in every class: per-class copies). Factories are in tu_E1810. Single-class
  padded TUs: E2430, E27E0, E3240, E4F80, E50C0.
- **E3380 family (no vtable)**: each class is a (base-dtor 0x1C, ctor) pair. The factories are in
  tu_E3450. Single-class padded TUs: E33D0, E4490, E4500, E4560, E4710.

In every family the classes that are fully padded each sit in their own object. Every TU below that
holds two classes of one family also shows a junk rodata pad between them (except CA340 B|C and
E4630, which have nothing to pad).

---

## src/seg2/tu_C2E50
Purpose: one C2F00-derived class, vtable _vt.12Unk_800B8DA0 (all 5 functions are its methods/ctor).
Candidates: func_800FAB00 (`open`): rejected, it is a vtable slot of the same class.

## src/seg2/tu_C2F00
Purpose: the C2F00 world-object base class: own vtable _vt.12Unk_800B9300, whose methods fill the 59-78-slot
vtables of every object class in seg2/seg3. It also holds the big update func_800FBA94 (0x3568) and its
helpers.
Candidates: func_80101EE0, func_80101F10, func_80101F40 (`open`): rejected. They sit in the tail run
of unreferenced one-instruction getters/setters (offsets 0xD4-0x148 of the same object). Those are
out-of-line inline accessors of this class.

## src/seg2/tu_CA340
Purpose: three C2F00-derived classes: A (vtable _vt.12Unk_800B9528, func_80101F60-func_801021D0), B (_vt.12Unk_800B9720,
func_80102200-func_801022FC), C (_vt.12Unk_800B9900, _._12Unk_800B9900-func_801023B0).
- **Cut before func_80102200: proven.** `open+`. .rodata of A (floats D_800B9500-D_800B9520, vtable,
  floats D_800B9708-D_800B9710, used by func_80101F60/func_801020A4/func_801021D0) ends with junk
  `0x53474532` ("SGE2") at 0x800B9718, before B's vtable at 0x800B9720. The vtables are disjoint, there are no
  cross calls, and each class has its own ctor/create pair.
- **Cut before _._12Unk_800B9900: proven.** `open+`. Vtable _vt.12Unk_800B9900 holds only C's methods. No cross
  calls. Same ctor/create layout as the single-class TUs of the family. No junk is expected: B's vtable
  ends at 0x800B9900, which is already aligned.
- Rejected: func_801021D0 and func_801022E0 (`open+`), and func_801023B0 (`open`). Each is a slot of
  its own class's vtable.

## src/seg2/tu_CA7B0
Purpose: one C2F00-derived class (vtable _vt.12Unk_800B9AE0). Candidate func_80102460 rejected (vtable slot).

## src/seg2/tu_CA860
Purpose: the player (paperboy) class. Evidence: vtable _vt.12Unk_80128FD8 and the strings "gopapr", "SCPGIRL",
trick names (SUPERMAN, TABLETOP, HANDSTAND, TAILWHIP), cheat strings (CHEAT, IMPOSSIBLE, INHUMAN...)
and FX names (FXfont, FXquake, FXbundle, FXpowrup).
Candidates: 22 `open` starts, all in the tail func_80107644-func_80107A24. Rejected: that run is
unreferenced getters/setters of fields 0x154-0x4FC of this class (out-of-line inline accessors).
Nothing separates them.

## src/seg2/tu_CFE20
Purpose: one C2F00-derived class (vtable _vt.12Unk_800BA890). Candidate _._12Unk_800BA890 rejected (the class ctor;
its vtable is the same table).

## src/seg2/tu_D01A0
Purpose: one C2F00-derived class (vtable _vt.12Unk_800BAA70). Candidate func_80107E50 rejected (vtable slot).

## src/seg2/tu_D0250
Purpose: one C2F00-derived class (vtable _vt.12Unk_800BAC50). It also has a lead function func_80107E70
(called from tu_C2F00) and two unreferenced vec3 getters/setters at the end (fields 0x14C-0x154).
Candidate func_80107F80 rejected (vtable slot).

## src/seg2/tu_D03F0
Purpose: one C2F00-derived class (vtable _vt.12Unk_800BAE30). Candidate func_801080A0 rejected (vtable slot).

## src/seg2/tu_D0710
Purpose: the D0710 base class. It has vtable _vt.12Unk_800BB200, a ctor/dtor (_._12Unk_800BB200/__12Unk_800BB200,
called by every derived class), and default virtuals that every derived vtable shares.
Candidates: func_80108380, func_80108390, func_801083A0, func_801083C0 (`open`). Rejected: all are
slots of _vt.12Unk_800BB200, the base's own vtable.

## src/seg2/tu_D07B0
Purpose: one D0710-derived class (vtable _vt.12Unk_800BB250).
Candidate: _._12Unk_800BB250 (`open+`, the ctor). Rejected: vtable _vt.12Unk_800BB250 holds func_801083D0 on the
left and func_801085B4/func_80108614 on the right (one class).

## src/seg2/tu_D0A00
Purpose: one D0710-derived class (vtable _vt.12Unk_800BB290). Candidates func_801087A0 and func_80108800
rejected (vtable slots).

## src/seg2/tu_D0BF0
Purpose: one D0710-derived class (vtable _vt.12Unk_800BB328; big update func_80108810).
Candidate func_80109450 rejected (vtable slot).

## src/seg2/tu_D5370
Purpose: the D0710-family factory. func_8010CF90 is a switch (jtbl_800BB500) that calls the create
function of every D0710-derived class. It also has a small singleton (.data D_80129020;
func_8010D1F4/_._12Unk_8010D22C/__12Unk_8010D22C are called from tu_86D20).
Candidate: _._12Unk_8010D22C (`open`). Rejected: functions on both sides use the private D_80129020
(func_8010D1F4 on the left, _._12Unk_8010D22C/__12Unk_8010D22C on the right).

## src/seg2/tu_D5D70
Purpose: two D0710-derived classes: A (vtable _vt.12Unk_800BB640: func_8010D990, ctor _._12Unk_800BB640, create
__12Unk_800BB640, func_8010DE90) and B (_vt.12Unk_800BB688: func_8010DF50 .. func_8010E198).
- **Cut before func_8010DF50: proven.** `open+`. A's vtable ends with junk `0x42800000 0x42800000` at
  0x800BB678 (those slots would be outside a 6-slot vtable). B's rodata starts at D_800BB680. Each class
  has its own ctor/create pair. No cross calls.
- Rejected: func_8010DE90 (`open+`, a slot of A's vtable), func_8010E1A0 (`open`, an unreferenced
  0x8 stub at the end).

## src/seg2/tu_D67B0
Purpose: two D0710-derived classes: A (vtable _vt.12Unk_800BB740: ctor _._12Unk_800BB740, create __12Unk_800BB740,
func_8010E440, func_8010E55C, stub func_8010E608) and B (_vt.12Unk_800BB7B8: func_8010E610, func_8010EAA4, ctor
_._12Unk_800BB7B8, create __12Unk_800BB7B8).
- **Cut before func_8010E610: proven.** `open+`. Junk `0x800F27C4 0x800F26D8 0x800F27C4` at
  0x800BB794-0x800BB79C ends A's rodata (_vt.12Unk_800BB740-D_800BB790). B's floats start at D_800BB7A0.
  Separate vtables and ctor pairs.

## src/seg2/tu_D6F50
Purpose: two D0710-derived classes: A (vtable _vt.12Unk_800BB7F0: ctor _._12Unk_800BB7F0, create __12Unk_800BB7F0,
func_8010EBD8) and B (_vt.12Unk_800BB840: func_8010EBE0, ctor _._12Unk_800BB840, create __12Unk_800BB840,
func_8010ED6C).
- **Cut before func_8010EBE0: proven.** `open+`. ASCII junk `"r\0\0\0" "goDo"` at
  0x800BB828 ends A's vtable. B's rodata is D_800BB830/D_800BB840. Separate classes, no cross calls.

## src/seg2/tu_D71A0
Purpose: one D0710-derived class (vtable _vt.12Unk_800BB8A0; big update func_8010EDC0).
Candidates: func_8010F5A0 (`open`) rejected (vtable slot). func_8010F680 (`open`) rejected (an
unreferenced 0x8 stub at the end).

## src/seg2/tu_D7A70
Purpose: two D0710-derived classes: A (vtable _vt.12Unk_800BB930: func_8010F690, func_8010F880, ctor/create
_._12Unk_800BB930/__12Unk_800BB930) and B (_vt.12Unk_800BB998: func_801101C0, func_80110968, ctor/create
_._12Unk_800BB998/__12Unk_800BB998).
- **Cut before func_801101C0: proven.** `open+`. A's 6-slot vtable is followed by a 7th slot pair
  `0, func_8012249C`. That pair is a stale copy of the last slot of the 59-slot vtables (padding),
  ending at 0x800BB970. B's rodata starts at D_800BB970. Separate classes, no cross calls.

## src/seg2/tu_DB5B0
Purpose: two unrelated classes.
(1) __12Unk_801131D0-__12Unk_801133E8: a singleton table of 0x2C-byte records with 8-character names.
.data D_80129050 holds the instance. tu_86D20 creates it (`new 8`, ctor __12Unk_801133E8), loads it with
func_801133A0(this, "LEVELS\\GROUND.PGB"), and frees it (func_801132D0, dtor _._12Unk_801133E8). tu_8F360
allocates and indexes it (func_8011330C, func_80113210). tu_E0080 finds records by name
(func_80113244, strnicmp).
(2) func_80113400-func_801139BC: a 0x18-byte position that can be attached to a parent (vec3, radius
at 0xC, parent at 0x10, flag at 0x14). It has SetParent, IsWithin, Set/GetWorldPos, the trivial dtor
_._12Unk_80113994 and the ctor __12Unk_80113994 (radius = 1.0). Callers: tu_B38C0/B78F0/BFF50/BA380/C2F00/
D7A70/8BA90/8D9F0.
- **Cut before func_80113400: proven.** `open+`. .rodata of (1) (D_800BBA80-D_800BBA88, the floats of
  the record ctor) is followed by junk `0x801004B0` at 0x800BBA8C, which is in the middle of a
  function. (2)'s ctor uses D_800BBA90. The private .data D_80129050 is used only by (1). No cross calls,
  and the two halves have disjoint callers.
- Rejected: func_80113210, func_801132D0, func_801133A0 (`open+`). These are members of (1): the same
  {count, ptr} layout and the same singleton. Also rejected: func_801136E0, func_801137C0,
  func_80113940, func_80113960, _._12Unk_80113994 (`open+`). These are members of (2): its ctor initialises
  exactly the fields (2)'s methods use. Several starts are `open+` only because of this one rodata pad.
  Name evidence: "LEVELS\\GROUND.PGB" for (1).

## src/seg2/tu_DBDA0
Purpose: the deepest base of the DE960 family. Its own vtable _vt.12Unk_800BBAA0 has 5 slots. func_801139D8 is
in every family vtable. __12Unk_800BBAA0 is the base ctor (called from tu_DE960/E1460).
Candidates: func_801139D0 and _._12Unk_800BBAA0 (`open`). Rejected: vtable slots of D_800BBAA0.

## src/seg2/tu_DBE20
Purpose: (1) func_80113A40-__12Unk_801158A8: the game data / front-end text module. Strings "GameData",
"FONTS", "MAINFONT", "PAPER", "TITLE", "Paperboy", "Papergirl", colour codes "%SBLK"/"%SWHT"/...;
large .data tables D_80129080/D_801291F4/D_80129368; singleton D_80129060; called from tu_88A80/89A50/
89D80/8A2A0/8A720 and many object TUs.
(2) func_801158E0-__12Unk_800BC330: a DE960-derived class with vtable _vt.12Unk_800BC330 (ctor __12Unk_800BC330,
called by the tu_DDF60 factory).
- **Cut before func_801158E0: proven.** `open+`. Junk `0x800FF01C 0x800FEFE4` at 0x800BC328 ends
  (1)'s .rodata (last label D_800BC324, used by func_8011562C), before vtable D_800BC330. Separate
  class, no cross calls. func_8011592C/func_80115974 are identical to the same methods in the
  single-class TUs DDE30, DE740, DFF10 and E0080.

## src/seg2/tu_DDE30
Purpose: one DE960-derived class (vtable _vt.12Unk_800BC390, ctor __12Unk_800BC390). Candidates func_80115A60 and
_._12Unk_800BC390 rejected (vtable slots).

## src/seg2/tu_DDF60
Purpose: (1) func_80115B80-func_80115EC0: a singleton manager (.data D_801294E0; dtor _._12Unk_800BC3F0,
ctor __12Unk_800BC3F0; its vtable _vt.12Unk_800BC3F0 at +8 derives from a tu_25690 class). It holds the
factories func_80115C20-func_80115E00, which `new` + construct the DE960-derived classes of tu_E0080,
DE8C0, DBE20, DDF60 and DE740 (called from tu_BA380/A2C70), state setters for tu_86D20, and
GetInstance func_80115EC0.
(2) func_80115ED0-func_8011634C: a DE960-derived class with vtable _vt.12Unk_800BC418 and string "ODB" (ctor
__12Unk_800BC418). tu_DE8C0 derives from it.
- **Cut before func_80115ED0: proven.** `open+` (.rodata: _vt.12Unk_800BC3F0 for (1), then "ODB"
  D_800BC410 and _vt.12Unk_800BC418 for (2), with the boundary at 0x800BC410, which is aligned). The classes
  are separate, the private D_801294E0 is used only by (1), and every other DE960-derived class is
  its own object. The call from (1)'s factory func_80115D88 to (2)'s ctor __12Unk_800BC418 is the same
  call the factory makes into other TUs' ctors.
- Rejected: _._12Unk_800BC3F0 (`open`), and func_80115C20, func_80115D10, func_80115E00, func_80115EC0
  (`open+`). They are all members of the manager (they use this->0x14 or D_801294E0).

## src/seg2/tu_DE8C0
Purpose: one class derived from tu_DDF60's class (2) (vtable _vt.12Unk_800BC4E0). Candidate func_80116570
rejected (vtable slot).

## src/seg2/tu_DE960
Purpose: the DE960 base class (own vtable _vt.12Unk_800BC580, whose slots fill every family vtable). It has
the large drawing/update func_80116CD8 and the base ctor/dtor __12Unk_800BC580/func_80117AB0.
Candidates: func_801178C0, func_80117A10, _._12Unk_800BC580 (`open+`) and func_80117B20 (`open`).
Rejected: all are slots of D_800BC580.

## src/seg2/tu_E0080
Purpose: one DE960-derived class (vtable _vt.12Unk_800BC640). It looks up names in the tu_DB5B0 GROUND.PGB table
(func_80117CF8 → func_80113244). Candidates func_80117CB0 and _._12Unk_800BC640 rejected (vtable slots).

## src/seg2/tu_E0240
Purpose: unidentified graphics/2D routines. Floats 1/32, 32 and 0.5; calls into tu_21B40/23450;
entry points are called from tu_E50C0 and tu_90C10.
Candidates: func_80118AC0 (`open`). Rejected: it is a static-looking helper called only from
func_801185F4 on the left. func_80118F60 (`open`): rejected, because func_80118E6C (left, no
outside callers) is called from _._12Unk_80119048 on the right. One object.

## src/seg2/tu_E1460
Purpose: (1) func_80119080-func_801192EC: the E1460 base class. It has a 12-slot vtable _vt.12Unk_800BC6D0,
ctor func_80119238, then unreferenced inline accessors of its fields 0x0-0x1C, and the empty virtuals
func_801192E0/func_801192E8. (2) func_801192F0-func_801193F8: a trivial derived class (vtable
_vt.12Unk_800BC740) whose methods forward to (1) (dtor _._12Unk_800BC740, ctor func_801193F8, created by tu_E1810).
- **Cut before func_801192F0: proven.** `open+`. A's vtable is 12 slots plus junk `0x800F9B64` at
  0x800BC73C (the middle of a function in tu_BFF50). Then comes (2)'s vtable D_800BC740. The forwarders
  are the same per-class copies found in each single-class derived TU (E2430, E3240, E4F80...).
- Rejected: func_80119100 and func_801191F0 (`open`, slots of _vt.12Unk_800BC6D0). Also rejected:
  func_80119280, func_801192C0, func_801192E0 (`open+`), which are (1)'s inline accessors and empty
  virtuals (_vt.12Unk_800BC6D0 holds func_801192E0/E8).

## src/seg2/tu_E1810
Purpose: (1) func_80119430-__12Unk_801198C8: the manager of the E1460 family. Strings "OBF", "Master.EDB",
"FX"; singleton .data D_80129570 and D_80129580. It has factories func_80119638-func_80119710 for the
classes in E50C0/E1460/E27E0/E2430/E3240/E4F80, and entry points for tu_85BC0/86D20/8A720 that drive
tu_E3450/E4DB0. (2) func_801198E0-func_8011A014: an E1460-derived class (vtable _vt.12Unk_800BC810, ctor
func_8011A014).
- **Cut before func_801198E0: proven.** `open+`. (1)'s rodata (strings D_800BC7B0-D_800BC7C0) ends with
  junk `0x8012253C 0 0x80122520` at 0x800BC7C4. (2)'s rodata starts at D_800BC7D0. The .data order agrees
  (D_80129570/80 for (1), D_80129590 for (2)). (1) calls (2)'s ctor func_8011A014, the same way it
  calls the ctors in the other family TUs.
- Rejected: func_801195E0, func_80119680, func_80119710 (`open`). These are inside (1): small getters
  and the factory run.

## src/seg2/tu_E2430
Purpose: one E1460-derived class (vtable _vt.12Unk_800BC880). Candidates func_8011A1A0, func_8011A2C0 and
_._12Unk_800BC880 rejected (vtable slots).

## src/seg2/tu_E27E0
Purpose: one E1460-derived class (vtable _vt.12Unk_800BC8F8) and two global helpers. func_8011A580 and
func_8011A760 are called from many object TUs; they use the tu_DBE20 game-data singleton D_80129060.
Candidate func_8011A580 (`open`): rejected. The class's first method func_8011A400 would stay on the
left with the rest of its vtable on the right, and it calls func_8011A760, which is on the right.
Candidates func_8011AE30 and func_8011AE50 (`open`): rejected, they are unreferenced inline accessors
at the end.

## src/seg2/tu_E3240
Purpose: one E1460-derived class (vtable _vt.12Unk_800BC960). Candidates func_8011AED0 and func_8011AEF0
rejected (vtable slots).

## src/seg2/tu_E3450
Purpose: the manager of the E3380 family. It derives from E3380 (ctor func_8011C070, dtor
_._12Unk_8011C070, singleton D_80129580) and holds a pointer array at 0x20/0x24/0x28: Add func_8011BE88,
Find-by-name func_8011BF40, Grow func_8011BFD4. Factories func_8011B8D8-func_8011BDB8 (called from
tu_8AF90) create the classes of tu_E4630 (x2), E4500, E4710, E4560, E4490 and E33D0.
Candidates: func_8011B780 (`open`). Rejected: a helper called only from func_8011B070 (left), which
also calls func_8011B804/814/824 on the right. func_8011BF40, _._12Unk_8011C070, func_8011C070 (`open`):
rejected, they are the same class (the fields 0x20-0x28 are used on both sides).

## src/seg2/tu_E4630
Purpose: two E3380-derived classes without vtables. Each is a (dtor _._12Unk_8011C26C / _._12Unk_8011C2DC
calling the base dtor _._12Unk_8011AFC4, ctor func_8011C26C / func_8011C2DC calling __12Unk_8011AFC4) pair.
They are created by the separate factories func_8011B9A8 and func_8011B8D8 in tu_E3450.
- **Cut before _._12Unk_8011C2DC: likely.** `open`; no .rodata/.data, so sections say nothing. Every
  other class of the family (E33D0, E4490, E4500, E4560, E4710) is exactly this pair in its own padded
  object. _._12Unk_8011C26C is one of 6 identical per-object copies (one in each of those TUs). Each of
  the 7 classes has its own factory.

## src/seg2/tu_E47D0
Purpose: one class: a named-entry list. Ctor func_8011C9A4 sets 0x0 = 7 and clears 0x4-0x10. There is
an array of 16-byte entries at 0x4/0x8/0xC with names at +8 (Find func_8011C6CC, Add/Grow
func_8011C7F4/func_8011C8D8, Clear func_8011C938, trivial dtor _._12Unk_8011C9A4). It is used by
tu_E1810/E27E0/E50C0/E3450/E4DB0.
Candidates: func_8011C770 (`open`). Rejected: it calls func_8011C3F0, which has no outside callers
and is on the left. func_8011C930 and _._12Unk_8011C9A4 (`open`): rejected, they are the ctor/dtor and
accessors of the same layout (func_8011C938 frees 0x4 and resets 0x0 = 7, like the ctor).

## src/seg2/tu_E4DB0
Purpose: wrappers called from tu_E1810 (one call each) that forward to the tu_E47D0 list class; they
use the .data D_80129590 of tu_E1810's class.
Candidates func_8011CA70 and func_8011CB30 (`open`) rejected: there is no evidence for a cut, and the
functions are uniform.

## src/seg2/tu_E4F80
Purpose: one E1460-derived class (vtable _vt.12Unk_800BC9F0). Candidates func_8011CC10 and func_8011CC30
rejected (vtable slots).

## src/seg2/tu_E5930
Purpose: one class derived from the tu_21B40/23450 class (25-slot vtable _vt.12Unk_800316E4).
Candidate func_8011D630 rejected (vtable slot).

## src/seg2/tu_E7550
Purpose: the ".bvb" file loader/renderer. Private .data D_801295B0 and .bss D_80129650-D_80129680.
func_80120B94 is a slot of the 21-slot table D_800BCCC0 (shared with tu_40CC0/43DD0/49630). The TU
ends with the usual run of unreferenced inline copies.
Candidate func_80120BB0 (`open`): rejected, it is in that inline-copy tail.

## src/seg2/tu_E8FD0
Purpose: (1) func_80120BF0-func_80121358: the ".idb" file class. Vtable _vt.12Unk_800BCE78, the 21-slot table
D_800BCDC8 with func_80121214, and a tail of unreferenced inline copies func_80121230-func_80121358
(identical copies in many TUs). (2) func_80121360-__12Unk_801215CC: a class with vtable _vt.12Unk_800BCEE0
(derived from a tu_1BE30 class). It formats "\nFile: " (func_80121360); ctor func_80121578.
- **Cut before func_80121360: proven.** `open+`. ASCII junk `"AL%C" "RIHW"` at 0x800BCEC8 ends (1)'s
  rodata (after vtable _vt.12Unk_800BCE78). (2)'s rodata (D_800BCED0, "\nFile: ", _vt.12Unk_800BCEE0) follows.
  Separate classes, no cross calls. The structure also matches E7550 (".bvb") and E9AE0 (".mdb"):
  a file class, a 21-slot table member, then inline copies, and there the object ends (per-object
  inline copies, (f)).
- Rejected: func_80121230, func_80121270, func_801212C0 (`open+`): they are inside (1)'s inline-copy
  tail. _._12Unk_800BCEE0 (`open+`): a slot of (2)'s vtable.
- Weak alternative, not proposed: func_801215B0/__12Unk_801215CC, two 4-byte colour helpers (copy;
  set to 0xFFFFFFFF) called from tu_108580/108960/10B1B0. They could be a tiny separate object, but
  nothing positive supports a cut before func_801215B0 (`open`).

## src/seg2/tu_E9AE0
Purpose: the ".mdb" file class (vtable _vt.12Unk_800BD150; func_80122178 is in the 21-slot table D_800BD0A0),
ending with inline copies.
Candidates: func_80121E50 (`open+`). Rejected: a helper called from func_80121700 (left) and
func_8012204C (right). func_80121FF0 and func_80122000 (`open+`): rejected, they are slots of
D_800BD150. func_801221A0 and func_801221E0 (`open`): rejected, they are in the inline-copy tail.

---

## cuts
src/seg2/tu_CA340	func_80102200	proven	junk "SGE2" at 800B9718 ends class A rodata; vtables _vt.12Unk_800B9528/_vt.12Unk_800B9720 disjoint, no cross calls
src/seg2/tu_CA340	_._12Unk_800B9900	proven	open+; vtable _vt.12Unk_800B9900 holds only this side; own ctor/create pair like the single-class C2F00-family TUs
src/seg2/tu_D5D70	func_8010DF50	proven	junk 42800000x2 after vtable _vt.12Unk_800BB640 ends class A rodata; class B vtable _vt.12Unk_800BB688, own ctor/create
src/seg2/tu_D67B0	func_8010E610	proven	junk 800F27C4.. at 800BB794 ends class A rodata; class B vtable _vt.12Unk_800BB7B8, own ctor/create
src/seg2/tu_D6F50	func_8010EBE0	proven	ASCII junk at 800BB828 after vtable _vt.12Unk_800BB7F0; class B vtable _vt.12Unk_800BB840, own ctor/create
src/seg2/tu_D7A70	func_801101C0	proven	stale slot pair (0,func_8012249C) pads vtable _vt.12Unk_800BB930; class B rodata from D_800BB970, vtable _vt.12Unk_800BB998
src/seg2/tu_DB5B0	func_80113400	proven	junk 801004B0 at 800BBA8C ends GROUND.PGB table rodata; private D_80129050 left only; attachable-position class right
src/seg2/tu_DBE20	func_801158E0	proven	junk at 800BC328 ends game-data rodata; DE960-derived class with vtable _vt.12Unk_800BC330 follows
src/seg2/tu_DDF60	func_80115ED0	proven	open+; singleton manager (D_801294E0, vtable _vt.12Unk_800BC3F0) left, DE960-derived "ODB" class (vtable _vt.12Unk_800BC418) right
src/seg2/tu_E1460	func_801192F0	proven	junk 800F9B64 at 800BC73C ends base vtable _vt.12Unk_800BC6D0; derived forwarding class (vtable _vt.12Unk_800BC740) right
src/seg2/tu_E1810	func_801198E0	proven	junk at 800BC7C4 ends manager rodata (OBF/Master.EDB/FX); E1460-derived class (vtable _vt.12Unk_800BC810) right; .data order agrees
src/seg2/tu_E4630	_._12Unk_8011C2DC	likely	second E3380-derived dtor/ctor pair; every other class of the family is its own padded object; separate factories
src/seg2/tu_E8FD0	func_80121360	proven	ASCII junk at 800BCEC8 ends .idb class rodata after inline-copy tail; "\nFile:" class (vtable _vt.12Unk_800BCEE0) right

## purpose
src/seg2/tu_C2E50	C2F00-derived world-object class (vtable _vt.12Unk_800B8DA0)
src/seg2/tu_C2F00	world-object base class (vtable _vt.12Unk_800B9300) shared by all 59-78-slot object vtables; big update func_800FBA94
src/seg2/tu_CA340	three C2F00-derived classes (vtables _vt.12Unk_800B9528, _vt.12Unk_800B9720, _vt.12Unk_800B9900)
src/seg2/tu_CA7B0	C2F00-derived class (vtable _vt.12Unk_800B9AE0)
src/seg2/tu_CA860	player (paperboy/papergirl) class: "gopapr", trick names, cheat strings, FX names (vtable _vt.12Unk_80128FD8)
src/seg2/tu_CFE20	C2F00-derived class (vtable _vt.12Unk_800BA890)
src/seg2/tu_D01A0	C2F00-derived class (vtable _vt.12Unk_800BAA70)
src/seg2/tu_D0250	C2F00-derived class (vtable _vt.12Unk_800BAC50) plus lead function func_80107E70
src/seg2/tu_D03F0	C2F00-derived class (vtable _vt.12Unk_800BAE30)
src/seg2/tu_D0710	D0710 base class (vtable _vt.12Unk_800BB200, ctor/dtor, default virtuals) of the 6-slot object family
src/seg2/tu_D07B0	D0710-derived class (vtable _vt.12Unk_800BB250)
src/seg2/tu_D0A00	D0710-derived class (vtable _vt.12Unk_800BB290)
src/seg2/tu_D0BF0	D0710-derived class (vtable _vt.12Unk_800BB328)
src/seg2/tu_D5370	D0710-family factory (switch jtbl_800BB500 over all create functions) and singleton D_80129020
src/seg2/tu_D5D70	two D0710-derived classes (vtables _vt.12Unk_800BB640, _vt.12Unk_800BB688)
src/seg2/tu_D67B0	two D0710-derived classes (vtables _vt.12Unk_800BB740, _vt.12Unk_800BB7B8)
src/seg2/tu_D6F50	two D0710-derived classes (vtables _vt.12Unk_800BB7F0, _vt.12Unk_800BB840)
src/seg2/tu_D71A0	D0710-derived class (vtable _vt.12Unk_800BB8A0)
src/seg2/tu_D7A70	two D0710-derived classes (vtables _vt.12Unk_800BB930, _vt.12Unk_800BB998)
src/seg2/tu_DB5B0	GROUND.PGB record table singleton (D_80129050) and a parent-attachable position class
src/seg2/tu_DBDA0	deepest base class (vtable _vt.12Unk_800BBAA0) of the DE960 family
src/seg2/tu_DBE20	game data/front-end text module (GameData, FONTS, Paperboy/Papergirl, colour codes) and a DE960-derived class (vtable _vt.12Unk_800BC330)
src/seg2/tu_DDE30	DE960-derived class (vtable _vt.12Unk_800BC390)
src/seg2/tu_DDF60	singleton manager with factories for DE960-derived classes (D_801294E0) and the "ODB" DE960-derived class (vtable _vt.12Unk_800BC418)
src/seg2/tu_DE8C0	class derived from tu_DDF60's "ODB" class (vtable _vt.12Unk_800BC4E0)
src/seg2/tu_DE960	DE960 base class (vtable _vt.12Unk_800BC580) of the D_800BC3xx-6xx class family
src/seg2/tu_E0080	DE960-derived class (vtable _vt.12Unk_800BC640) using the GROUND.PGB table lookup
src/seg2/tu_E0240	unidentified graphics/2D routines (1/32 scaling), entry points for tu_E50C0 and tu_90C10
src/seg2/tu_E1460	E1460 base class (vtable _vt.12Unk_800BC6D0) and a trivial forwarding subclass (vtable _vt.12Unk_800BC740)
src/seg2/tu_E1810	E1460-family manager ("OBF", "Master.EDB", "FX"; factories) and an E1460-derived class (vtable _vt.12Unk_800BC810)
src/seg2/tu_E2430	E1460-derived class (vtable _vt.12Unk_800BC880)
src/seg2/tu_E27E0	E1460-derived class (vtable _vt.12Unk_800BC8F8) plus global helpers func_8011A580/func_8011A760
src/seg2/tu_E3240	E1460-derived class (vtable _vt.12Unk_800BC960)
src/seg2/tu_E3450	E3380-derived manager (singleton D_80129580, named pointer array) with factories for the E3380 family
src/seg2/tu_E4630	two E3380-derived classes (dtor/ctor pairs, no vtable)
src/seg2/tu_E47D0	named-entry list class (16-byte entries, Find/Add/Clear)
src/seg2/tu_E4DB0	wrappers for tu_E1810 over the tu_E47D0 list class
src/seg2/tu_E4F80	E1460-derived class (vtable _vt.12Unk_800BC9F0)
src/seg2/tu_E5930	class derived from the tu_21B40/23450 class (vtable _vt.12Unk_800316E4)
src/seg2/tu_E7550	".bvb" file loader/renderer class
src/seg2/tu_E8FD0	".idb" file class and a "\nFile:" class (vtable _vt.12Unk_800BCEE0)
src/seg2/tu_E9AE0	".mdb" file class (vtable _vt.12Unk_800BD150)

## Outside scope

- **Misplaced function starts (branch targets split off as functions):**
  - `func_80115EB8` (tu_DDF60) is the tail of `func_80115E84`. `func_80115E84` branches to it with
    `beqz $v0, func_80115EB8`, and the code falls into it with no return of its own.
  - `func_8011C7E4` and `func_8011C7EC` (tu_E47D0) are the two return paths of `func_8011C7A8`
    (`bnez .., func_8011C7EC`, `beqz .., func_8011C7E4`).
- **Junk counted as table slots.** spimdisasm's rodata labels include the junk padding at the end of
  an object's .rodata, so `tools/tu_evidence.py` counts junk words that look like function pointers as
  table slots:
  - _vt.12Unk_800BB930 (tu_D7A70) has 6 real slots. Its 7th pair `0, func_8012249C` is padding (hence the
    spurious "elsewhere tu_EA5D0:1").
  - _vt.12Unk_800BC740 (tu_E1460) has 12 real slots. Its 13th pair `0, func_80122240` is padding.
  - _vt.12Unk_800BC6D0 ends in junk `0x800F9B64`.
  - Other vtable labels with trailing junk: _vt.12Unk_800BB640, _vt.12Unk_800BB7F0, _vt.12Unk_800BCE78 and D_800BCEE0.
  - Float labels with trailing junk: D_800BBA88, D_800BB790, D_800B9710, D_800BC324 and D_800BC7C0.

  These junk words are pad bytes. The coordinator may want `sect_split`/`tu_owner` and the sheet tool
  to treat them as padding (and, after these cuts, as `.rodata` piece ends). A quick scan of seg2
  `.rodata` for words that are not function starts, ASCII, or stale vtable pairs right before a 0x10
  boundary would find more hidden boundaries cheaply.
- **Pattern worth exploiting elsewhere:** in the D0710 and C2F00 families, every class's ctor (0x24)
  and create function (0x34-0x70) are emitted next to its methods. In the E7550/E8FD0/E9AE0 file
  classes, the object ends with a run of unreferenced inline accessor copies.
- D_80129580 (in tu_E1810's .data) is the E3450 manager's singleton: E3450's ctor/dtor write it, and
  tu_E1810's func_80119430 reads it. The ownership is consistent with link order (a global defined in
  the E1810 manager file), so no change is needed. Noted only because the writes are in another TU.
