# src/seg2/forward_motion — ForwardMotion, the roll behaviour

## Summary
- Purpose: an `MotionState` (kind 0x3C) whose object rolls along the ground at the speed it
  got on start (key 0x32, along its direction): on the ground it stands on the ground's normal,
  unless that is steeper than 60 degrees (then it steps back by three times its last step, up
  to five times) or `unk70->unk98` has 0x2000; in the air it falls (-16).
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`sForwardMotionUp`, a stub while vfunc4 is
  parked), vfunc4's literals, `_vt.13ForwardMotion` (vtable, compiled).
- Types: `ForwardMotion` (`include/types/forward_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__13ForwardMotionl` | vfunc4: rolls | vtable | NON_MATCHING tier 3 (0x470 vs 0x494) | |
| `_._13ForwardMotion` | destructor | | matching (`.set` alias) | `_._13ForwardMotion` |
| `__13ForwardMotion` | constructor (kind 0x3C) | motion_state_factory | matching (asm label) | `__13ForwardMotion` |
| `begin__13ForwardMotion` | vfunc3: sets off at key 0x32's speed | vtable | matching (static inline `vec3_scale`) | |

## Reported to the coordinator
- Renames (auto): `_vt.13ForwardMotion -> _vt.13ForwardMotion`, `_._13ForwardMotion -> _._13ForwardMotion`,
  `__13ForwardMotion -> __13ForwardMotion`.
- Borrowed `GameObject_Sub` (what `GameObject::unk70` points to): `u16 unk98` at 0x98.
