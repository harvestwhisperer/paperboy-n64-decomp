# TU review, batch 6 (seg2 EA5D0..EDB10, seg3 F5430..110160)

26 TUs reviewed. Every candidate was checked against its sheet. I read the asm for EAD50, F5430,
FD0A0, 108960, 10B1B0 and 110160, and the .data/.rodata asm for those TUs and for F5C80, FC500,
102110 and 103CB0. TUs whose only `open`/`open+` starts fall inside one class's vtable span, or among
the tiny per-object inline copies at an object's end, got a quick look (one paragraph each).

## A pattern worth knowing: module heap ids

Several seg3/seg2 modules each own one 4-byte `.data` word initialised to -1. It is a heap id: it
is passed to `func_8004B3BC` (push heap) before `__builtin_vec_new`, then `func_8004B390` pops.
Each module also has a one-line setter. `func_800C01F0` (tu_885D0, the seg3 loader) calls six
setters in turn after it DMAs seg3: `func_801468DC`, `func_80147C64` (10B1B0), `func_801427DC`,
`func_801417CC` (108960), `func_8013084C` (F5C80) and `func_8013432C` (FC500). Each of these words
sits at the start of its own 0x10 `.data` slot. In F5C80 (`D_801481A0`), FC500 (`D_801481C0`) and
FD0A0 (`D_801481D0`), the other 12 bytes of the slot are **linker junk** (code fragments such as
`0x8FB00010 0x03E00008`). So the word is 4 bytes and an object boundary follows it. Two such words in
one TU therefore mean two objects. This explains the extra cuts in EAD50, FD0A0, 108960 and 10B1B0.

## seg2

### src/seg2/tu_EA5D0
Purpose: the root base class of the game-object/UI hierarchy. Its vtable `_vt.14GolWorldEntity` (19 slots)
is the prefix of about 40 derived vtables in main, seg2 and seg3 (all the 76-slot UI-screen vtables
included). It also holds non-virtual base methods called from many TUs.
Rejected: `func_80122200` and `func_80122210` (`open`) are both slots of `_vt.14GolWorldEntity`. One object.

### src/seg2/tu_EAD50 — 3 objects
- **Cut `func_80123340` (proven).** `open+`, `.rodata`/`.data` ok. Left: the class with vtable
  `_vt.12Unk_800BD268`. All 16 of its slots in this TU lie left (80122970..801230D8, 80123264), plus its
  helper/new/delete trio 8012318C/801231D0/80123264 and its heap id `D_801295C0` (setter
  `func_80122CE8`). Right: a module with its own heap id `D_801295D0` (setter `func_80124198`,
  called from tu_7FE0). Its main function `func_80123340` sets up an array of 0x44-byte elements
  (`__8Particle` constructs each one). The two heap ids sit in separate 0x10 slots (d). No calls
  cross the cut (b). The left part ends in tiny inline-looking copies 80123304..80123334 (f, weak:
  3-instruction bodies).
- **Cut `func_80124840` (proven).** `open+`. Right: the ".sdb" database class. Its vtable
  `_vt.12Unk_800BD420` (10 slots, 80124840..80125060) lies wholly right, and `_vt.12Unk_80003140` (tu_38440, a
  derived class in main) reuses three of its slots (c). Right also has 80124D58, 80124E90/80124F2C
  (called from F5430) and the object's own tail copies (`_._12Unk_800BD370` = per-object copy behind
  `_vt.12Unk_800BD370`, 80125104..80125170). Left: the element-array module, called from FCA00, E27E0, E3450
  and 90C10 (e). No calls cross the cut (b).
- Rejected: `func_80124660` (`open+`) is called only by `func_80123340` and `_._12Unk_8012480C`, both
  left. `func_80124E70`, `func_80124E80`, `func_80124E90` and `_._12Unk_800BD420` lie inside the
  `_vt.12Unk_800BD420` span. `func_80125140` and `func_80125170` are tail inline copies.

### src/seg2/tu_ED560
Purpose: one class derived from the EA5D0 base. Its vtable is `_vt.12GolBillboard`; `_vt.12Unk_800031C0` in
tu_39890 is a derived class in main.
Rejected: `func_80125530` and `func_80125580`. `func_80125580` is a slot of `_vt.12GolBillboard`, so the
class would straddle the cut. `func_801255E0` and `func_80125600` are tail inline copies. One object.

### src/seg2/tu_EDB10
Purpose: one small class with vtable `_vt.12Unk_800BD560` (75 slots; base classes in tu_25B30/tu_109C0;
`_vt.12Unk_80003560` in tu_3A950 derives from it).
Rejected: all four `open` starts fall inside the `_vt.12Unk_800BD560` span. One object.

## seg3

### src/seg3/tu_F5430
Purpose: the base class of scene elements. Its vtable `_vt.12Unk_801296E8` provides the base slots of the
F9800/FA220/FA860/FB4B0/FB9B0/FBD10 vtables. The TU also holds model lookup (": unable to find
model", ": unable to find bsp model", ": unable to find jointed model"), plus eight small dispatchers
(8012D630..8012D934). Each dispatcher calls a pointer-to-member on `this->4` and is called only from
F5C80.
Rejected: `func_8012D630`, `func_8012D700`, `func_8012D750` and `func_8012D7A0` (`open`). The
sections are silent, and the dispatchers have no data of their own. The only argument for a cut is
that their callers (F5C80 only) differ from those of the left part (FA220/FA860/FB9B0/FBD10). That is
not enough, so **`func_8012D630` is a weak alternative only**. 8012D700, 8012D750 and 8012D8D8 are
identical to each other (distinct methods with the same body, not inline copies).

### src/seg3/tu_F5C80
Purpose: the scene/effect loader (".ceb", ".srf", "Unable to open: ", ": Unable to find effect").
It creates the F5430-derived element objects; its heap id is `D_801481A0`, junk-padded.
Rejected: `func_80131400`, `func_80131430`, `func_80131480` and `func_801314B0` are the object's tail
of per-object inline copies (`func_80131400` behind the shared-layout table `D_80129940`). One object.

### src/seg3/tu_F9800
Purpose: the image scene element (": Unable to find image"), a subclass of F5430's base (vtables
`_vt.12Unk_80129AF0`, `_vt.12Unk_80129B60`).
Rejected: `func_80131A40` and `func_80131BC0` (`open+`) split vtables whose slots lie on both sides.
`func_80131AF0` (`open+`) is called by 80131B84/80131C98/80131E44, and its twin 80131AA4 is called by
80131B3C. `func_801314D0` is called by `func_80131D48`. One object.

### src/seg3/tu_FA860
Purpose: a scene-element subclass with two vtables, `_vt.12Unk_80129C10` and `_vt.12Unk_80129C98`.
Rejected: `func_80132660` lies inside the `_vt.12Unk_80129C10` span (80132530..80132944). `func_80132960`
(`open+`) calls `func_801326EC`, a static-looking helper that 80132800 (left) also calls. One object.

### src/seg3/tu_FB9B0
Purpose: a scene-element subclass (vtable `_vt.12Unk_80129D60`) that uses FC500.
Rejected: `func_80133830`, `func_80133890` and `__12Unk_80129D60` all fall inside the `_vt.12Unk_80129D60`
span (80133854..801339BC). One object.

### src/seg3/tu_FBD10
Purpose: a scene-element subclass (vtable `_vt.12Unk_80129DA0`).
Rejected: `func_80133BD0`, `func_80133C20` and `_._12Unk_80129DA0` all fall inside or end the
`_vt.12Unk_80129DA0` span (80133AF4..80133DC0). One object.

### src/seg3/tu_FC110
Purpose: helpers called only by FC500 (no vtable, no data).
Rejected: `func_801340E0`. `func_801340B8`, on its left, is used by `func_8013413C`, on its right.
One object.

### src/seg3/tu_FC500
Purpose: a module with heap id `D_801481C0` (junk-padded, setter `func_8013432C`). It is created
from F5C80, uses FC110 and serves FB9B0.
Rejected: `func_801344F0` and `func_80134520` (`open`). Both sides use FC110 and have the same
clients, and the sections are silent. One object.

### src/seg3/tu_FCA00
Purpose: helpers that operate on instances of the EAD50 element-array module. They are called
from FD0A0 (".emb") and FA220.
Rejected: `func_80134910`, `func_80134AD0` and `_._12Unk_80134D5C` (`open`): one subsystem with the same
callers and callees, and the sections are silent. `func_80134C90` calls `func_80134C34` (left) and
is called by `_._12Unk_80134CFC`. One object.

### src/seg3/tu_FD0A0 — 2 objects
- **Cut `func_80135800` (proven).** `open+`, `.rodata` ok, `.data` ok. The `.data` piece is the
  decisive evidence. The heap id `D_801481D0` (used by 80134D70, 80135300 (setter) and 801357CC) is
  followed by junk (`0xAFB00010 0x00022100 0x0C0190EC`), which is a linker pad. The next slot,
  `D_801481E0`, is a second heap id used only by `func_80135800` (d). The left object ends with its
  per-object inline copies: `func_801357B0` is the copy behind `D_80129E20`, then 801357CC..801357F4
  (f). Left: the ".emb" loader. Right: a class with load 80135800, destructor pair 80135C28/80135C68,
  and 80135B74/80135B90, which FCA00 calls.
  **Against (b):** the left calls `func_80135800`, `_._12Unk_80135CAC` and `__12Unk_80135CAC`, which have no
  other callers. They must be non-static methods of the right-hand class. The `.data` pad outweighs
  this.

### src/seg3/tu_FE010
Purpose: the base UI-screen class (76-slot vtable `_vt.12Unk_80129F60`, derived from EA5D0). FF430 and
107570 derive from it and call its methods.
Rejected: `func_80135E90` and `func_80135EA0` (`open+`) would put `func_80135EA0` on the right,
and it is called only by `func_80135CE0` (left). `func_80135EE0`, `_._12Unk_80129F60` and the `open`
starts 801360D0..80136130 are inside the `_vt.12Unk_80129F60` span or at its tail. One object.

### src/seg3/tu_FE470
Purpose: one UI-screen class (vtable `_vt.12Unk_8012A208`).
Rejected: all `open` starts (80136500..80136540) are slots of `_vt.12Unk_8012A208`. One object.

### src/seg3/tu_FE880
Purpose: a UI screen for player/character entry ("PAPERBOY", "PAPERGIRL", " END", "%c", "SCEC",
"NGN", "NGG"; vtable `_vt.12Unk_8012A510`).
Rejected: `func_80136DA0` (`open+`). `func_80136DBC` (right) is called only by `func_80136790`
(left). `func_80136E50` (`open+`) splits `_vt.12Unk_8012A510`. The remaining `open` starts are inside the
vtable span. One object.

### src/seg3/tu_FF910
Purpose: the level-complete/medal screen ("LEVEL", "COMPLETE!", "BRONZE", "SILVER", "GOLD",
"SCORE", "INFO", "STTutor"; vtable `_vt.12Unk_8012AC58`).
Rejected: `func_80139D50` lies inside the `_vt.12Unk_8012AC58` span. One object.

### src/seg3/tu_102110 — 2 objects
- **Cut `func_8013AE00` (proven).** `open+`. The TU holds two 76-slot UI-screen vtables that do not
  overlap: every `_vt.12Unk_8012AF28` slot in this TU lies in 80139DE0..8013ADF8, and every `_vt.12Unk_8012B5E8` slot
  lies in 8013AE00..8013B970 (c). No calls cross the cut (b). `.data` `D_80148210`/`D_80148214` is
  used only by the right; the left has no `.data` (d). The same inline virtual is emitted on each
  side, `func_8013AC70` ≡ `func_8013B8D0` (the 12-TU copy; f). The strings change from "UI Static" /
  "UI BUTTON" to "LEVEL", "COMPLETE!", "FIREFLIES", "POINTS", "BRAINS", "FROGS", "ALIENS", "GOLD:" (e).
- Rejected: `func_8013AC70` and `func_8013ADC0`..`func_8013ADF0` (`open+`) lie inside the
  `_vt.12Unk_8012AF28` span. `func_8013B960` and `func_8013B970` lie inside the `_vt.12Unk_8012B5E8` span.

### src/seg3/tu_103CB0
Purpose: a UI screen with a Rumble Pak prompt ("If Using a Rumble Pak%Cinsert it now", "%VABT:GO";
vtable `_vt.12Unk_8012B938`).
Rejected: all `open` starts (8013C620..8013C670) are slots of `_vt.12Unk_8012B938`. One object.

### src/seg3/tu_107570
Purpose: a UI screen derived from FE010's screen class (vtable `_vt.12Unk_8012C538`).
Rejected: `func_8013F3C0`, `_._12Unk_8012C538` and `func_8013F460` are slots of `_vt.12Unk_8012C538`. One object.

### src/seg3/tu_108210
Purpose: a subclass of the 108960 object base, created by 108960 (": Unable to find named camera";
vtable `_vt.12Unk_8012C898`). Tentatively a named camera.
Rejected: `_._12Unk_8012C898` is a slot of `_vt.12Unk_8012C898`. One object.

### src/seg3/tu_108580
Purpose: another subclass of the 108960 base, created by `func_80141C18` (108960); vtable
`_vt.12Unk_8012C920`.
Rejected: `func_80140500` is a slot of `_vt.12Unk_8012C920`. One object.

### src/seg3/tu_108960 — 2 objects
- **Cut `func_80142320` (likely).** `open+` (`.rodata` ok, `.data` ok). The TU has two module heap
  ids: `D_80148330` (setter `func_801417CC`; users 80140BE0, 80141C18..801420D4) and `D_80148340`
  (setter `func_801427DC`; users 8014266C, 80142C0C). Both are set separately by the seg3 loader
  `func_800C01F0`, and each sits in its own 0x10 slot (d). By the pattern above, they belong to two
  objects. The cut must fall between `func_801420D4` and `func_8014266C`, and 80142320 is the only
  legal start there. Right: the ".cdb" loader (e), the class behind `_vt.12Unk_8012CB00`, accessors for
  1077B0/108210/F5C80, and the object's tail copies (`func_80142DC0` behind `D_8012CA50`).
  **Against (b):** the right calls four functions that have no other callers: `func_80140BE0` (the
  left's object-set builder), `func_80141800`, `_._12Unk_801422F8` and `__12Unk_801422F8`. They would have to
  be non-static methods. The left, which tentatively manages camera/object sets, creates the 1077B0,
  108210, 108580 and 10B1B0 subclasses. The getter twins 801407F0 ≡ 80142E08 and 80140810 ≡ 80142DF4
  are trivial 3-instruction bodies, too weak to count. This rates `likely` rather than `proven` only
  because of the (b) items.
- Rejected: `func_80140660`, `func_801406A0` and `_._12Unk_8012C960` (`open`). `func_80140630` and
  `func_80140668` are called only by `func_80140BE0`, and `func_80140734` only by
  80140750/801407A0. `func_80142DC0` and `func_80142E00` are tail inline copies.

### src/seg3/tu_10B1B0 — 3 objects
- **Cut `func_801431F0` (proven).** `open+`. Left: a subclass of the 108960 base. Its creator
  `func_80142E80` is called from 108960 (`func_80141C18`/`func_80141EA0`), its vtable is `_vt.12Unk_8012CB30`
  (3 slots, all left), and it has helpers 801430B4/801430E4. It has the same shape as 108210 and
  108580, which are separate TUs (c, e). The getters `func_80143198` and `func_801431D0` read fields
  0x20..0x40, which `func_80142E80` writes, so they stay left. Right: the ".wdb" world class (vtable
  `_vt.12Unk_8012CF40`, slots 801431F0..801471F0; `_vt.12Unk_80003AD8` in tu_3C030 derives from it). No calls cross
  the cut (b). Each side's `.rodata` is in order (left 8012CB30..8012CB70, right from `D_8012CB70`).
- **Cut `func_80147710` (proven).** `open+`. The `.rodata` piece is the decisive evidence.
  `D_8012D000` is a 4-byte -1.0f used by `__12Unk_801476D4`; it is followed by `0, 0, 0x8012249C` (a
  stale vtable slot, i.e. pad junk). Only then does `D_8012D010`/".mab" (used by 80147710..) begin. So
  an object ends between them. Further evidence: the two heap ids `D_80148350` (setter 801468DC) and
  `D_80148360` (setter 80147C64) (d), and two copies of the same inline-vtable function,
  `func_80147398` (behind `D_8012CE90`) ≡ `func_80147DC4` (behind `D_8012D020`) (f). Right: the
  ".mab" loader (vtable `_vt.12Unk_8012D0D0`, 80147710/80147CF8/80147D50), creators 80147864/801479E4 that
  build 110160 keyframe tracks, and `func_80147C70` (update all tracks).
  **Against (b):** `func_80147C70` (right) is called only by `func_80146554` (left, itself
  unreferenced). It operates on the right-hand class's track set, so it must be a non-static method.
- **Weak alternative: an extra cut at `func_801476B0` (`open+`).** 801476B0 and 801476D4 are global
  (called from 108580/108960) and come after the left object's inline-copy tail (80147398..801476A4).
  They would form a 2-function object whose `.rodata` is `D_8012D000` alone. 108960 shows that inline
  copies are not always last in an object, so I do not propose it.
- Rejected: `func_801431D0` (getter of the left class). `func_80146C50`..`_._12Unk_8012CF40` (`open+`)
  are inside the `_vt.12Unk_8012CF40` span and called by `func_801431F0`. `func_801474C0`..`func_80147680`
  (`open+`) would put `func_801476B0`/`__12Unk_801476D4`, which `func_801455C8`/`func_801452C0` call, on
  the far side of an empty-sectioned boundary. `func_80147C70` and `_._12Unk_8012D0D0` split
  `_vt.12Unk_8012D0D0`. `func_80147DE0` and `func_80147E10` are tail inline copies.

### src/seg3/tu_110160
Purpose: evaluation of keyframe-animation tracks. Every function works on one 0x18-byte record (key
array ptr, u16 counts at 4/6/8/A, float rate at 0xC, time at 0x10, flags at 0x14). `func_80147EE0`
is called by the 10B1B0 ".mab" class and by 1077B0.
Rejected: `func_80147EE0`, `func_80148000`, `func_80148010` and `func_80148080` (`open`): same
record type throughout. `func_80148080` calls `func_8014805C`. One object.

## cuts
```
src/seg2/tu_EAD50	func_80123340	proven	open+; class _vt.12Unk_800BD268 entirely left; separate heap ids D_801295C0|D_801295D0 in own .data slots; no cross calls
src/seg2/tu_EAD50	func_80124840	proven	open+; .sdb class (vtable _vt.12Unk_800BD420) entirely right with its own tail copies; no cross calls with left element-array module
src/seg3/tu_FD0A0	func_80135800	proven	open+; junk pad in .data after heap id D_801481D0; right has own heap id D_801481E0; left ends with per-object inline copies
src/seg3/tu_102110	func_8013AE00	proven	open+; two disjoint 76-slot screen vtables _vt.12Unk_8012AF28|_vt.12Unk_8012B5E8; right-only .data; same inline virtual emitted on both sides
src/seg3/tu_108960	func_80142320	likely	open+; two module heap ids D_80148330|D_80148340 each with own setter called by seg3 loader; .cdb loader; but right calls 4 left-only functions
src/seg3/tu_10B1B0	func_801431F0	proven	open+; 108960-base subclass (vtable _vt.12Unk_8012CB30, like tu_108210/108580) vs .wdb world class (vtable _vt.12Unk_8012CF40); no cross calls
src/seg3/tu_10B1B0	func_80147710	proven	open+; junk pad in .rodata after D_8012D000 before .mab; separate heap ids D_80148350|D_80148360; duplicate inline-vtable copy 80147398=80147DC4
```

## purpose
```
src/seg2/tu_EA5D0	root base class of the game-object/UI-screen hierarchy (vtable _vt.14GolWorldEntity prefixes ~40 derived vtables)
src/seg2/tu_EAD50	class _vt.12Unk_800BD268 | element-array module with heap id D_801295D0 | ".sdb" database class (vtable _vt.12Unk_800BD420)
src/seg2/tu_ED560	one class derived from the EA5D0 base (vtable _vt.12GolBillboard)
src/seg2/tu_EDB10	one small class (75-slot vtable _vt.12Unk_800BD560) derived from a main class
src/seg3/tu_F5430	scene-element base class (vtable _vt.12Unk_801296E8), model lookup by name, member-pointer dispatchers used by F5C80
src/seg3/tu_F5C80	scene/effect loader (".ceb", ".srf") creating the F5430-derived elements; heap id D_801481A0
src/seg3/tu_F9800	image scene element (": Unable to find image"), F5430 subclass
src/seg3/tu_FA860	scene-element subclass with two vtables (_vt.12Unk_80129C10, _vt.12Unk_80129C98)
src/seg3/tu_FB9B0	scene-element subclass (vtable _vt.12Unk_80129D60) using FC500
src/seg3/tu_FBD10	scene-element subclass (vtable _vt.12Unk_80129DA0)
src/seg3/tu_FC110	helper routines used only by FC500
src/seg3/tu_FC500	module with heap id D_801481C0, created from F5C80, uses FC110
src/seg3/tu_FCA00	helpers on EAD50 element-array instances, used by FD0A0 and FA220
src/seg3/tu_FD0A0	".emb" loader with heap id D_801481D0 | class with own heap id D_801481E0
src/seg3/tu_FE010	base UI-screen class (vtable _vt.12Unk_80129F60) reused by FF430 and 107570
src/seg3/tu_FE470	one UI-screen class (vtable _vt.12Unk_8012A208)
src/seg3/tu_FE880	UI screen for player/character entry (PAPERBOY/PAPERGIRL, END)
src/seg3/tu_FF910	level-complete / medal screen (LEVEL COMPLETE!, BRONZE/SILVER/GOLD, SCORE)
src/seg3/tu_102110	UI screen ("UI Static"/"UI BUTTON") | level results screen (FIREFLIES/POINTS/BRAINS/FROGS/ALIENS)
src/seg3/tu_103CB0	UI screen with Rumble Pak prompt
src/seg3/tu_107570	UI screen derived from FE010's screen class
src/seg3/tu_108210	108960-base subclass, tentatively a named camera ("Unable to find named camera")
src/seg3/tu_108580	108960-base subclass created by 108960
src/seg3/tu_108960	object-set manager creating 1077B0/108210/108580/10B1B0 subclasses (heap id D_80148330) | ".cdb" loader (heap id D_80148340)
src/seg3/tu_10B1B0	108960-base subclass (vtable _vt.12Unk_8012CB30) | ".wdb" world class | ".mab" loader of keyframe-animated objects
src/seg3/tu_110160	keyframe-animation track evaluation (0x18-byte track records)
```

## Outside scope

- **`func_80148000` (tu_110160) is not a function start.** Its only reference is
  `beqz $v0, func_80148000` inside `func_80147FE4`. It is the `count == 0` branch of 80147FE4
  (`this->0x10 = 0; return`). GCC does not branch across functions, so 80148000 should be absorbed
  into `func_80147FE4` (check pal: `func_80147FE4` pal 801481F4, `func_80148000` pal 80148210).
- **`D_80148214` (tu_102110 `.data`) is an unsymbolized pointer table.** Its 0x74 bytes of words
  `0x8012B1A8`, `0x8012B1AC`, `0x8012B1DC`, ... `0x8012B3EC` point into tu_102110's `.rodata`. The
  targets are strings ("RACE...", "The ..."), which splat shows as `.float`. They are raw words, not
  symbols, so a shifted build would break and the target strings have no labels. It is used by
  `func_8013B240`. The table ends with `0, 0x0C011888, 0x02202021`: junk after the table's end.
- **Labels that include pad junk:** `D_8012D000` (10B1B0 `.rodata`, 0x10 shown, should be 4 bytes;
  `0x8012249C` at +0xC is junk), `D_801481A0`, `D_801481C0` and `D_801481D0` (`.data`, 4-byte words
  followed by 12 junk bytes). These pads are object-boundary evidence, as in `docs/rom_layout.md`.
  The `.data`/`.rodata` piece cuts for FD0A0 and 10B1B0 should fall right after them.
- **`D_80129690` (tu_F5430 `.rodata`) is the string ": unable to find jointed model"**, shown as
  `.word`s. The neighbouring model strings decode as `.asciz`.
- **Inline-copy placement is not strictly "last in the object".** 108960 has accessor copies at
  801407D4..80140824, in the middle of an object (80140830 is `ro-no`). Treat "after the tail copies"
  as weak evidence when reviewing other TUs.
- **The heap-id idiom could be checked project-wide.** Look for a -1 `.data` word passed to
  `func_8004B3BC`, with a one-line setter. Every TU holding two such words that are not adjacent most
  likely holds two objects, which makes this a cheap detector for hidden cuts.
