# src/main/tu_1F7F0 — Unk_80001820, an animated model entity

## Summary
- Purpose: `Unk_80001820`, a `GolModelEntity` that plays animations of an `.adb` animation set
  (`Unk_80000FA0`, tu_11B40) on a skeleton (`Unk_8001EBF0`, a `WorldNode` whose parts are
  `GolTransformBase`s). Per animation a `CmbModelPartData` gives the frame time (`speed`), a
  velocity (`vec1`, copied to the entity's `vel`), a bounding sphere (`vec2`), the first track
  (`field20`) and the frame counts (`field24`, `field26` for looping). It can blend into a second
  animation over N frames (`blend`, `blendRate`, flags 0x20000) or queue one for when the
  current one ends (flags 0x100000). Flags (0x68): 0x10000 playing, 0x40000 loop,
  0x80000 finished, 0x400000 loop the second animation, 0x2000000 wrapped this step.
- `func_8001EBF0` (slot 24) poses the skeleton: per part, the offset (`func_80020860`) and
  rotation (`func_80020B00`) at the current time, blended linearly / with `quat_nlerp`.
  The skeleton's frame stamp (+0xC) makes each skeleton posed once per frame.
- Strings: none. Data owned: `.rodata` float literals, `_vt.12Unk_80001820` (24 slots) between
  them, junk after (`pad/main_800018F8`).
- Types: `Unk_80001820`, `Unk_8001EBF0`, `Unk_80000FA0` (fields only) in
  `include/types/unk_80001820.h` (`#pragma interface`: the vtable stays an `INCLUDE_RODATA`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8001EBF0` | slot 24: pose skeleton i | NON_MATCHING tier 1 | |
| `func_8001F038` | start animation (at once or blended), with loop flag | NON_MATCHING tier 1 | |
| `func_8001F3A8` | slot 4: advance time/blend by dt, then `GolModelEntity::vfunc4` | matching | |
| `func_8001F790` | slot 20: bounding sphere of slot i | NON_MATCHING tier 1 | |
| `func_8001F9DC`/`func_8001FA58` | rotation/offset of part p at an animation's last frame | NON_MATCHING tier 1 | |
| `func_8001FAD4`/`func_8001FB54` | the same at a frame | matching | |
| `func_8001FBD4` | finished (non-looping, at the end) | matching | |
| `func_8001FC50` | slot 6: frustum test (like `GolModelEntity::vfunc6`) | NON_MATCHING tier 1 | |
| `func_8001FD7C` | set animation now, from a frame | NON_MATCHING tier 1 | |
| `func_8001FEB8` | set animation from frame 0 | matching | |
| `func_8001FED4`/`func_8001FEFC` | set skeleton, set, radius (and model) of every slot | NON_MATCHING tier 2 | |
| `func_8001FF28` | clears the posed-frame stamps | matching | |
| `func_8001FF48` | reset | matching | |
| `func_8001FF9C` | slot 22: base reset, then reset | matching | |
| `func_8001FFC8`/`func_80020004` | set up (skeleton, set, radius / model) | matching | |
| `__12Unk_80001820` | constructor | matching | |
| `func_80020088`, `func_8002009C` (slot 23), `func_800200B0`…`func_800203DC` | accessors: set, skeleton, time/speed/blend, flags | matching | |

## TU boundary
- The vtable sits between the float literals of `func_8001F790` and those of `func_8001FC50`.
  GCC emits a vtable after the TU's ordinary functions, so either a TU ends after
  `func_8001F790` or everything from `func_8001F9DC` on is deferred inline bodies.
- Pass 3: no cut. `func_8001F790` ends at us 0x205DC (pal 0x205EC) and `func_8001F9DC` starts
  there with no gap, but every `.text` object starts 16-aligned (`docs/rom_layout.md`): a TU
  cannot start at 0x205DC. So `func_8001F9DC`…`func_800203DC` are the class's inline bodies,
  emitted after the vtable (their float literals after it, as the assembler pools them where
  the body stands). To match: an ordinary prefix (`func_8001EBF0`…`func_8001F790`), then the
  rest `inline` in reverse ROM order with the vtable emitted (`tu_EA5D0`, `tu_2B9C0`); asm
  labels on out-of-class inline definitions are emitted when the vtable is.

## Open questions
- `unkA8`/`unkC4` (whether the first/second animation keeps advancing while blending).
- The skeleton class: a `GolNameTable`-like object (vptr at 8) with a frame stamp and part
  count; its class is unknown (seg2?).

## Reported to the coordinator
- `GolModelEntity::vfunc23/vfunc24` take a slot index (`WorldNode* vfunc23(s32)`,
  `void vfunc24(s32)`): `func_8002009C`/`func_8001EBF0` are written as free functions with the
  methods' labels until the header changes (GolModelEntity has no owner this pass).
- `GolModelEntity::vfunc6` takes a `FrustumData*` (already reported in pass 1).
- `CmbModelPartData::vec1`/`vec2` are a `Vec3f` and a sphere (`Vec3f` + radius): the C copies
  them as `Vec3f` structs through casts.
- `Unk_80000FA0` (tu_11B40, W2) fields declared in `unk_80001820.h`; merge with W2's class.
