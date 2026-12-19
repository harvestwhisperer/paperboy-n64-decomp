# src/seg2/gol_skeleton_base — GolSkeletonBase, the skeleton database (.sdb)

## Summary
- Purpose: `GolSkeletonBase`, a `GolNameTable` of named transforms (`GolTransform`, owned by the
  subclass: `vfunc4` allocates `unk10` of them, `vfunc7` returns one) linked into a hierarchy.
  `vfunc5` reads it from a text or binary (`.sdb`) file: token 0x27 blocks (`readBlock__15GolSkeletonBaseP13GolFileParser`),
  each an array of transforms with a name and a brace block (0x28 → position, `vfunc18`;
  0x29 → a quaternion, `vfunc12`; 0x2A → the parent's name, `addChild`). `vfunc6` copies
  another database (names, hierarchy, `vfunc19` per transform); `mirrorY__15GolSkeletonBase` mirrors it in y;
  `directionToRoot__15GolSkeletonBaselP5Vec3fT2`/`pointToRoot__15GolSkeletonBaselP5Vec3fT2` carry a point from a transform up through its parents
  (`GolTransformBase::vfunc4` / `vfunc2` per level). `unkC` is a counter (`nextFrame__15GolSkeletonBase`
  increments it, skipping -1). Its one subclass is `N64Skeleton` (`n64_skeleton`, M2's: the
  skeleton with `GolTransform` nodes and RSP matrices).
- Strings: `""` (assert after a failed `new`), `".sdb"`.
- Data owned: `.rodata` the strings, the compiler's local copy of `_vt.18GolTrackTextParser` (atlas
  `_vt.12Unk_800BD370`), `_vt.15GolSkeletonBase`, then junk (`pad/seg2_800BD488`, `"GENIUS"`).
- Types: `GolSkeletonBase` in `include/types/scene/n64_skeleton.h` (M2's header; the class is
  S1's): `vfunc5(const char*, s32)`, `vfunc6(GolSkeletonBase*)` and the non-virtual methods added.
- Versions: identical.
- Emission: `-O3`; `load` to `mirrorY` in place, the rest the tail. The accessors after the constructor are defined before
  the parser headers are included, so the compiler's `_._18GolTrackTextParser` comes first.
- Not `GolTiledSurfaceSet`: it has no device or list link (0xC is the counter, 0x10 the count), and
  is not in a render-device list.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__15GolSkeletonBasePCcl` | `vfunc5`: read from a file | vtable | matching | |
| `copyFrom__15GolSkeletonBaseP15GolSkeletonBase` | `vfunc6`: copy another database | vtable | matching | |
| `readBlock__15GolSkeletonBaseP13GolFileParser` | read one 0x27 block | `vfunc5` | matching | |
| `mirrorY__15GolSkeletonBase` | mirror every transform in y | seg3 `mirrorY__5World` | matching | |
| `func_80124E68`…`indexOf__15GolSkeletonBaseP12GolTransform` | `vfunc12`…`vfunc8`: empty / return 0 | vtable | matching | |
| `directionToRoot__15GolSkeletonBaselP5Vec3fT2`, `pointToRoot__15GolSkeletonBaselP5Vec3fT2` | a point from transform `index` to the root (two transform kinds) | seg3 `getJointAxes__13CinemaElementlP5Vec3fT2`, `getJointPosition__13CinemaElementlP5Vec3f` | matching | |
| `clear__15GolSkeletonBase` | `vfunc3`: empty the table | vtable, destructor, `N64Skeleton::vfunc3` | matching | |
| `init__15GolSkeletonBaseUl` | `vfunc2`: resize (`vfunc3`, `init`, `vfunc4`) | vtable | matching | |
| `_._15GolSkeletonBase`, `__15GolSkeletonBase` | destructor, constructor | `N64Skeleton` | matching | |
| `_._12Unk_800BD370` | local copy of `GolTrackTextParser`'s implicit destructor | local vtable | matching | (static) |
| `func_80125104`…`getFrame__15GolSkeletonBase` | accessors: `unk14`, count, find by name, any, next counter value, counter | | matching | |

## Reported to the coordinator
- `_vt.12Unk_800BD370` and `_._12Unk_800BD370` are not a class (paperboy-n64's Cockatiel): they
  are the compiler's local `_vt.18GolTrackTextParser` / `_._18GolTrackTextParser` (scope `static` now).
  Rename back to placeholders (`_vt.12Unk_800BD370`, `_._12Unk_800BD370`) or leave as is.
- `GolSkeletonBase::vfunc5()` → `vfunc5(const char* path, s32 binary)`, `vfunc6()` →
  `vfunc6(GolSkeletonBase* src)` (their bodies); no other callers.
