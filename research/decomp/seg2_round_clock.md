# src/seg2/round_clock — the round's clock and timed events (RoundClock)

## Summary
- Purpose: `RoundClock` (0x1C64 bytes, no vtable; constructor `__10RoundClock`, one instance
  `gRoundClock`, also the game session's `unk28`): the round's time limit and time left in
  seconds, the elapsed time in ms (a sixth while `slow` lasts: `startSlowTime__10RoundClockUl`/`endSlowTime__10RoundClock`
  tell `gGameObjectManager`), the frame rate over the last 15 frames (`updateFrameRate__10RoundClockl`, `rate` clamped to
  0.5..1.5), and a queue of 0x100 timed events (`TimedEvent`, 0x1C bytes: id, time, repeat,
  period, kind, next, arg), sorted by time in `active`, unused ones in `free`; due events go to
  `handleEvent__14ScriptedObjectl(arg, kind)` (scripted_object). `update__10RoundClockUl` is the per-frame update: warning calls
  on the player (`vfunc44(0xD8)` at 30 s, `0xA1` in the last 6 s) and the round's end
  (`endRound__10RoundClock`: best grade into `GameSubContext::unk98[level].unk140`, the player's
  reaction 0/0x32/0x4B/0x64 through `setRoundResult__6Playerl`, then `startEnding__10RoundClock` stops the clock).
  `SpanTimer_Now`..`SpanTimer_Reset` are free span timers on `osGetTime` (`gSpanTimerTotal`..`E8`).
- Strings: none. Floats: 1.0 (reset), 2^32 and 0.001 (update), 15e6, 30, 0.5, 1.5 (frame rate),
  1.0 (constructor), then two junk words (`pad/` after the object).
- Data owned (defined in the C): `gRoundClock` (the instance), `D_801274D4` (15, read by nothing), `gFrameTimeIndex`,
  `gLastFrameTime`, the span timers (`gSpanTimerTotal`..`gSpanTimerCount`), `gFrameTimes` (15 frame times); `pad/seg2_80127528`
  after it.
- Built `-O3`, whole. `TimedEvent`'s members are ordinary functions, first in the source. `reset` is in place because
  it reads the level's kind through an inline getter (221 insns created, limit 216).
- Types: `RoundClock`, `TimedEvent` in `include/types/round_clock.h`.
  Pass 3's forward-declared `Unk_800B49A4` is this class: `D_800B49A4` is the constructor's 1.0f,
  not a vtable.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `reset__10RoundClock` | reset for the current level | game_session | matching | |
| `endRound__10RoundClock` | end of the round | game_sub_context, update | matching | |
| `update__10RoundClockUl` | per-frame update | game_session_frame | matching | |
| `updateFrameRate__10RoundClockl` | frame rate | game_session_frame | matching | |
| `reschedule__10RoundClockP10TimedEventl` | reschedule an event | scripted_object | matching | |
| `SpanTimer_Now`..`SpanTimer_Reset` | span timers (free functions) | none | matching | |
| `addSecondsWhileRunning__10RoundClockl` | add seconds while running | scripted_object, player | matching | |
| `onRoundEnd__10RoundClock`, `CF5C0`, `CF5FC`, `CF708` | empty | | matching | |
| `warnLastSeconds__10RoundClock`, `warnThirtySeconds__10RoundClock` | player warnings 0xA1 / 0xD8 | update | matching | |
| `stop__10RoundClock` | stop | | matching | |
| `startEnding__10RoundClock` | stop the clock (limit = time taken) | end of round, game_session_clock | matching | |
| `unqueue__10RoundClockP10TimedEvent` | unqueue an event | | matching | |
| `fireDueEvents__10RoundClockUl` | fire due events | update | matching | |
| `cancel__10RoundClockP10TimedEvent`, `CF8A8`, `CF8DC`, `CF9B0`, `CF9CC` | cancel, find, queue, alloc, free | scripted_object | matching | |
| `endSlowTime__10RoundClock`, `startSlowTime__10RoundClockUl` | end / start slow time | player | matching | |
| `addSeconds__10RoundClockl`, `addSubscriberTime__10RoundClock` | add seconds; add per gRoute unkB05 | house_events, game_session | matching | |
| `setPaused__10RoundClockl` | set GameSubContext::unk5CC and gInputRouter | many | matching | |
| `isPaused__10RoundClock` | get unk5CC (static) | many | matching | |
| `_._10RoundClock` | destructor | game_session | matching (alias) | `_._10RoundClock` |
| `__10RoundClock` | constructor | game_session | matching | `__10RoundClock` |
| `copy__10TimedEventP10TimedEvent`, `CFC58`, `CFC7C` | event copy, destructor, constructor (inline) | object_table, scripted_object | matching (aliases) | `copy__10TimedEventP10TimedEvent`, `_._10TimedEvent`, `__10TimedEvent` |

## Open questions
- `startEnding__10RoundClock` takes no argument but game_session_clock passes the session in `$a1`: the class declares
  both forms under one asm label.
- `GameSubContext::unk5DC` is the current level (`LevelInfo*`; cast in the update);
  `LevelRecord::unk140` is compared signed (cast).

## Reported to the coordinator
- Renames: see the table (aliases in the C until then).
- `Unk_800B49A4` -> `RoundClock` (the session's `unk28`, `gRoundClock`).
