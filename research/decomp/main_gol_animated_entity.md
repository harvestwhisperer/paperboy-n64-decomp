# src/main/gol_animated_entity — GolAnimatedEntity, an animated model entity

## Summary
- Purpose: `GolAnimatedEntity`, a `GolModelEntity` that plays animations of an `.adb` animation set
  (`GolAnimationTable`, gol_animation_table) on a skeleton (`Unk_8001EBF0`, a `WorldNode` whose parts are
  `GolTransformBase`s). Per animation a `CmbModelPartData` gives the frame time (`speed`), a
  velocity (`vec1`, copied to the entity's `vel`), a bounding sphere (`vec2`), the first track
  (`field20`) and the frame counts (`field24`, `field26` for looping). It can blend into a second
  animation over N frames (`blend`, `blendRate`, flags 0x20000) or queue one for when the
  current one ends (flags 0x100000). Flags (0x68): 0x10000 playing, 0x40000 loop,
  0x80000 finished, 0x400000 loop the second animation, 0x2000000 wrapped this step.
- `poseSkeleton__17GolAnimatedEntityl` (slot 24) poses the skeleton: per part, the offset (`sampleOffset__21CmbModelPartTrackDataP5Vec3fP17CmbModelPartTrackfl`) and
  rotation (`sampleRotation__21CmbModelPartTrackDataPfP17CmbModelPartTrackfl`) at the current time, blended linearly / with `quat_nlerp`.
  The skeleton's frame stamp (+0xC) makes each skeleton posed once per frame.
- Strings: none. Data owned: `.rodata` float literals, `_vt.17GolAnimatedEntity` (24 slots) between
  them, junk after (`pad/main_800018F8`). All compiled.
- Types: `GolAnimatedEntity`, `Unk_8001EBF0`, `GolAnimationTable` (fields only) in
  `include/types/gol_animated_entity.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `poseSkeleton__17GolAnimatedEntityl` | slot 24: pose skeleton i | matching | |
| `playAnim__17GolAnimatedEntityllflll` | start animation (at once or blended), with loop flag | matching | |
| `update__17GolAnimatedEntityl` | slot 4: advance time/blend by dt, then `GolModelEntity::vfunc4` | matching | |
| `updateBounds__17GolAnimatedEntityl` | slot 20: bounding sphere of slot i | matching | |
| `getEndRotation__17GolAnimatedEntitylllPf`/`getEndOffset__17GolAnimatedEntitylllP5Vec3f` | rotation/offset of part p at an animation's last frame | matching | |
| `getRotationAt__17GolAnimatedEntityllllPf`/`getOffsetAt__17GolAnimatedEntityllllP5Vec3f` | the same at a frame | matching | |
| `isFinished__17GolAnimatedEntity` | finished (non-looping, at the end) | matching | |
| `testFrustum__17GolAnimatedEntityP11FrustumDataP28GolWorldEntity_FrustumResult` | slot 6: frustum test (like `GolModelEntity::vfunc6`) | matching | |
| `setAnimAt__17GolAnimatedEntityll` | set animation now, from a frame | matching | |
| `setAnim__17GolAnimatedEntityl` | set animation from frame 0 | matching | |
| `attachSkeleton__17GolAnimatedEntityP11N64SkeletonP17GolAnimationTablef`/`attachModelSkeleton__17GolAnimatedEntityP12GolModelBaseP11N64SkeletonP17GolAnimationTablef` | set skeleton, set, radius (and model) of every slot | matching | |
| `clearPosedFrames__17GolAnimatedEntity` | clears the posed-frame stamps | matching | |
| `resetAnim__17GolAnimatedEntity` | reset | matching | |
| `reset__17GolAnimatedEntity` | slot 22: base reset, then reset | matching | |
| `setup__17GolAnimatedEntityP11N64SkeletonP17GolAnimationTablef`/`setupWithModel__17GolAnimatedEntityP12GolModelBaseP11N64SkeletonP17GolAnimationTablef` | set up (skeleton, set, radius / model) | matching | |
| `__17GolAnimatedEntity` | constructor | matching | |
| `getAnimTable__17GolAnimatedEntityl`, `getSkeleton__17GolAnimatedEntityl` (slot 23), `hasWrapped__17GolAnimatedEntity`…`setTime__17GolAnimatedEntityf` | accessors: set, skeleton, time/speed/blend, flags | matching | |

## TU boundary
- Built `-O3` (pass 15), whole: `poseSkeleton`, `playAnim`, `update` and `updateBounds` stand in place, everything from
  `getEndRotation` on is the deferred tail in reverse source order, with the vtable between their literals.
- The calls place the functions: `playAnim` has `setAnimAt` inlined; `update` calls it through the inlined `setAnim`
  (written before `setAnimAt`, so the `jal` is in its saved code).
- `attachSkeleton`/`attachModelSkeleton` look for a free slot before the last one (`N_ANIM_SLOTS - 1`, no turns with one
  slot): the loop disappears after cse and leaves the index. The test in it (`skeleton[i] == NULL` here) is not visible in the ROM.

## Open questions
- `unkA8`/`unkC4` (whether the first/second animation keeps advancing while blending).
- The skeleton class: a `GolNameTable`-like object (vptr at 8) with a frame stamp and part
  count; its class is unknown (seg2?).
