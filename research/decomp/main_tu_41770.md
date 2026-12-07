# src/main/tu_41770 — InputEventQueue, a ring buffer of 16-byte entries

## Summary
- Purpose: `InputEventQueue`, a fixed-capacity FIFO of `{s32, s32, s32, u8, u8}` entries:
  `vfunc5(capacity)` allocates the buffer from heap `gInputEventQueueHeapId` (`tu_7FE0` sets it), the three
  push slots append at the tail (setting none, one or both flag bytes), `pop__15InputEventQueue` pops the
  oldest, `popNewest__15InputEventQueue` takes back the newest. Its users are seg2 (`tu_9CA70` constructs and
  sizes it; `tu_9CD20`, `tu_9E2B0`, `tu_9E530` push and pop): an event or command queue of the
  game code; which one is open.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""` (literal), `_vt.15InputEventQueue` (compiled). `.data` `gInputEventQueueHeapId`
  (heap id, `-1`; asm while `popNewest__15InputEventQueue` is a draft).
- Types: `InputEventQueue`, `InputEventQueue_Base` (only places the vptr before the data; its three
  slots are the pushes), `InputEvent` in `include/types/util/input_event_queue.h`.
- Versions: identical.
- Emission: all ordinary; the vtable (key function `vfunc1`) comes after the `""`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `clear__15InputEventQueue` | reset head, tail, count | seg2 (4 TUs), here | matching | |
| `onRepeat__15InputEventQueueP11InputDevicell` | `vfunc3`: push, both flags set | vtable | matching | |
| `onReleased__15InputEventQueueP11InputDevicell` | `vfunc2`: push | vtable | matching | |
| `onPressed__15InputEventQueueP11InputDevicell` | `vfunc1`: push, flag 0xC set | vtable | matching | |
| `push__15InputEventQueueP11InputDevicell` | push, no flags (non-virtual) | | matching | |
| `popNewest__15InputEventQueue` | take back the newest entry | | NON_MATCHING tier 1 | |
| `pop__15InputEventQueue` | pop the oldest entry | seg2 (3 TUs) | matching | |
| `release__15InputEventQueue` | `vfunc6`: free the buffer | vtable, destructor, `tu_9CA70` | matching | |
| `allocate__15InputEventQueuel` | `vfunc5`: allocate `capacity` entries | vtable, `tu_9CA70` | matching | |
| `init__15InputEventQueue` | init (the constructor's body) | constructor | matching | |
| `_._15InputEventQueue`, `__15InputEventQueue` | destructor, constructor | `tu_9CA70` | matching | |
| `prevIndex__15InputEventQueuel`, `nextIndex__15InputEventQueuel` | previous / next index | | matching | |
| `setHeapId__15InputEventQueuel` | set the heap id (unused: `tu_7FE0` writes `gInputEventQueueHeapId` directly) | | matching | |
| `isFull__15InputEventQueue`, `isEmpty__15InputEventQueue`, `isAllocated__15InputEventQueue` | full, empty, allocated | | matching | |

## Open questions
- `popNewest__15InputEventQueue`/`prevIndex__15InputEventQueuel` wrap a negative index to `capacity`, not `capacity - 1`
  (one past the end): a bug if the tail is ever at 0 when taking back (docs/game_bugs.md
  candidate, unconfirmed in use).
