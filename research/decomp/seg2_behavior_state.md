# src/seg2/behavior_state — the `.OBB` holder's 12-byte element

## Summary
- Purpose: `BehaviorState` (12 bytes): two words the `.OBB` loader sets with
  `set__13BehaviorStatell` (obb_loader); the second is 0x27 (none) when built. Element of
  `ObjectBehavior::unk8` (object_table).
- Strings, data: none.
- Types: `include/types/behavior_state.h` (new).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._13BehaviorState` | destructor (empty) | object_table `freeAll__14ObjectBehavior` | NON_MATCHING tier 1: matches; needs its atlas name | `_._13BehaviorState` |
| `__13BehaviorState` | constructor | object_table `allocBehaviorStates__14ObjectBehaviorUl` | matching | `__13BehaviorState` |
| `release__13BehaviorState` | empty (called on each element before freeing) | object_table | matching | |
| `set__13BehaviorStatell` | set the two words | obb_loader | matching | |

## Reported to the coordinator
- Renames: `_._13BehaviorState _._13BehaviorState auto`, `__13BehaviorState __13BehaviorState auto`.
