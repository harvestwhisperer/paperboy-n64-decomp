# src/main/n64_skeleton — N64Skeleton, a hierarchy of GolTransform nodes

## Summary
- Purpose: `N64Skeleton` (vtable `_vt.11N64Skeleton`), a subclass of the seg2 resource class
  `GolSkeletonBase` (`gol_skeleton_base`: a `GolNameTable` with three words; `unk10` is the node count). It
  owns an array of `unk10` `GolTransform`s (`nodes`, allocated with `new[]` under the TU's heap
  id `gSkeletonHeapId`), computes their world matrices from a root matrix (`mat4_mul_affine`, the
  affine 4×4 product in `math`, child world = local × parent world), and writes one RSP `Mtx`
  per node (libultra `guMtxF2L`, inlined). A skeleton for drawing a model's parts: the render
  context (`n64_render_context`) calls `buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx`/`buildScaledBoneMatrices__11N64SkeletonP5Mat4fP3Mtxf`, the platform factory
  `N64Platform::vfunc6` (`n64_platform`) creates it, `vfunc19` destroys it.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""`, two `65536.0f`, the vtable, two `1.0f`. `.data` `gSkeletonHeapId`
  (heap id, `-1`), then padding (`pad/main_80072C74`).
- Types: `GolSkeletonBase` and `N64Skeleton` in `include/types/scene/n64_skeleton.h`;
  `mat4_mul_affine` declared in `src/main/math.h`.
- Versions: identical.
- Emission: built `-O3` (`O3_SRCS`), the whole TU is C++. `buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx` and `buildScaledBoneMatrices__11N64SkeletonP5Mat4fP3Mtxf` are
  over the inlining limit and come out in place; the rest follows in reverse source order after the vtable,
  `poseAffine__11N64SkeletonPf`'s two `1.0f` with it. `""` leads the `.rodata` because `allocTransforms__11N64Skeleton` is parsed first.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx` | world matrices from `root`, one `Mtx` per node | `n64_render_context` | matching | |
| `buildScaledBoneMatrices__11N64SkeletonP5Mat4fP3Mtxf` | same, root applied after scaling each node's translation | `n64_render_context` | matching | |
| `N64Skeleton_SetHeapId` | set the heap id | `pak_note_name` | matching | |
| `indexOf__11N64SkeletonP12GolTransform` | `vfunc8`: index of a node | vtable | matching | |
| `func_80037C4C` | `vfunc12`: empty | vtable | matching | |
| `getNodeMatrix__11N64SkeletonlPf` | `vfunc11`: a node's world matrix as 4×3 | vtable | matching | |
| `pose__11N64SkeletonP5Mat4f` | `vfunc10`: world matrices from a 4×4 root | vtable | matching | |
| `poseAffine__11N64SkeletonPf` | `vfunc9`: 4×3 root (identity if NULL) → `vfunc10` | vtable | matching | |
| `getTransform__11N64Skeletonl` | `vfunc7`: node by index | vtable | matching | |
| `allocTransforms__11N64Skeleton` | `vfunc4`: allocate the nodes | vtable | matching | |
| `clear__11N64Skeleton` | `vfunc3`: free the nodes, then the base's `vfunc3` | vtable | matching | |
| `_._11N64Skeleton` | destructor (the key function) | vtable | matching | |
| `__11N64Skeleton` | constructor | `n64_platform`, `n64_scene` | matching | |
| `getNodes__11N64Skeleton` | the node array | | matching | |

## Open questions
- Pass 13: the two callers of the parent test are one inline helper with a call in each arm, cross-jumped; `buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx`
  counts 92 RTL instructions only with its getters (`getNodes__11N64Skeleton`, the parent), which puts it over the limit for three
  arguments, as the ROM has it.
- Is `GolSkeletonBase` the same class as `GolTiledSurfaceSet` (`gol_render_device.h`, the entries of
  `GolRenderDevice`'s resource lists)? Both are a `GolNameTable` with words at 0xC/0x10.

## Reported to the coordinator
- Renames: `_vt.11N64Skeleton _vt.11N64Skeleton`, `_._11N64Skeleton _._11N64Skeleton`,
  `__11N64Skeleton __11N64Skeleton` (auto: the class's vtable, destructor, constructor).
- `GolTransform`: `unk10..unk4C` → `f32 local[4][4]`, `unk50..unk8C` → `f32 world[4][4]`.
