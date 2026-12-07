# Pass 6 merge notes: what each worker reported and what each merge reconciled

## A (efef787): tu_F5C80, 60/60 matched
- Renames applied at merge: func_8012D950 -> __12Unk_801299F0, func_8012DA28 -> _._12Unk_801299F0,
  D_801299F0 -> _vt.12Unk_801299F0; the .set alias block dropped.
- Stand-ins for B's classes (B's headers win at B's merge; keep the methods A calls):
  unk_801296E8.h (tu_F5430 base), unk_8012D934.h (effect), unk_80129AF0/80129B60 (F9800),
  unk_80129BC8 (FA220), unk_80129C10 (FA860), unk_80129C98 (FAC90), unk_80129D10 (FB4B0),
  unk_80129D60 (FB9B0), unk_80129DA0 (FBD10), unk_80129ED0 (FD0A0), unk_801346BC (FC500; its
  destructor func_80134678 is reached through a `.set _._12Unk_801346BC` alias in tu_F5C80).
- Signatures changed: Unk_80024F30::vfunc8 and Unk_80002AC8::vfunc8 ->
  `void (GolRenderDevice*, const char* path, s32 binary)`.
- unk_800B1C40.h: the forward declaration Unk_8012D950 -> Unk_801299F0, `player` typed with it.
- tu_88A80 vfunc5: draw calls are Unk_801299F0 methods (W1's also item touches the same TU).
- tu_10A650.h (W1's): class Unk_80142D84 forward, func_80142928/9AC/A30 declared.
- Open: GolApp::unk78 is a GolRenderDevice* (still s32; tu_88A80 casts).

## W2 (d6da10c): tu_10B520, 63/67 matched, 4 drafts (func_801455C8 tier 2; 80146388, 8014669C, 80146AC4 tier 1)
- Rename at merge: D_8012CF40 -> _vt.12Unk_8012CF40. Proposed, not applied: a world class name
  (tentative, `.wdb`), func_801431F0 `load`.
- Unk_8012CF40 moved out of unk_80003AD8.h to unk_8012CF40.h (#pragma interface); vfunc7 is
  func_801437B4 (tu_3C030's call now the method); vfunc6(GolRenderDevice*, const char*, s32, f32),
  vfunc22(s32 heap).
- Stand-ins for W1's classes (W1's headers win): unk_801476D4.h (tu_10F9E0's light),
  unk_80147E30.h (tu_110160's keyframe track; func_80148024(GolModelMaterialTable*, s32, s32)).
- Added to W1's Unk_8012D0D0: func_80147C70(s32 dt); its +0x08 is the `.maf` track array
  (Unk_80147E30*, 0x18 each), read through a cast in W2's `mafTrack` inline: give it a field.
- Open: GolModelEntity::overrideAnim and GolBoundedEntity +0x68 are GolModelMaterialTable*
  (W2 casts); D_80148350's .data tail (12 zero bytes) once the TU has no stubs.

## C (4394263): tu_FE010, FE470, FE880, FF430, FF910, 107570 + five tu_A2C70 factories
- Matched 120 of 146; ctor/dtor of the six classes parked "needs its atlas name"; FF910 has 12
  drafts (2 tier 1, 8 tier 2) and func_80137DD4/func_80138170 match but stay parked (literals
  shared with earlier parked functions). Other drafts: func_80136910, func_80137100 (tier 1).
- Renames at merge (build/merge/pass6_C_renames.tsv): ctor/dtor/vtable of Unk_80129F60,
  Unk_8012A208, Unk_8012A510, Unk_8012A7B8, Unk_8012AC58, Unk_8012C538; then un-park the ctors/dtors.
- func_80136DA0 is Unk_8012A510::func_80136DA0(const char*); tu_FE880.h deleted; tu_A2C70's
  func_800DDCA4 calls it through a cast.
- tu_9FDA0.h: externs D_80127958 (s8), D_8012795C/60/64 (s32), D_80127968 (char[8]).
- Proposed, not made: Unk_800F1B78_Props6::entries is char[0x8C][0x20] text lines, unk54 their
  count (u32); GameSubContext 0x15C is a u8 (FF910 casts), func_80008F50 returns s8, byte 0xE7
  (low byte of unkE4) is the current level.
- .data: FF910's D_801481F0..D_80148204 real; the two words after are junk.

## B (ecf1375; three sub-forks merged in; master's A merged in)
- 13 TUs in C++; destructors parked (need names); FC110 func_80133DE0 t2 (vfunc34's 6th arg),
  FCA00 func_80134910 t1, FD0A0 func_80134D70 t1 / func_80135090 t2 / func_801355C4 t1.
- Constructors compiled under asm labels with `.set _vt.12Unk_X, D_X` after the vtable stubs.
- Renames at merge: build/merge/pass6_B_renames.tsv (16 ctors, 16 dtors, 11 vtables); then drop
  the `.set _vt` lines, tu_FC500's and tu_F5C80's `.set _._12Unk_801346BC` aliases, ctor labels;
  un-park the destructors.
- B's headers replace A's stand-ins; Unk_801296E8 vfunc3-6 typed; Unk_80129AF0 is 0x58.
- Proposed, not made: GolRenderDevice::vfunc34 6th parameter (s32); Unk_801299F0
  func_801308A8/8C8/888 return types; Unk_8012480C func_80123340/func_80124614 argument types;
  D_80129690 is seg3's load address (a segsym in tu_885D0/tu_8660).

## D (0e816ae): tu_102110, 103130, 103CB0, 1049B0 + four tu_A2C70 factories
- 102 of 129 matched; 14 asm left in tu_1049B0 (text drawing); drafts listed in tiers.csv.
- Renames at merge: build/merge/pass6_D_renames.tsv; drop `.set _vt` lines and ctor labels;
  un-park the destructors.
- Proposed, not made: Props3::unk54 a union (s32 TIME / f32 spacing); GameSubContext unk188 f32,
  0x198 a 12-byte value, unkF4 signed, 0x15C u8; Unk_800E3F40 0x648 8 bytes, shownCount a byte at
  0x63F; Unk_800B47B0 0x1C/0x28/0x34 three Vec3f (eye/target/up).
- .data: D_80148214 is 28 goal-text pointers stored as raw words (break in a shifted build):
  define in C++ once tu_103130 has no stubs.

## W1 (b3bcab5): world loaders, 10 TUs
- Renames + class renames (Unk_80142D84 -> Unk_8012CB00 by vtable, Unk_80142D84_Movie ->
  Unk_801422F8 by ctor); see the report. Unk_8013F998 (W1's listener interface) is A's
  Unk_801299F0_Base: fold into Unk_8013F998 with W1's signatures; Unk_8012D950 (W1's name for
  the cinema's player) is A's Unk_801299F0.
- Unk_800263C0 (GolRenderDevice's light) is W1's Unk_801476D4 (casts in func_80141484).
- Needed from W2's Unk_8012CF40: 0xA4..0xEB six GolNameTables (0xB0 models, 0xBC jointed, 0xC8
  bsp, 0xE0 cameras); tu_10A650 reads them through `worldTable(w, offset)`.
- tu_88A80: func_800C0F40 matched; four left on the player class.
