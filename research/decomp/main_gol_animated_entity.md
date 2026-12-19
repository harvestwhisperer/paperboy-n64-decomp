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
  them, junk after (`pad/main_800018F8`).
- Types: `GolAnimatedEntity`, `Unk_8001EBF0`, `GolAnimationTable` (fields only) in
  `include/types/gol_animated_entity.h` (`#pragma interface`: the vtable stays an `INCLUDE_RODATA`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `poseSkeleton__17GolAnimatedEntityl` | slot 24: pose skeleton i | NON_MATCHING tier 1 | |
| `playAnim__17GolAnimatedEntityllflll` | start animation (at once or blended), with loop flag | NON_MATCHING tier 1 | |
| `update__17GolAnimatedEntityl` | slot 4: advance time/blend by dt, then `GolModelEntity::vfunc4` | matching | |
| `updateBounds__17GolAnimatedEntityl` | slot 20: bounding sphere of slot i | NON_MATCHING tier 1 | |
| `getEndRotation__17GolAnimatedEntitylllPf`/`getEndOffset__17GolAnimatedEntitylllP5Vec3f` | rotation/offset of part p at an animation's last frame | NON_MATCHING tier 1 | |
| `getRotationAt__17GolAnimatedEntityllllPf`/`getOffsetAt__17GolAnimatedEntityllllP5Vec3f` | the same at a frame | matching | |
| `isFinished__17GolAnimatedEntity` | finished (non-looping, at the end) | matching | |
| `testFrustum__17GolAnimatedEntityP11FrustumDataP28GolWorldEntity_FrustumResult` | slot 6: frustum test (like `GolModelEntity::vfunc6`) | NON_MATCHING tier 1 | |
| `setAnimAt__17GolAnimatedEntityll` | set animation now, from a frame | NON_MATCHING tier 1 | |
| `setAnim__17GolAnimatedEntityl` | set animation from frame 0 | matching | |
| `attachSkeleton__17GolAnimatedEntityP11N64SkeletonP17GolAnimationTablef`/`attachModelSkeleton__17GolAnimatedEntityP12GolModelBaseP11N64SkeletonP17GolAnimationTablef` | set skeleton, set, radius (and model) of every slot | NON_MATCHING tier 2 | |
| `clearPosedFrames__17GolAnimatedEntity` | clears the posed-frame stamps | matching | |
| `resetAnim__17GolAnimatedEntity` | reset | matching | |
| `reset__17GolAnimatedEntity` | slot 22: base reset, then reset | matching | |
| `setup__17GolAnimatedEntityP11N64SkeletonP17GolAnimationTablef`/`setupWithModel__17GolAnimatedEntityP12GolModelBaseP11N64SkeletonP17GolAnimationTablef` | set up (skeleton, set, radius / model) | matching | |
| `__17GolAnimatedEntity` | constructor | matching | |
| `getAnimTable__17GolAnimatedEntityl`, `getSkeleton__17GolAnimatedEntityl` (slot 23), `hasWrapped__17GolAnimatedEntity`…`setTime__17GolAnimatedEntityf` | accessors: set, skeleton, time/speed/blend, flags | matching | |

## TU boundary
- The vtable sits between the float literals of `updateBounds__17GolAnimatedEntityl` and those of `testFrustum__17GolAnimatedEntityP11FrustumDataP28GolWorldEntity_FrustumResult`.
  GCC emits a vtable after the TU's ordinary functions, so either a TU ends after
  `updateBounds__17GolAnimatedEntityl` or everything from `getEndRotation__17GolAnimatedEntitylllPf` on is deferred inline bodies.
- Pass 3: no cut. `updateBounds__17GolAnimatedEntityl` ends at us 0x205DC (pal 0x205EC) and `getEndRotation__17GolAnimatedEntitylllPf` starts
  there with no gap, but every `.text` object starts 16-aligned (`docs/rom_layout.md`): a TU
  cannot start at 0x205DC. So `getEndRotation__17GolAnimatedEntitylllPf`…`setTime__17GolAnimatedEntityf` are the class's inline bodies,
  emitted after the vtable (their float literals after it, as the assembler pools them where
  the body stands). To match: an ordinary prefix (`poseSkeleton__17GolAnimatedEntityl`…`updateBounds__17GolAnimatedEntityl`), then the
  rest `inline` in reverse ROM order with the vtable emitted (`gol_world_entity`, `gol_transform`); asm
  labels on out-of-class inline definitions are emitted when the vtable is.

## Open questions
- `unkA8`/`unkC4` (whether the first/second animation keeps advancing while blending).
- The skeleton class: a `GolNameTable`-like object (vptr at 8) with a frame stamp and part
  count; its class is unknown (seg2?).

## Reported to the coordinator
- `GolModelEntity::vfunc23/vfunc24` take a slot index (`WorldNode* vfunc23(s32)`,
  `void vfunc24(s32)`): `getSkeleton__17GolAnimatedEntityl`/`poseSkeleton__17GolAnimatedEntityl` are written as free functions with the
  methods' labels until the header changes (GolModelEntity has no owner this pass).
- `GolModelEntity::vfunc6` takes a `FrustumData*` (already reported in pass 1).
- `CmbModelPartData::vec1`/`vec2` are a `Vec3f` and a sphere (`Vec3f` + radius): the C copies
  them as `Vec3f` structs through casts.
- `GolAnimationTable` (gol_animation_table, W2) fields declared in `gol_animated_entity.h`; merge with W2's class.
