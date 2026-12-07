# TU review, batch 3 (main 462D0–4ECE0, seg2 881A0–9C470)

38 coarse TUs reviewed; every one got at least a look at its asm. Cuts proposed: 9 proven, 2 likely.
Addresses are us vram unless marked "rom".

## Patterns used as evidence

- **Short class-body methods sit at the end of an object.** Runs of tiny methods (0x8–0x30
  getters and setters, often identical to code in many other TUs) come after the object's other
  code. Some of them are called only by the object's first functions: tu_94AA0 (`func_800CDE10` is
  called only by the first function `func_800CC6C0`), tu_8FDA0 (`func_800C868C`..`func_800C87AC` are
  called only by `func_800C79C0`), and tu_4C060 (`func_8004B9CC`..`__12Unk_8004BA10` are called by
  `func_8004B460` and `func_8004B69C`). So a run like this closes an object and never opens one, and
  it ties the object's start to its end.
- **A singleton's Destroy/Get pair ends its object.** Many objects end with
  `Destroy(this, flag)` (clears or deletes through a private `.data` pointer, then `__builtin_delete`)
  and a 2–6-instruction getter or setter on the same pointer: tu_4C060 (`D_80076D20`),
  tu_4D0D0 (`D_80076D40`), tu_4D370 (`D_80076D50`), tu_4E790 (`D_80076D80`), tu_881A0
  (`D_801258C0`), tu_93B60 (`D_801272F0`), tu_93D30 (`D_80127304`), tu_94390 (both halves), tu_96EA0
  (left half, `D_801274C0`) and tu_9C470 (`D_80127670`).
- **Chunk-file loaders live one per object.** These functions use the tu_40D10/tu_43DD0 chunk reader
  and the tu_46B40 value reader (`readInt__13GolFileParser`, `expectToken__13GolFileParserl`, `_._13GolFileParser`).
  tu_4ACE0, tu_4B090, tu_4E9C0, tu_8AF90, tu_8E850 and tu_8F7D0 are pad-delimited TUs that each hold
  exactly one such loader, and tu_8F080 holds one loader plus a 0x8 trailer. That backs the cuts in
  the three two-loader TUs (tu_4ECE0, tu_8AB10, tu_8F360).
- **Each game-state class lives in its own object** (seg2 885D0 family: Init with `*.LDB`/`*.LDF`
  strings, Update, 0x8/0x1C virtuals, a dtor and a ctor that reference an 8-slot vtable). See tu_89A50
  and tu_89D80. This backs the tu_88A80 cut.

---

## main

### src/main/tu_462D0
Purpose: two small classes. Class A has vtable `_vt.12Unk_800048D0`, a ctor `__12Unk_800048D0` that zeroes the
status (+0) and the flag (+4), four type-id virtuals that return 6, and a run of status
setters/getters on +0/+4 (`clearFlag__12Unk_800048D0`..`reset__12Unk_800048D0`). It is the base of tu_4A000's pak
manager. Class B has vtable `_vt.12SaveGameFile`: a ROM stream with a heap buffer (`func_8004582C` open,
`close__12SaveGameFile` close, dtor `_._12SaveGameFile` → `_._7RomFile`), derived from tu_49630's stream base.
- **Cut before `close__12SaveGameFile`, proven.** Verdict `open+` (`_vt.12Unk_800048D0` left, `_vt.12SaveGameFile` right, in
  order). Classes: each vtable holds only its own side. The setter run that ends A works on A's layout
  (status +0, flag +4, vtable +8), while B keeps its vtable at +0x28. No calls cross. Different
  hierarchies: A is the base of tu_4A000's pak manager, B derives from the ROM stream.
- Rejected `func_800456E0` and `_._12Unk_800048D0` (`open`): both inside vtable `_vt.12Unk_800048D0`.
  Rejected `getState__12Unk_800048D0` and `setMode19__12Unk_800048D0` (`open+`): inside A's trailing setter run.

### src/main/tu_465A0
Purpose: a file-opening class (vtable `_vt.14GolStringTable`; `load__14GolStringTablePCc` builds a stream through
`__7RomFile`/`_._7RomFile`) and its stream subclass (vtable `D_800049F0`, dtor `func_80045F18` at
the end).
- Rejected `setHeapId__14GolStringTablel` (`open`): `findIndirect__14GolStringTablePPUs` on the right is the only caller of
  `find__14GolStringTablePUs` on the left. `D_80076630` is shared by `load__14GolStringTablePCc`, `init__14GolStringTable` and
  `setHeapId__14GolStringTablel`. One object.

### src/main/tu_46B40
Purpose: the typed value reader. `readFloat__13GolFileParser`, `readInt__13GolFileParser` and `expectToken__13GolFileParserl` read
fixed-point values (scales 1/4096, 1/32, 1/127) through jump tables. Fan-in is very wide. It has
vtable `_vt.13GolFileParser`, whose dtor `close__13GolFileParser` sits in about 20 derived vtables, plus ".txt" and
sprintf file-name helpers.
- Rejected `getFloat__13GolFileParser`, `getPath__13GolFileParser` and `expectOpenBracket__13GolFileParser` (`open`): all inside the trailing
  class-body run (`getInt__13GolFileParser`..`readToken__13GolFileParserl`). `expectCloseBrace__13GolFileParser`..`readToken__13GolFileParserl` are called only
  by `expectToken__13GolFileParserl`. One object.

### src/main/tu_477C0
Purpose: the controller / Controller Pak / rumble service thread (osContQuery, osPfs*, osMotor*,
message-queue request wrappers), with vtables `_vt.19N64ControllerSystem` and `_vt.16ControllerDevice`.
- Rejected `func_800489D0` and `func_80048A00` (`open`): both are slots of vtable `_vt.16ControllerDevice`, in
  the trailing virtual run. One object.

### src/main/tu_49630
Purpose: three stream classes.
- A, `func_80048A30`..`__7RomFile`: the ROM stream base, read by PI DMA (osPiStartDma,
  osInvalDCache, a message queue). Vtable `_vt.7RomFile`; its methods sit in about 30 derived vtables.
  Ctor `__7RomFile` and dtor `_._7RomFile` are called from many TUs. Private `.data` is
  `D_800768B0`..`D_800768D0`.
- B, `func_80048E80`..`_._12Unk_80005020`: a Controller Pak file stream. Vtable `_vt.12Unk_80005020`, ctor
  `__12Unk_80005020`. It calls tu_477C0's pak requests and derives from tu_462D0's class B.
- C, `func_80049150`..`_._12Unk_800050E8`: a multiple-inheritance class. Vtable `_vt.12Unk_800050C0` plus
  `_vt.12Unk_800050E8`, which overrides tu_4A000's pak-manager vtable. Ctor `__12Unk_800050C0`, dtor
  `_._12Unk_800050C0`.

Cuts:
- **Cut before `func_80048E80`, proven.** Verdict `open+` (`_vt.7RomFile` left, `_vt.12Unk_80005020` right).
  Each vtable holds only its own side's functions; inherited slots don't count. All `.data` belongs
  to A. Backends differ: A uses PI DMA, B uses Controller Pak requests. Derived stream classes live
  in their own objects elsewhere (tu_462D0's class B, tu_465A0).
- **Cut before `func_80049150`, likely.** Verdict `open+` (`_vt.12Unk_80005020` left,
  `_vt.12Unk_800050C0`/`_vt.12Unk_800050E8` right). The classes and vtables are separate and no calls cross. But both
  sides lean on tu_477C0/tu_4A000 pak code, so the semantic evidence is only a change of class.
- Rejected `_._7RomFile` (`open`): it splits A's ctor/dtor from A's vtable methods.
  Rejected `sync__12Unk_80005020` and `rawClose__12Unk_80005020` (`open+`): inside B.
  Rejected `func_80049170` and `func_800491D0` (`open+`): inside C.
  Rejected `func_800493B0` and `_._12Unk_800050E8` (`open`): C's trailing run and its own vtable slot.

### src/main/tu_4A000
Purpose: left, `func_80049400`..`__12Unk_800051A0`, is the Controller Pak manager (vtable
`_vt.12Unk_800051A0`, switch tables on pak status, tu_477C0 requests). Its ctor/dtor
`__12Unk_800051A0`/`_._12Unk_800051A0` call tu_462D0's class A. Right, `prepare__12Unk_800052E0`..`_._12Unk_800052E0`, is
a sorted name table (qsort, toupper, strnicmp) derived from the tu_46B40 reader (vtable `_vt.12Unk_800052E0`,
ctor `__12Unk_800052E0` → `__13GolFileParser`), used by tu_8D9F0.
- **Cut before `prepare__12Unk_800052E0`, proven.** Verdict `open+` (jump tables and `_vt.12Unk_800051A0` left,
  `_vt.12Unk_800052E0` right, in order). The vtables are disjoint. The trailing run
  `func_80049DA0`..`func_80049DB4` ends the left object. No calls cross. Callers differ (tu_49630
  vs tu_8D9F0), and so do the bases (tu_462D0's A vs the tu_46B40 reader).
- Rejected `func_80049DA0` (`open+`): it would open the right object with a class-body run.
  Rejected `isReady__12Unk_800052E0` and `_._12Unk_800052E0` (`open`): the right object's trailing run and virtual.

### src/main/tu_4B220
Purpose: helpers for a 32-entry flag array (count bit31/bit30 flags, clear). All four are used by
tu_932C0.
- Rejected `func_8004A650` (`open`): same struct and same single client. One object.

### src/main/tu_4B2F0
Purpose: the heap allocator. Free-list blocks have packed headers: 25-bit size, flag bits, and a
6-bit heap id at bit 26. The callers are in tu_4B7D0.
- Rejected `func_8004A770` (`open`): it is not a function start (see Outside scope).
  Rejected `init__4Heap` (`open`): same heap struct (+0..+0x14) as the rest, and called by
  `bind__4HeapPUcUlUlUl`. One object.

### src/main/tu_4BF70
Purpose: the global heap instance (static ctor `_GLOBAL_.I.D_800768F0` initialises `D_800768F0`), the
heap stack (`D_80076B00`/`D_80076B40`) and operator new/delete (`__builtin_new`/`__builtin_delete`).
- Rejected `func_8004B390` (`open`): the ctor-list function and new/delete share `D_800768F0`
  (evidence kind d). One object.

### src/main/tu_4C060
Purpose: the sound-system front end. Categories "General", "ui" and "game"; bank data under
"GAMEDATA". It drives tu_4D370 and tu_4C630. Its singleton is `D_80076D20`
(`_._12Unk_8004BA10`/`__12Unk_8004BA10`).
- Rejected `func_8004B5C0`, `func_8004B700`, `_._12Unk_8004B74C` and `func_8004B770` (`open+`) and
  `__12Unk_8004BA10` (`open`). The trailing helpers `func_8004B9CC`..`__12Unk_8004BA10` are called only by
  `func_8004B460` and `func_8004B69C` at the start (evidence kind b), so start and end are one object.

### src/main/tu_4CD90
Purpose: an audio bank-file object. It loads `GAMEDATA\AUDIO\AUDION64` files through tu_D260, and
its methods are called only by tu_4D0D0's wrappers, one caller each.
- Rejected `func_8004C2A0`, `func_8004C2E0`, `func_8004C360` and `__12Unk_8004C4B0` (`open`). One class,
  no sections. The tu_4D0D0 wrappers pair methods across every candidate (`func_8004C618` →
  `func_8004C360` + `__12Unk_8004C4B0`; `func_8004C67C` → `func_8004C2E0` + `_._12Unk_8004C4B0`).

### src/main/tu_4D0D0
Purpose: a singleton wrapper (`D_80076D40`) over tu_4CD90's bank object.
- Rejected `func_8004C530`, `func_8004C590` and `_._12Unk_8004C74C` (`open`): every function forwards to
  tu_4CD90, and `_._12Unk_8004C74C`/`__12Unk_8004C74C` are the trailing singleton pair. One object.

### src/main/tu_4D370
Purpose: the sound player/channel manager singleton (`D_80076D50`) over tu_4C630's voices.
`func_8004C770` destroys and `func_8004D24C` creates the same sub-objects.
- Rejected `func_8004CC90`, `func_8004CDC0` and `func_8004CE60` (`open`): `func_8004CF78` on the right
  is the only caller of `func_8004CAA4` on the left.
  Rejected `func_8004D1C0` (`open`): the destroy (left) and create (right) functions mirror each other
  on one class.
  Rejected `func_8004D350` (`open`): the trailing singleton pair. One object.

### src/main/tu_4DF80
Purpose: a sound-effect id table. It maps an id to an entry (`func_8004D5F0` sets, `func_8004D614`
looks up) with round-robin counter `D_80076D60`; front ends are called from seg3 tu_BFF50. There is
also a small bank-entry class at the end (`func_8004D6B8` ctor, `func_8004D704` dtor).
- Rejected `func_8004D560` and `func_8004D5F0` (`open`): `func_8004D614` (right) is called only by
  `func_8004D380`..`func_8004D4C8` (left) and uses the struct that `func_8004D5DC`/`func_8004D5F0`
  build.
  Rejected `func_8004D6B0` (`open`): it is not a function start (see Outside scope).
  Rejected `func_8004D7A0` (`open`): a 0x1C tail. A boundary before `func_8004D6B8` would be
  plausible, but that start is misaligned (`no`). One object.

### src/main/tu_4E790
Purpose: a named sound-bank list singleton (`D_80076D80`) with linked-list lookup by name.
- Rejected `func_8004DC00` (`open`): it is a twin of `func_8004DBAC` (same list walk, argument in
  `$a1` instead of `$a2`).
  Rejected `func_8004DDA0` (`open`): the trailing singleton pair. One object.

### src/main/tu_4ECE0
Purpose: two audio chunk-file loaders. `func_8004E0E0` loads "SMB" into tu_4D0D0's singleton
`D_80076D40`; it is called from tu_4CD90. `func_8004E250` loads "SRB" plus `GAMEDATA\AUDIO`,
"SCREAM" and "METALBIG" into tu_4E790's singleton `D_80076D80` and tu_4DF80; it is called from
tu_4E3C0.
- **Cut before `func_8004E250`, proven.** Verdict `open+` ("SMB" left, "SRB".. right). The two sides
  feed different consumers and are reached from different callers. One loader per object is the norm
  (see Patterns; tu_4E9C0 next door holds a single loader). The functions are not copies of each other.

## seg2

### src/seg2/tu_881A0
Purpose: the user database. `func_800BFE5C` loads "GameData\paperboy.udb"; the singleton is
`D_801258C0`. All five functions are called from tu_88330.
- Rejected `func_800BFE30` (`open`): same class, same caller.
  Rejected `_._12Unk_800BFF2C` (`open`): the trailing singleton pair. One object.

### src/seg2/tu_88A80
Purpose: two game-state classes. The cinema/movie state has vtable `_vt.12Unk_800B1C40` ("MOVIES",
`PBOY.CDB`, `CINEMA.LDB`, the "FTONE".."GAMEEND" sequence) and private `.data`
`D_801258E0`/`D_801258E4`. The main-level state has vtable `_vt.12Unk_800B1CB0` (`MT.LDB`, "LV1", "BG"); pal
adds a virtual, `func_pal_800C1794`, at its end.
- **Cut before `func_800C1120`, proven.** Verdict `open+` (strings, then `_vt.12Unk_800B1C40` left;
  `D_800B1C90` and `_vt.12Unk_800B1CB0` right). Each vtable holds only its own side. The left's private
  `.data` is used only on the left (`func_800C1110` is the last user). No calls cross. Each state
  class is its own object in tu_89A50 and tu_89D80.
- Rejected `func_800C1590` (`open+`): inside the `_vt.12Unk_800B1CB0` class.

### src/seg2/tu_89A50
Purpose: the pregame state ("UI", `PREGAME.LDB`, "NEIG"), vtable `_vt.12Unk_800B1D20`.
- Rejected `func_800C1840` and `_._12Unk_800B1D20` (`open+`): both are slots of `_vt.12Unk_800B1D20`. One object.

### src/seg2/tu_89D80
Purpose: the front-end UI state (`UI.LDB`, "LIC0", "TOP", "GMWM", "CRED"), vtable `_vt.12Unk_800B1DD0`.
- Rejected `func_800C1D30` (`open+`): a slot of `_vt.12Unk_800B1DD0`. One object.

### src/seg2/tu_8AB10
Purpose: two chunk-file loaders. `func_800C2730` loads "BBB" and is called from tu_90C10.
`func_800C28A0` loads ".DMB" into tu_93480's container (`D_801272E0`) and is called from tu_86D20.
- **Cut before `func_800C28A0`, proven.** Verdict `open+` ("BBB" left, ".DMB" right). Consumers and
  callers differ, and loaders are one per object (see Patterns).

### src/seg2/tu_8BA90
Purpose: a chunk-data parser on the tu_46B40 reader (large switch tables). The entry point is
`func_800C4D2C`, called from tu_94AA0, tu_96EA0 and tu_98090; `func_800C45C0` dispatches to the
section parsers.
- Rejected `func_800C3E30` and `func_800C45C0` (`open+`): `func_800C36B0`..`func_800C43F4` are called
  only by `func_800C45C0` (evidence kind b).
  Rejected `func_800C5200` (`open`): it shares `D_80127970` with `func_800C4C14`/`func_800C4D2C` and
  uses the same reader calls. One object.

### src/seg2/tu_8F080
Purpose: the "ODB" chunk loader.
- Rejected `func_800C6F70` (`open`): a 0x8 trailer. One object.

### src/seg2/tu_8F360
Purpose: two chunk loaders. `func_800C6F80` is called from, and fills, seg3 tu_DB5B0.
`func_800C7180` is called from, and fills, seg3 tu_BD9A0.
- **Cut before `func_800C7180`, likely.** Verdict `open`: only the left function has `.rodata` (a jump
  table), so sections say nothing. The two loaders serve different consumers, and this TU sits between
  the single-loader objects tu_8F080 and tu_8F7D0.

### src/seg2/tu_8FDA0
Purpose: track-object construction. `func_800C79C0`/`func_800C7DD0` dispatch to tu_90C10's creators.
There are also vector/sqrt helpers used by seg3 objects.
- Rejected `func_800C7DD0`, `func_800C8040`, `func_800C8270`, `func_800C8390`, `func_800C8420`,
  `func_800C86B0`, `func_800C86E0` and `func_800C8700` (`open`). `func_800C79C0` (first) is the only
  caller of the trailing helpers `func_800C868C`..`func_800C87AC`, so the whole span is one object.

### src/seg2/tu_90C10
Purpose: the track loader ("TrackObj", `GAMEDATA\TRACKS\*.WDF`) and the per-type track-object
creators.
- Rejected `func_800CAB50` and `func_800CAB70` (`open`): the trailing class-body run. One object.

### src/seg2/tu_92F70
Purpose: left, `_._12Unk_800B4700`/`func_800CABB4`, is the dtor/ctor of a class with vtable `_vt.12Unk_800B4700`.
Its virtuals are in seg3 tu_EA5D0 and its callers in tu_BFF50. Right,
`func_800CABF0`..`__12Unk_800B47B0`, is a six-string record class (vtable `D_800B47B0` at +0x44; six
string setters, a free function, dtor `_._12Unk_800B47B0`, ctor `__12Unk_800B47B0`), used by tu_8BA90,
tu_94AA0, tu_96EA0 and tu_98090.
- **Cut before `func_800CABF0`, proven.** Verdict `open+` (`_vt.12Unk_800B4700` left, `D_800B47B0` right).
  The classes and vtables are separate (each ctor/dtor stores only its own). No calls cross, and the
  caller sets are disjoint (seg3 vs seg2).
- Rejected `func_800CAC90` and `func_800CADC0` (`open+`): inside the string record class.
  `func_800CABF0`, `_._12Unk_800B47B0` and `__12Unk_800B47B0` share one caller set.

### src/seg2/tu_932C0
Purpose: a settings/map object. It has a flag set at +0xB8 (tu_4B220 helpers) and five "NONE" name
slots ("Map: On"). Ctor is `__12Unk_800CAFA0`, then come the bit set/test accessors.
- Rejected `__12Unk_800CAFA0` (`open`): it builds the +0xB8 flag set that `func_800CAEE0`..`func_800CAF48`
  read.
  Rejected `func_800CB040` and `func_800CB080` (`open`): the trailing class-body accessors. One object.

### src/seg2/tu_93480
Purpose: the DMB scene-data container (singleton `D_801272E0`), filled by tu_8AB10's ".DMB" loader.
- Rejected `func_800CB2A0`, `func_800CB380` and `func_800CB400` (`open`): `func_800CB434` and
  `func_800CB43C` are called from both sides (`func_800CB0A0` and `func_800CB1AC` on the left;
  `func_800CB5CC` and `func_800CB6A0` on the right).
  Rejected `func_800CB360` and `func_800CB690` (`open`): not function starts (see Outside scope).
  Rejected `func_800CB6A0` (`open`): it calls `func_800CB434`.
  Rejected `func_800CB710` (`open`): the trailing run. One object.

### src/seg2/tu_93B60
Purpose: GameData path/string helpers (base path `D_80076404`) and singleton `D_801272F0`.
- Rejected `__12Unk_800CB930` (`open`): the trailing singleton pair. One object.

### src/seg2/tu_93D30
Purpose: an event/handler registry singleton (`D_80127304`). It has two arrays of 12-byte linked
nodes (+4, +0xC). `func_800CB950` dispatches through them and `func_800CBDB8` frees them.
- Rejected `func_800CBD00` and `func_800CBEB0` (`open`). They use the same struct as
  `func_800CB950`/`func_800CBC8C`/`func_800CBDB8`. `D_80127300` (used by `func_800CBD7C`) and
  `D_80127304` (the tail pair) share one 0x10 `.data` block, so they are one object.

### src/seg2/tu_94390
Purpose: left, `func_800CBFB0`..`func_800CC5A0`, is a string class (vec_new, memcpy) plus a
string-table singleton (`D_80127310`/`D_80127314`, 200 entries; `func_800CC3B8` is used everywhere).
Right, `func_800CC600`..`func_800CC6AC`, is another singleton (`D_80127320`) holding a 3-slot array at
+0x3C.
- **Cut before `func_800CC600`, proven.** Verdict `open+` (`D_800B47F0` and the
  `D_80127310` `.data` block left, the `D_80127320` block right). Private `.data` is disjoint, and
  `D_80127320` starts a new 0x10 block although `D_80127314` needs only 4 bytes. Each side ends in its
  own singleton pair (`_._12Unk_800CC5A0`/`func_800CC5A0` and `_._12Unk_800CC6AC`/`func_800CC6AC`). No calls
  cross.
- Rejected `func_800CC420` (`open`): it calls `func_800CC358`, a left-only helper also called by
  `func_800CC3B8`.
  Rejected `func_800CC440` and `_._12Unk_800CC5A0` (`open`): inside the string class and its table; no
  positive evidence.
  Rejected `_._12Unk_800CC6AC` (`open+`): it would split the right singleton's dtor/ctor from its methods.

### src/seg2/tu_94AA0
Purpose: the level loader (`levels\`, `*.LDB`/`*.LDF`) and level state. It holds seg2's only
static-ctor entry, `func_800CD398`.
- Rejected `func_800CDBF0`, `func_800CDC60`, `func_800CDCE0`, `func_800CDD10`, `func_800CDD40`,
  `func_800CDDB0`, `func_800CDE10`, `func_800CDE30` and `__12Unk_800CDEF0` (`open`). All are in the
  trailing run, whose members `func_800CDE10`, `func_800CDE24`, `_._12Unk_800CDEF0` and `__12Unk_800CDEF0`
  are called only from `func_800CC6C0`, `func_800CCAAC`, `func_800CC924` and `func_800CDA70`. One
  object.

### src/seg2/tu_96380
Purpose: a named-object registry (": Duplicate name encountered") and the base class with vtable
`_vt.12Unk_800B48A8` (`func_800CE26C`/`func_800CE2A4` sit in five derived vtables).
- Rejected `func_800CE3B0` (`open`): an unreferenced tail. One object.

### src/seg2/tu_96EA0
Purpose: left, `func_800CEAC0`..`func_800CEC40`, is a subclass of tu_92F70's string record (vtable
`_vt.12Unk_800B4960`; `_._12Unk_800B4960`/`func_800CEBB4` wrap `_._12Unk_800B47B0`/`__12Unk_800B47B0`) with singleton
`D_801274C0`, used by tu_8A720. Right, `func_800CEC50`..`__12Unk_800CFC7C`, is level runtime: an
osGetTime timer, and object passes over tu_94AA0's level data `D_80127330`.
- **Cut before `func_800CEC50`, proven.** Verdict `open+` (`_vt.12Unk_800B4960` and the `D_801274C0` `.data`
  block left; `D_800B4980`.. and `D_801274D0`.. right). Private `.data` is disjoint. The left ends
  with its singleton getter `func_800CEC40`. The right's helpers (`func_800CF9CC`,
  `func_800CF5B8`..`func_800CF9E8`) are called only from the right. No calls cross.
- Rejected `func_800CEC40` (`open+`): it is the left singleton's getter on `D_801274C0`.

### src/seg2/tu_984C0
Purpose: the game-object base class. Its 78-slot vtable `_vt.12Unk_800B4B20` (mostly trivial default
virtuals) is inherited by tu_98F50 and tu_9BBD0. Ctor/dtor are `__12Unk_800B4B20`/`_._12Unk_800B4B20`.
There are also cos/sin orientation helpers.
- Rejected `func_800D0340` (`open+`): sections agree with a cut, but the semantics are silent.
  `func_800D00E0` and `func_800D0430` are both used by tu_98F50, next to the base vtable. Weak
  alternative only.
  Rejected `func_800D0B30` (`open+`) and `func_800D0B60` (`open`): inside the trailing default-virtual
  run. One object.

### src/seg2/tu_98F50
Purpose: a large derived game-object class (vtable `_vt.12Unk_800B4F90`) with update and physics
(`func_800D11D0` is 0xC18 bytes; sqrtf, cosf).
- Rejected `func_800D37B0` (`open`): inside the trailing class-body run. One object.

### src/seg2/tu_9C470
Purpose: a sin-driven update (`func_800D4090`, 14 float constants) and a singleton (`D_80127670`)
wrapping tu_984C0 base methods. Both are called from tu_86D20.
- Rejected `func_800D4450` and `func_800D4500` (`open`): same callers on both sides, no section
  evidence. One object.

---

## cuts
```
src/main/tu_462D0	close__12SaveGameFile	proven	open+; vtable _vt.12Unk_800048D0 class (status setters run ends it) vs ROM-stream subclass _vt.12SaveGameFile
src/main/tu_49630	func_80048E80	proven	open+; PI-DMA stream base (vtable _vt.7RomFile, all .data) vs Controller Pak stream _vt.12Unk_80005020
src/main/tu_49630	func_80049150	likely	open+; separate class _vt.12Unk_800050C0/_vt.12Unk_800050E8 (MI over tu_4A000 pak manager), no cross calls
src/main/tu_4A000	prepare__12Unk_800052E0	proven	open+; pak manager _vt.12Unk_800051A0 + trailing run vs sorted name table _vt.12Unk_800052E0 (reader subclass)
src/main/tu_4ECE0	func_8004E250	proven	open+; SMB loader vs SRB loader, different consumers; loaders are one per object
src/seg2/tu_88A80	func_800C1120	proven	open+; cinema state _vt.12Unk_800B1C40 (+private .data) vs main-level state _vt.12Unk_800B1CB0; one state class per object
src/seg2/tu_8AB10	func_800C28A0	proven	open+; BBB loader vs .DMB loader (tu_93480 consumer); loaders are one per object
src/seg2/tu_8F360	func_800C7180	likely	open; loader for tu_DB5B0 vs loader for tu_BD9A0; loaders are one per object
src/seg2/tu_92F70	func_800CABF0	proven	open+; ctor/dtor of class _vt.12Unk_800B4700 (seg3 methods) vs six-string record class D_800B47B0
src/seg2/tu_94390	func_800CC600	proven	open+; string class + table singleton D_80127310 vs singleton D_80127320, disjoint .data blocks
src/seg2/tu_96EA0	func_800CEC50	proven	open+; string-record subclass _vt.12Unk_800B4960 + singleton D_801274C0 vs level runtime (D_801274D0..)
```

## purpose
```
src/main/tu_462D0	two classes: status base (vtable _vt.12Unk_800048D0) and buffered ROM-stream subclass (_vt.12SaveGameFile)
src/main/tu_465A0	file-opening class (vtable _vt.14GolStringTable) with a stream subclass (D_800049F0)
src/main/tu_46B40	typed value reader (fixed-point reads, jump tables; vtable _vt.13GolFileParser) and .txt name helpers
src/main/tu_477C0	controller / Controller Pak / rumble service thread with message-queue request wrappers
src/main/tu_49630	PI-DMA ROM stream base (_vt.7RomFile), Controller Pak stream (_vt.12Unk_80005020), MI pak class (_vt.12Unk_800050C0)
src/main/tu_4A000	Controller Pak manager (_vt.12Unk_800051A0) and sorted name table on the reader (_vt.12Unk_800052E0)
src/main/tu_4B220	32-entry flag array helpers for tu_932C0
src/main/tu_4B2F0	heap allocator (free-list blocks with packed size/flag/id headers)
src/main/tu_4BF70	global heap instance (static ctor), heap stack, operator new/delete
src/main/tu_4C060	sound-system front end (categories General/ui/game), singleton D_80076D20
src/main/tu_4CD90	audio bank-file object (GAMEDATA\AUDIO\AUDION64), used only via tu_4D0D0
src/main/tu_4D0D0	singleton wrapper (D_80076D40) over tu_4CD90's bank object
src/main/tu_4D370	sound player/channel manager singleton (D_80076D50) over tu_4C630
src/main/tu_4DF80	sound-effect id table (id lookup, round-robin counter) and small bank-entry class
src/main/tu_4E790	named sound-bank list singleton (D_80076D80), lookup by name
src/main/tu_4ECE0	SMB and SRB audio chunk-file loaders
src/seg2/tu_881A0	user database singleton (GameData\paperboy.udb)
src/seg2/tu_88A80	cinema/movie game state (_vt.12Unk_800B1C40) and main-level game state (_vt.12Unk_800B1CB0)
src/seg2/tu_89A50	pregame game state (PREGAME.LDB), vtable _vt.12Unk_800B1D20
src/seg2/tu_89D80	front-end UI game state (UI.LDB, LIC0/TOP/GMWM/CRED), vtable _vt.12Unk_800B1DD0
src/seg2/tu_8AB10	BBB and .DMB chunk-file loaders
src/seg2/tu_8BA90	reader-driven chunk-data parser (switch tables), entry func_800C4D2C
src/seg2/tu_8F080	ODB chunk-file loader
src/seg2/tu_8F360	two chunk loaders for seg3 tu_DB5B0 and tu_BD9A0
src/seg2/tu_8FDA0	track-object construction dispatch and vector/sqrt helpers
src/seg2/tu_90C10	track loader (TrackObj, GAMEDATA\TRACKS\*.WDF) and track-object creators
src/seg2/tu_92F70	ctor/dtor of class _vt.12Unk_800B4700 (methods in seg3 tu_EA5D0) and six-string record class D_800B47B0
src/seg2/tu_932C0	settings/map object with flag set (+0xB8) and bit accessors
src/seg2/tu_93480	DMB scene-data container singleton (D_801272E0)
src/seg2/tu_93B60	GameData path/string helpers, singleton D_801272F0
src/seg2/tu_93D30	event/handler registry singleton (D_80127304)
src/seg2/tu_94390	string class + string-table singleton, and a second singleton (D_80127320)
src/seg2/tu_94AA0	level loader (levels\*.LDB/.LDF) and level state; seg2 static ctor
src/seg2/tu_96380	named-object registry (duplicate-name check) and base class _vt.12Unk_800B48A8
src/seg2/tu_96EA0	string-record subclass singleton (_vt.12Unk_800B4960) and level runtime (timer, object passes)
src/seg2/tu_984C0	game-object base class (78-slot vtable _vt.12Unk_800B4B20) and trig helpers
src/seg2/tu_98F50	derived game-object class (vtable _vt.12Unk_800B4F90), update/physics
src/seg2/tu_9C470	sin-driven update and singleton wrapper (D_80127670) over tu_984C0 methods
```

## Outside scope

**Function starts that are branch targets inside the preceding function.** GCC places code after an
early `jr $ra`, and spimdisasm split there. GCC 2.8 has no sibling calls, so a `b*`/`j` to a
`func_` label is always internal. Each of these labels should be merged into the function named
after "in":
- main: `func_80045CB0` and `func_80045CD8` (in `getEntry__14GolStringTableUs`); `func_800466C8` (in
  `getExtension__13GolFileParser`); `func_800483A8`, `func_800483B4` and `func_800483BC` (in `func_8004836C`);
  `func_80048680` and `func_80048694` (in `getButtonState__16ControllerDevicel`); `func_80048D40` (in `seek__7RomFileUl`);
  `func_8004A770` (in `alloc__4HeapUl`); `func_8004AA4C` (in `free__4HeapPv`); `func_8004D6B0` (in
  `func_8004D614`).
- seg2: `func_800CB360` (in `func_800CB344`); `func_800CB690` (in `func_800CB664`);
  `func_800CD744` (in `func_800CD720`); `func_800CD9A0` and `func_800CD9B8` (in `func_800CD970`);
  `func_800CD9E4`, `func_800CD9F8` and `func_800CDA0C` (in `func_800CD9C8`; `func_800CD9E4` reads
  `$v1` set there); `func_800CDA2C` (in `func_800CDA14`); `func_800CF8D4` (in `func_800CF8A8`);
  `func_800D330C` (in `func_800D32F0`).

Four `open` candidates in this batch (`func_8004A770`, `func_8004D6B0`, `func_800CB360`,
`func_800CB690`) are such labels. The scan should drop them once the starts are fixed.

**Vtable labels with trailing pad junk.** `D_800B47B0` (tu_92F70) ends with
`0x00000000, 0x4D61703A` ("Map:", stale string text), and `_vt.12Unk_800B4960` (tu_96EA0) ends with
`0x800BDE38, 0x800BDE38`. Both vtables are 0x18 bytes plus 8 pad bytes. tu_evidence counts no
function there, but an `absorb` or size for these vtables should stop at +0x18.

**Possible boundary at a misaligned start (no action).** In tu_4DF80, `func_8004D6B8`..`func_8004D7A0`
look like a separate small class, but `func_8004D6B8` is misaligned (`no`), so no cut is possible.
