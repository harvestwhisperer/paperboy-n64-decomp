# TU review, batch 2 (main 0x23450-0x462CC)

Worker 2 of 6. 27 TUs, all reviewed with the sheets plus the asm of every function that a
decision depended on. Read-only; nothing but this file was written.

## Patterns used in this batch

- **Inline tail.** Almost every pad-bounded TU ends in a run of uncalled, tiny accessors
  (getters, setters, flag tests). Many have identical code in other TUs, and inline virtuals
  referenced only by the TU's own vtable sit in the same run. This fits g++ 2.x writing a
  class's deferred inline member functions at the end of the object that holds its key method.
  So a run of such accessors **followed by ordinary code** marks an object end (kind f). Uncalled
  functions alone prove nothing: tu_41770 and the first object in tu_43DD0 have uncalled
  non-inline methods in the middle of one object. I counted only runs of trivial accessors, or
  accessors with copies elsewhere.
- **Per-object copies of the 21-entry vtable.** `_._12Unk_80001BF8`, `_._12Unk_80002320` and
  `_._12Unk_800400C0` (19 identical copies) each come with their own copy of the same vtable
  (`_vt.12Unk_80001BF8`, `_vt.12Unk_80002320`, `D_80004264`; base methods in tu_40CC0, tu_43DD0, tu_46B40,
  tu_49630). The 16-entry family (`func_8003DCA4`, `func_8003E924`, `func_8003FB6C`, 7 copies;
  `D_80003DB0`, `D_80003FA0`, `D_80004168`) works the same way. Each copy is the first function
  of its object's inline tail, so each copy means one object.
- **One-word class statics in 16-byte .data slots.** Many objects have a single `.data` word
  (`0xFFFFFFFF` or a pointer, used only at offset 0), padded to 0x10. Its setter is a 0xC-byte
  function called from `tu_7FE0` (the init code that sets each class's heap). Two such slots in
  one TU mean two objects (tu_27D10).
- **Junk in .rodata pads**: `0xFFFFFFFF` words at `80003798` (tu_3A950), and a stale copy of
  `func_800303E8` at `80003C7C` (tu_3D370). These prove an object boundary in .rodata.

## Per TU

### src/main/tu_23450 (2 objects)
- Object 1 holds class A: vtable `_vt.12GolModelBase`, a derived copy `_vt.12Unk_80002C58` in tu_2F750, the
  constructor `__12GolModelBase`, and the `.gdb` string. It also has a copy of the 21-entry vtable
  `_vt.12Unk_80001BF8` with `_._12Unk_80001BF8`, then an inline tail `func_80023B84`-`func_80023E24` of
  getters and setters, with copies in 5-9 other TUs.
- Object 2 holds class B: vtable `_vt.14GolModelEntity` (copies in tu_1F7F0 and tu_E5930), the
  constructor `__14GolModelEntity`, 16.16 fixed-point accessors (`65.536`, `1/65536`), and an inline
  tail from `func_800247DC`.
- **Cut at `func_80023E30` (proven):** verdict `open+`. Class A's .rodata ends at
  `D_80001D3C` (used by A's constructor). Class B's .rodata starts at `_vt.14GolModelEntity`, aligned.
  A's inline tail comes right before. Every vtable entry of A lies before the cut and every
  entry of B after it.
- Rejected: `func_80023BA0`, `func_80023BB0`, `func_80023C00` and `func_80023D00` are inside A's
  tail. `func_80023E60` belongs to the `func_80023E30` body (see Outside scope).
  `func_80024A50` and `func_80024A70` are inside B's tail.

### src/main/tu_25B30 (1 object)
- One large class: vtable `_vt.15GolRenderDevice` with 70 entries. It is the base of the vtables in
  tu_318E0, tu_3A950 and tu_EDB10. The TU also has helper triplets called from seg2
  (`func_800264FC`..`func_8002682C`) and a long tail.
- Rejected: `func_80025050` is in the same vtable as `func_80024F30`'s class.
  `func_80026990`, `func_800269D0`, `func_80026A40`, `func_80026AD0`, `func_80026B00` and
  `func_80026B30` are inside the tail.

### src/main/tu_27B10 (1 object)
- A small class with vtable `_vt.18GolPalettedTexture` (derived from tu_16970), its static `D_80070B50` and
  that static's setter `func_80026F10`.
- Rejected: `func_800270F0` is an inline virtual in the same vtable.

### src/main/tu_27D10 (3 objects)
- Object C: vtable `_vt.10GolTgaFile`, the `.tga` string, and the static `D_80070B60`, which holds a
  pointer to `.tga`. Functions `func_80027110`-`_._10GolTgaFile`.
- Object D: vtable `_vt.18GdbModelIndexArray`, static `D_80070B70`, setter `func_800284D8`, constructor
  `__18GdbModelIndexArray` (called from tu_23450), and an inline tail `func_8002863C`-`func_80028680`
  (accessors on D's field 0x8; `func_8002863C` has 19 copies).
- Object E: vtable `_vt.12Unk_800023D0`, the `.tdb` string, static `D_80070B80` and setter
  `func_80028CE8`. It has its own copy of the 21-entry vtable (`_vt.12Unk_80002320`, `_._12Unk_80002320`)
  and a tail.
- **Cut at `func_80028380` (proven):** verdict `open+`. D's .rodata starts at `D_800022C0` and
  C's ends at `800022C0`. C and D each have a one-word static in its own 16-byte slot. The vtable
  entries do not cross the cut, and D does not call C.
- **Cut at `func_80028690` (proven):** verdict `open+`. D's inline tail comes right before.
  E's .rodata starts at `D_800022F0`, aligned, and E's static has its own slot. E's helper
  `func_80028A38` is called only from E.
- Rejected: `func_80028680` is the last function of D's tail. `func_80028F30` and
  `func_80028F70` are inside E's tail.

### src/main/tu_29B80 (2 objects, maybe 3)
- Object F: `func_80028F80`, constructor `__10GolTexture` (vtable `_vt.10GolTexture`, flags at
  0x34/0x36), an inline tail of flag getters `func_80029194`-`func_800292A8`, and the inline
  virtual `_._10GolTexture`.
- Then two frustum tests, `func_800292D0` and `func_80029480`. They check a point or box
  against 6 planes at +0x6C..+0xCC and have no section data. Callers pass `obj+0x30`.
- Then class G: vtable `_vt.14GdbVertexArray`, with derived classes in tu_2EEA0, tu_3A0B0, tu_3B130 and
  tu_3B720. It loads a counted Vec3 array from a stream (`func_80029520`), has a heap static
  `D_80070B90` set by `func_80029654`, constructor `__14GdbVertexArray`, and a tail.
- **Cut at `func_800292D0` (proven):** verdict `open+`. F's .rodata (`D_80002430` and its
  vtable) ends at `800024C0`, and G's starts at `D_800024C0`. F's inline tail comes right
  before. The new side does not use F.
- Alternative, weak (not proposed): a cut at `func_80029520` would separate the frustum pair
  from G. The subjects differ, but the pair has no sections, so the cut could not be checked.
- Rejected: `func_800291B0`, `func_80029200`, `func_80029260` and `func_80029290` are inside F's
  tail. `func_80029890` is inside G's tail.

### src/main/tu_2A500 (1 object)
- A display/VI class: vtable `_vt.12Unk_800025D0` (derived from tu_11570). It calls `osViBlack`,
  `osViSetMode`, `osViSetSpecialFeatures` and the scheduler.
- Rejected: `func_80029D00` is inside the tail.

### src/main/tu_2B9C0 (1 object)
- One class: all 19 entries of vtable `_vt.12GolTransform` are here. It calls tu_E2C0, and
  `__12GolTransform` (called from tu_2A930 and tu_38440) is the constructor.
- Rejected: `func_8002AF90`, `func_8002B010` and `func_8002B0A0` are methods of the same vtable.
  `func_8002BA90` is inside the tail.

### src/main/tu_2C6A0 (1 object)
- A display-list buffer: fields capacity 0xC, count 0x10, Gfx* 0x14. It writes `G_GEOMETRYMODE`
  (0xD9), `G_RDPFULLSYNC`/`G_ENDDL` (0xE9/0xDF) and `G_DL` (0xDE), calls
  `osWritebackDCache`, and has a heap static `D_80072BB0`.
- Rejected: `close__12Unk_8002BD80l` and `__12Unk_8002BD80` operate on the same struct fields.

### src/main/tu_2F750 (1 object)
- Draw routines called from tu_318E0, using the tu_2C6A0 buffer, plus a derived vtable
  `_vt.12Unk_80002C58` of tu_23450's class A.
- Rejected: `func_8002EE10` shares the static-looking helper `func_800301C4` with the functions
  on both sides (kind b).

### src/main/tu_313F0 (1 object)
- One class: vtable `_vt.12Unk_80002CF8`, constructor `_._12Unk_80002CF8`, static `D_80072C10`, and a tail.
- Rejected: `func_800308D0` is in the same vtable. `func_80030CC0` is inside the tail.

### src/main/tu_38440 (2 objects)
- Object H: two functions called from tu_318E0, then class H (vtable `_vt.12Unk_80003140`, static
  `D_80072C70`, constructor `__12Unk_80003140`), then an inline copy `func_80037FC4` (11 copies).
- Object 2: `func_80037FD0`, an entry of vtable `_vt.12Unk_800031C0`. That vtable sits in tu_39890's
  .rodata and its other entries are in tu_EA5D0 and tu_ED560. The object has private buffers
  `D_80072C80`, `D_80072E80`, `D_80073280` and `D_80073880`, plus `func_8003816C`,
  `func_800383C0` (a large draw routine using tu_2C6A0 and tu_ED560) and a tail.
- **Cut at `func_80037FD0` (proven):** verdict `open+`. The .rodata (`D_800031B0`) and the
  .data (`D_80072C80`) both start 0x10-aligned. The private .data clusters are separate,
  H's vtable entries are all before the cut, and the inline copy comes right before.

### src/main/tu_39890 (1 object)
- An object factory: vtable `_vt.12Unk_80003278` with 28 entries, each calling the constructor of a
  class in another TU, and a heap static `D_80074080`. It also holds the vtable copy
  `D_80003360` (`func_8003947C`; base in tu_109C0).
- Rejected: `func_80039420` is in the same vtable as its neighbours.

### src/main/tu_3A0B0 (2 objects)
- Object I: vtable `_vt.12Unk_80003460` (a G/N-derived class), constructor `__12Unk_80003460` (called
  from tu_2F750), and the inline virtual `_._12Unk_80003460` (3 copies).
- Object J: vtable `_vt.12Unk_800034F8` (derived from tu_27D10's class E), static `D_80074090`, setter
  `func_80039A94`, constructor `__12Unk_800034F8`.
- **Cut at `func_80039A20` (proven):** verdict `open+`. J's .rodata starts at `D_800034F0`,
  aligned. J has its own static and I has none. No vtable crosses the cut, and I's inline
  virtual comes right before.

### src/main/tu_3A950 (2 objects)
- Object K: vtable `_vt.12Unk_80003560`, 70 entries, derived from tu_25B30. Constructor
  `__12Unk_80003560` (called by the tu_39890 factory).
- Object L: vtable `_vt.12Unk_800037A8`, derived from tu_29B80's class F. Static `D_800740A0`, setter
  `func_8003A340`, and a tail.
- **Cut at `func_8003A340` (proven):** verdict `open+`. Junk `FFFFFFFF FFFFFFFF` at
  `80003798`-`8000379F` pads K's vtable out to L's .rodata at `D_800037A0`. L's static has its
  own slot, and no vtable crosses the cut.
- Rejected: the `open` candidates `func_80039D60`..`_._12Unk_80003560` are all entries of K's
  vtable. `func_8003A520` is inside L's tail.

### src/main/tu_3B720 (2 objects)
- Object M: vtable `_vt.12Unk_800038F0`, whose base is in tu_2EEA0. Constructor `__12Unk_800038F0` (called
  from tu_2F750), then M's inline destructor `_._12Unk_800038F0` (3 copies).
- Object N: base class N, vtable `_vt.12Unk_80003978` (derived from tu_29B80's class G). Methods
  `func_8003AFA0` and `func_8003B144` are inherited by M, I and tu_2EEA0/tu_3B130. Setter
  `func_8003B1B4` for `D_800740B0`, destructor `_._12Unk_80003978`, constructor `__12Unk_80003978`,
  and a tail.
- **Cut at `func_8003AFA0` (proven):** verdict `open+`. M's .rodata ends at `80003970` and
  N's starts at `D_80003970`, aligned. M's inline destructor comes right before. Every entry
  of N's vtable is after the cut. M's vtable lists `func_8003AFA0` and `func_8003B144` only
  because it inherits them.
- Rejected: `__12Unk_800038F0` is M's constructor, which stores M's vtable. `func_8003B2A0` is
  inside the tail.

### src/main/tu_3C030 (1 object)
- One class: vtable `_vt.12Unk_80003AD8`, 22 entries, all here. It loads `.tdf` and `.mdf` files, and
  its constructor `__12Unk_80003AD8` is called by the factory.
- Rejected: every `open+` candidate (`func_8003C360`, `func_8003C590`, `func_8003C5B0`,
  `func_8003C5D0`, `func_8003C600`, `func_8003C620`) is in the same vtable.

### src/main/tu_3D370 (2 objects)
- Object 1: child-list add/remove (`func_8003C770`, `func_8003C7D0`, `func_8003C804`,
  `func_8003C870`) and class Q (vtable `_vt.12Unk_80003BF8` at +0x14, flags at 0x0, floats at 0xC and
  0x10, constructor `__12Unk_80003BF8`), plus P's destructor `_._12Unk_80003BA0` (vtable `_vt.12Unk_80003BA0`).
  Then Q's inline accessors `func_8003C970`-`func_8003C9D8`, which match Q's fields.
- Object 2: class R (vtable `_vt.15MusicGroupState`, flags at 0x0 and vtable at 0x4), with destructor
  `_._15MusicGroupState`, constructor `__15MusicGroupState` and getter `func_8003CA28`.
- **Cut at `_._15MusicGroupState` (proven):** verdict `open+`. A junk word (`0x800303E8`, a stale
  function pointer) at `80003C7C` pads Q's .rodata to R's `_vt.15MusicGroupState`. Q's inline tail comes
  right before.
- Rejected: `func_8003C7D0` is a base method that sits in three vtables. `func_8003C870`,
  `func_8003C970`, `func_8003C990`, `func_8003C9A0` and `func_8003C9D0` are inside the tail.

### src/main/tu_3D640 (2 objects, maybe 3)
- Object S: geometry code using `sqrtf` (`func_8003CA40`, `func_8003CC08`), vtable
  `_vt.12Unk_80003CE8`, and an inline tail `func_8003D12C`-`func_8003D238`.
- Object 2: the music system. `func_8003D240` uses `genmidi.ptr` and `genmidi.wbk` and calls
  `osCreateThread`, message queues and the libmus player; class T's vtable is `_vt.12Unk_80003E38`,
  derived from tu_9E10. Then class U: the `.mbk` string, vtable `_vt.12Unk_80003EC0`, heap static
  `D_80074120`.
- **Cut at `func_8003D240` (proven):** verdict `open+`. S's inline tail comes right before.
  The subsystem changes from sqrtf geometry to libmus, threads and genmidi banks, and no vtable
  crosses the cut.
- Not proposed (verdict `ro-no`): `func_8003DCE0` may be the T/U boundary. T has its own
  16-entry vtable copy `D_80003DB0` and inline copy `func_8003DCA4`, followed by accessors
  `func_8003DCC0`-`func_8003DCD8`; U has its own copy `D_80003F00`/`func_8003E22C`. See
  Outside scope.
- Rejected: the `open+` starts `func_8003D150`, `func_8003D1E0`, `func_8003D200`..
  `func_8003D230` are inside S's tail. `setOwner__12Unk_80003EC0P12Unk_80003E38` and `getNext__12Unk_80003EC0` are inside the last
  tail.

### src/main/tu_3EE50 (1 object)
- A libmus-based sound class: `.bin` string, vtable `_vt.12Unk_80004028`, static `D_80074130`, created
  from tu_3D640. It has its own 16-entry vtable copy (`D_80003FA0`, `func_8003E924`) and a tail.
- Rejected: `func_8003E940` and `func_8003E960` are inside the tail.

### src/main/tu_3F580 (1 object)
- Class V: vtable `_vt.12Unk_80004090`, a wrapper over tu_40790's methods.
- Rejected: `func_8003E9E0` is in the same vtable. `func_8003EBB0` and `func_8003EC00` are
  inside the tail; `func_8003EBCC` there is an inline virtual.

### src/main/tu_3F820 (1 object)
- A sound-effect bank class: `.ptr` and `.bfx` strings, the libmus player, vtable
  `_vt.12Unk_80004100`. It has its own 16-entry copy `D_80004168`/`func_8003FB6C` at the end.
- Rejected: `func_8003FB50` and `func_8003FB60` are inside the tail.

### src/main/tu_40790 (1 object)
- Class W: vtable `_vt.12Unk_800041F0`, thin wrappers over the libmus player, and a buffer
  `D_80074150`.
- Rejected: `func_80040080` and `func_800400A0` are inside the tail.

### src/main/tu_40CC0 (1 object)
- Five tiny base-class methods shared by the whole 21-entry vtable family (`getExtension__12Unk_800400C0`
  returns `.txt`), with the family's own vtable `D_80004264` and inline copy `_._12Unk_800400C0`.
- Rejected: `nextToken__12Unk_800400C0` is in the same vtables as its neighbours.

### src/main/tu_41770 (1 object)
- A circular queue of 16-byte entries: vtable `_vt.12Unk_80004458`; callers in tu_9CA70 and
  tu_9CD20-tu_9E2B0.
- Rejected: `onRepeat__12Unk_80004458P11InputDevicell`, `onReleased__12Unk_80004458P11InputDevicell`, `onPressed__12Unk_80004458P11InputDevicell`, `func_80040E20` and
  `func_80040E90`. One vtable's entries lie on both sides of each, and `func_80040B70` is
  called from both sides (kinds b and c). The uncalled functions in the middle are push/pop
  variants of the same struct, not an inline tail. `func_80041050` and `func_800410A0` are
  inside the tail.

### src/main/tu_41CE0 (2 objects)
- Object AA: vtable `_vt.11InputDevice` with 38 entries (base in tu_109C0), a buffer `D_80076180`,
  floats pi, 2pi, pi/8 and pi/4, then an inline accessor tail `func_80041C00`-`func_80041D34`.
  `func_80041D00` reads field 0x8C, which only AA uses (`func_80041270`, `init__11InputDevice`).
- Object BB: a struct with 4 slots at 0x40-0x4C, flags at 0x0-0xC and 0x10/0x14, children at
  0x38/0x3C, and its vtable at 0x50 (`_vt.12InputManager`). Constructor `__12InputManager`, and its own
  accessor tail `func_8004210C`-`func_80042180`.
- **Cut at `func_80041D40` (proven):** verdict `open+`. AA's .rodata ends at `D_800045DC` and
  BB's vtable `_vt.12InputManager` is aligned; `D_80076180` is used only by AA. `func_80041D40` and
  `func_80041E1C` use exactly BB's layout. The TU has two separate inline tails. The cut must lie
  after `func_80041D00` (AA's field) and before `findOrDefault__12InputManagerl`, and `func_80041D40` is the only
  aligned start in that range.
- Rejected: `func_80041270`, `disable__11InputDevice` and `func_80041580` belong to AA, sharing its
  vtable and helpers. The other `open+` starts from `func_80041C00` to `func_80041D00` are
  inside AA's tail. `func_80042130` and `func_80042180` are inside BB's tail.

### src/main/tu_42D90 (2 objects)
- Object CC: vtable `_vt.12Unk_80004630`, called from tu_41CE0, with inline copies `func_80042A38`
  (11 copies) and `func_80042A44` (17 copies) at its end.
- Object DD: path/string handling (the `"\\"` string, libc string calls), vtable `_vt.12Unk_80004668`,
  static `D_80076380`, setter `func_80043174`, and a tail.
- **Cut at `func_80042A50` (proven):** verdict `open+`. DD's .rodata starts at `D_80004660`,
  aligned, and DD's static is private. CC's tail comes right before. No vtable crosses the cut.
  `func_80042A50` is called only from DD's side (`func_80043188`).
- Rejected: `func_80042910` is called by CC's `_._12Unk_80004630`. `func_80042C90` is inside DD,
  after `func_80042A50`. `func_80043180` and `func_800431B0` are inside the tail.

### src/main/tu_43DD0 (1 object by the rules, very likely 2)
- First object: the file base class whose methods (`open__9GolStreamPCcll`, `readAt__9GolStreamUlPvUlPl`, ...) fill
  the 16- and 21-entry vtable families. It does string and path work and has data
  `D_800763F8`-`D_80076608`, vtable `_vt.9GolStream`, and an inline tail `setCurrentDir__9GolStreamPCc`-
  `resetBufferRange__9GolStream`.
- Second part: a JAM archive reader. Strings `LJAM` and `"Error reading JAM file."`, vtable
  `_vt.13GolFileSource`, .bss `D_800AE770`/`D_800AE780`, heap static `D_80076624`.
- No cut proposed: every aligned start is `ro-no` or inside a tail. The boundary is almost
  certainly at `readLine__13GolFileSourcelPUcUlUlPUl`, and only missing labels block it (see Outside scope).

## cuts
```
src/main/tu_23450	func_80023E30	proven	open+; class A's inline accessor tail ends before it; vtables _vt.12GolModelBase and _vt.14GolModelEntity split cleanly; B's .rodata starts at _vt.14GolModelEntity
src/main/tu_27D10	func_80028380	proven	open+; class C to class D (vtables _vt.10GolTgaFile / _vt.18GdbModelIndexArray); each has a one-word static in its own 16-byte .data slot
src/main/tu_27D10	func_80028690	proven	open+; D's inline tail ends before it; class E (vtable _vt.12Unk_800023D0, .tdb) has its own .rodata at D_800022F0 and its own static slot D_80070B80
src/main/tu_29B80	func_800292D0	proven	open+; class F's inline tail (flag getters plus inline virtual _._10GolTexture) ends before it; G's .rodata starts at D_800024C0
src/main/tu_38440	func_80037FD0	proven	open+; inline copy func_80037FC4 before it; new private .data buffers D_80072C80.. and .rodata D_800031B0, both aligned; class H's vtable entries all before
src/main/tu_3A0B0	func_80039A20	proven	open+; class I (_vt.12Unk_80003460) to class J (_vt.12Unk_800034F8); J's .rodata D_800034F0 and static D_80074090; I's inline virtual _._12Unk_80003460 before
src/main/tu_3A950	func_8003A340	proven	open+; junk FFFFFFFF pad in .rodata at 80003798 before L's D_800037A0; class K to class L; L's static in its own slot
src/main/tu_3B720	func_8003AFA0	proven	open+; class M's inline destructor _._12Unk_800038F0 before it; base class N's .rodata starts at D_80003970; N's vtable entries all after
src/main/tu_3D370	_._15MusicGroupState	proven	open+; junk word 0x800303E8 in .rodata at 80003C7C before R's _vt.15MusicGroupState; class Q's inline accessor tail before it
src/main/tu_3D640	func_8003D240	proven	open+; sqrtf geometry class S's inline tail before it; switches to libmus, genmidi and thread setup
src/main/tu_41CE0	func_80041D40	proven	open+; AA's inline tail before it; func_80041D40 and func_80041E1C use BB's layout; BB's vtable _vt.12InputManager is aligned; only aligned start between AA's last field user and BB
src/main/tu_42D90	func_80042A50	proven	open+; CC's inline copies func_80042A38 and func_80042A44 before it; DD's .rodata D_80004660 and static D_80076380; vtables split cleanly
```

## purpose
```
src/main/tu_23450	class A (.gdb resource, vtable _vt.12GolModelBase) and class B (16.16 fixed-point fields, vtable _vt.14GolModelEntity)
src/main/tu_25B30	large base class (vtable _vt.15GolRenderDevice, 70 entries) of tu_318E0, tu_3A950 and seg2 classes, plus helper triplets called from seg2
src/main/tu_27B10	small class derived from tu_16970 (vtable _vt.18GolPalettedTexture) with heap static D_80070B50
src/main/tu_27D10	three classes: C (.tga), D (vtable _vt.18GdbModelIndexArray) and E (.tdb, base of tu_3A0B0's class J)
src/main/tu_29B80	class F (flag getters at 0x34/0x36), frustum-plane tests, and class G (loads a counted Vec3 array, base of several classes)
src/main/tu_2A500	display/VI class (osViBlack, osViSetMode, osViSetSpecialFeatures, scheduler)
src/main/tu_2B9C0	one class with a 19-entry vtable _vt.12GolTransform that calls tu_E2C0
src/main/tu_2C6A0	display-list buffer (G_DL, G_ENDDL, G_RDPFULLSYNC, geometry mode; dcache writeback)
src/main/tu_2F750	draw routines for tu_23450's class A, called from tu_318E0, using the tu_2C6A0 buffer
src/main/tu_313F0	one class with vtable _vt.12Unk_80002CF8 and heap static D_80072C10
src/main/tu_38440	class H (vtable _vt.12Unk_80003140) plus a seg2-based class with large private buffers and a draw routine
src/main/tu_39890	object factory: vtable of 28 create functions, each calling a class constructor in another TU
src/main/tu_3A0B0	class I (derived from N/G) and class J (derived from tu_27D10's class E)
src/main/tu_3A950	class K (70-entry vtable derived from tu_25B30) and class L (derived from tu_29B80's class F)
src/main/tu_3B720	class M (derived via tu_2EEA0) and its base class N (derived from G, heap static D_800740B0)
src/main/tu_3C030	model/texture loader class (.tdf, .mdf), created by the factory
src/main/tu_3D370	child-list class Q, P's destructor, and a small flags class R
src/main/tu_3D640	geometry class S (sqrtf), then the music system: libmus player thread, genmidi.ptr/.wbk, .mbk bank class
src/main/tu_3EE50	libmus sound class (.bin) created by the music system
src/main/tu_3F580	class V wrapping tu_40790's player class
src/main/tu_3F820	sound-effect bank class (.ptr, .bfx, libmus player)
src/main/tu_40790	libmus player wrapper class W (vtable _vt.12Unk_800041F0)
src/main/tu_40CC0	shared base methods (.txt) and vtable D_80004264 of the 21-entry resource vtable family
src/main/tu_41770	circular queue of 16-byte entries (vtable _vt.12Unk_80004458)
src/main/tu_41CE0	class AA (38-entry vtable derived from tu_109C0, pi constants) and class BB (4 slots and two children, vtable at 0x50)
src/main/tu_42D90	class CC (vtable _vt.12Unk_80004630) and path/string class DD ("\\")
src/main/tu_43DD0	file base class of the 16/21-entry resource vtables, and the JAM archive reader (LJAM)
```

## Outside scope

1. **tu_43DD0: two missing labels hide a boundary at `readLine__13GolFileSourcelPUcUlUlPUl`.** The scan marks
   `readLine__13GolFileSourcelPUcUlUlPUl` `ro-no` ("align") only because of two unlabeled pieces:
   - `.rodata` `80004870`-`80004887`, the string `"Error reading JAM file."`, which splat
     folded into the end of vtable `_vt.9GolStream`;
   - `.data` `80076620`, a pointer to that string, folded into the end of `D_80076608`.

   Both start 0x10-aligned. Together with `D_80076624` (the JAM class's heap static, set by
   `func_8004527C`), `D_80004888`, the `LJAM` string and vtable `_vt.13GolFileSource`, they look like the
   start of a JAM object's `.rodata` and `.data`. With labels `D_80004870` and `D_80076620`
   added and the scan re-run, `readLine__13GolFileSourcelPUcUlUlPUl` should come out `open+`. It follows the file base
   class's inline tail (`setCurrentDir__9GolStreamPCc`-`resetBufferRange__9GolStream`), and all its references are JAM-side,
   so the cut would be proven. Suggested owner of both labels: the JAM side.
2. **tu_3D640 `func_8003DCE0`, a possible boundary between classes T and U, currently `ro-no`.**
   The data verdict (shared `D_80074120`) is real: T's `func_8003DB54` reads U's heap static,
   likely through an inline `operator new`. The .rodata verdict "order" does not follow from the
   us or pal `%hi/%lo` references: T-side labels end at `_vt.12Unk_80003E38`, and U-side labels start at
   `D_80003EB0`. This is worth checking in `tu_scan.py` / `data_map` refs. The pattern suggests
   two objects: T has its own 16-entry vtable copy (`D_80003DB0`/`func_8003DCA4`) plus a tail
   before `func_8003DCE0`, and U has its own copy (`D_80003F00`/`func_8003E22C`) at the end.
3. **Owner of `D_800740B0`.** The atlas assigns it to `src/main/tu_3B130`. Its setter
   `func_8003B1B4` (called from `tu_7FE0`, like every class-static setter) is in tu_3B720's
   class N, so it is probably N's static (tu_3B720). The .data piece order does not change,
   because tu_3B130 and M have no other .data.
4. **Branch targets split off as functions.** These are labels inside the preceding function,
   not real starts, so their "uncalled" flag is spurious:
   - `func_80023E58` and `func_80023E60` are inside `func_80023E30` (0x78 bytes in all). It
     reaches `func_80023E60` by `bnez`, and `func_80023E60` branches back to `func_80023E58`.
   - `func_8002BC64` is the return-0 path of `reserve__12Unk_8002BD80PP3GfxUl`.
   - `func_8003C868` is the return-0 path of `func_8003C804`.
   - `func_80040DD4`, `func_80040E18` and `func_80040E88` are the return-0 paths of
     `func_80040D4C`, `func_80040DDC` and `func_80040E20`.

   None of them affects a cut.
5. **The 21-entry vtable copies and their inline virtual copies** (`_vt.12Unk_80001BF8`/`_._12Unk_80001BF8`,
   `_vt.12Unk_80002320`/`_._12Unk_80002320`, and so on) appear once per object. A global count of them may
   find more hidden boundaries in other batches. The same holds for the 16-entry family.
