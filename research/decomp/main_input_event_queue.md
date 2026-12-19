# src/main/input_event_queue — InputEventQueue, a ring buffer of 16-byte entries

## Summary
- Purpose: `InputEventQueue`, a fixed-capacity FIFO of `{s32, s32, s32, u8, u8}` entries:
  `vfunc5(capacity)` allocates the buffer from heap `gInputEventQueueHeapId` (`pak_note_name` sets it), the three
  push slots append at the tail (setting none, one or both flag bytes), `pop__15InputEventQueue` pops the
  oldest, `popNewest__15InputEventQueue` takes back the newest. Its users are seg2 (`input_handler` constructs and
  sizes it; `camera_input`, `menu_input`, `player_input` push and pop): an event or command queue of the
  game code; which one is open.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""` (literal), `_vt.15InputEventQueue` (compiled). `.data` `gInputEventQueueHeapId`
  (heap id, `-1`), then `pad/main_80076174`.
- Types: `InputEventQueue`, `InputEventQueue_Base` (only places the vptr before the data; its three
  slots are the pushes), `InputEvent` in `include/types/util/input_event_queue.h`.
- Versions: identical.
- Built `-O3`, whole: every function is small, so the whole source is in reverse ROM order (`nextIndex` first, `clear` last).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `clear__15InputEventQueue` | reset head, tail, count | seg2 (4 TUs), here | matching | |
| `onRepeat__15InputEventQueueP11InputDevicell` | `vfunc3`: push, both flags set | vtable | matching | |
| `onReleased__15InputEventQueueP11InputDevicell` | `vfunc2`: push | vtable | matching | |
| `onPressed__15InputEventQueueP11InputDevicell` | `vfunc1`: push, flag 0xC set | vtable | matching | |
| `push__15InputEventQueueP11InputDevicell` | push, no flags (non-virtual) | | matching | |
| `popNewest__15InputEventQueue` | take back the newest entry | | matching | |
| `pop__15InputEventQueue` | pop the oldest entry | seg2 (3 TUs) | matching | |
| `release__15InputEventQueue` | `vfunc6`: free the buffer | vtable, destructor, `input_handler` | matching | |
| `allocate__15InputEventQueuel` | `vfunc5`: allocate `capacity` entries | vtable, `input_handler` | matching | |
| `init__15InputEventQueue` | init (the constructor's body) | constructor | matching | |
| `_._15InputEventQueue`, `__15InputEventQueue` | destructor, constructor | `input_handler` | matching | |
| `prevIndex__15InputEventQueuel`, `nextIndex__15InputEventQueuel` | previous / next index | | matching | |
| `setHeapId__15InputEventQueuel` | set the heap id (unused: `pak_note_name` writes `gInputEventQueueHeapId` directly) | | matching | |
| `isFull__15InputEventQueue`, `isEmpty__15InputEventQueue`, `isAllocated__15InputEventQueue` | full, empty, allocated | | matching | |

## Open questions
- `popNewest__15InputEventQueue`/`prevIndex__15InputEventQueuel` wrap a negative index to `capacity`, not `capacity - 1`
  (one past the end): a bug if the tail is ever at 0 when taking back (docs/game_bugs.md
  candidate, unconfirmed in use).
