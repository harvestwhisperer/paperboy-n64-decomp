# src/seg2/tu_B48D0 — the `.OBB` holder's 12-byte element

## Summary
- Purpose: `BehaviorState` (12 bytes): two words the `.OBB` loader sets with
  `set__13BehaviorStatell` (tu_8D9F0); the second is 0x27 (none) when built. Element of
  `ObjectBehavior::unk8` (tu_B38C0).
- Strings, data: none.
- Types: `include/types/behavior_state.h` (new).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._13BehaviorState` | destructor (empty) | tu_B38C0 `freeAll__14ObjectBehavior` | NON_MATCHING tier 1: matches; needs its atlas name | `_._13BehaviorState` |
| `__13BehaviorState` | constructor | tu_B38C0 `allocBehaviorStates__14ObjectBehaviorUl` | matching | `__13BehaviorState` |
| `release__13BehaviorState` | empty (called on each element before freeing) | tu_B38C0 | matching | |
| `set__13BehaviorStatell` | set the two words | tu_8D9F0 | matching | |

## Reported to the coordinator
- Renames: `_._13BehaviorState _._13BehaviorState auto`, `__13BehaviorState __13BehaviorState auto`.
