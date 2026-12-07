# src/seg2/demo_recording — DemoRecording, a cursor over entries of pooled pairs

## Summary
- Purpose: `DemoRecording` (0x30 bytes): `count` entries (`DemoFrame`, 0x18 bytes) walked by
  a cursor `cur` (with a repeat counter `sub` against each entry's `unkC`, and a `done` flag set
  three entries before the end), each holding a run of 8-byte pairs (`DemoEvent`) carved from
  a pool in the last-constructed instance, `gDemoRecording`. Built by game_session (`create__11GameSessionPCcl`,
  which deletes it in `destroy__11GameSession`), filled by the reader `Dmb_Read` (dmb_reader:
  `allocate__13DemoRecordingll` sizes it, `addEvent__9DemoFramell` appends pairs), walked by player_input and game_session_frame.
- Data owned: `.data` `gDemoRecording` (pointer, 4 bytes) then zero padding (`pad/seg2_801272E4`).
- Types: `include/types/demo_recording.h` (`#pragma interface`; this TU is its
  `#pragma implementation`): the element classes' members are in-class-style inline bodies,
  inlined here (`addEvent__13DemoRecordingll` is `entries[cur].func_800CB5CC`, `release__13DemoRecording` inlines
  `release__9DemoFrame`, `new[]`/`delete[]` inline the constructors and empty destructors) and emitted
  at the end of the TU in reverse order, where dmb_reader and player_input call them.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `release__13DemoRecording` | releases every entry's pairs, deletes both arrays, clears | game_session | matching | |
| `addEvent__13DemoRecordingll` | appends a pair to the current entry | player_input | matching | |
| `setStick__13DemoRecordingPf` | sets the current entry's two floats | none | matching | |
| `recordFrame__13DemoRecording` | empty | game_session_frame | matching | |
| `setHeader__13DemoRecordingll` | sets `unk28`, `unk2C` | dmb_reader | matching | |
| `advance__13DemoRecording` | advance: repeat the entry `unkC` times, then the next (sets `done` near the end) | game_session_frame | matching | |
| `getFrame__13DemoRecording` | current entry or NULL past the end | player_input | matching | |
| `finish__13DemoRecording` | `done = 1` | player_input | matching | |
| `isFinished__13DemoRecording` | `done` | game_session_frame | matching | |
| `framesDiffer__13DemoRecordingll` | do entries a and b differ (either has pairs, or the floats differ) | none | matching | |
| `rewind__13DemoRecording` | rewinds every entry's cursor, `cur = 0` | dmb_reader | matching | |
| `freeEvents__13DemoRecordingP9DemoEventl` | pool free: empty | here | matching | |
| `allocEvents__13DemoRecordingl` | pool alloc of n pairs | here | matching | |
| `allocate__13DemoRecordingll` | allocates `count` entries and a pool of `poolSize` pairs | dmb_reader | matching | |
| `clearFinished__13DemoRecording` | `done = 0` | game_session | matching | |
| `_._13DemoRecording` | destructor (clears `gDemoRecording`) | game_session | matching (alias) | `_._13DemoRecording` |
| `__13DemoRecording` | constructor (asm label), sets `gDemoRecording` | game_session | matching | `__13DemoRecording` |
| `addEvent__9DemoFramell` | entry: append a pair | dmb_reader | matching | |
| `nextEvent__9DemoFrame` | entry: next pair or NULL | player_input | matching | |
| `rewind__9DemoFrame` | entry: rewind | here | matching | |
| `release__9DemoFrame` | entry: give the pairs back, clear | here | matching | |
| `func_800CB6E4` | entry: empty | none | matching | |
| `_._9DemoFrame` | entry destructor | none | matching (alias) | `_._9DemoFrame` |
| `__9DemoFrame` | entry constructor (asm label) | inlined in `new[]` | matching | `__9DemoFrame` |
| `_._9DemoEvent` | pair destructor | none | matching (alias) | `_._9DemoEvent` |
| `__9DemoEvent` | pair constructor (asm label): `-1, 0` | inlined in `new[]` | matching | `__9DemoEvent` |

## Open questions
- The entry constructor zeroes its two floats by a count-down loop, the shape of the compiler's
  array-of-objects initialisation; written here as an explicit loop.

## Reported to the coordinator
- Renames: `_._13DemoRecording _._13DemoRecording`, `_._9DemoFrame _._9DemoFrame`,
  `_._9DemoEvent _._9DemoEvent` (then drop the `.set` aliases at the end of the TU).
  The two element destructors are deferred inline bodies, so they can't be parked: the TU
  defines the atlas names as aliases of the compiler's.
