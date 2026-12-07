# src/main/nnsched — the N64 SDK sample scheduler (nnsched.c)

## Summary
- Purpose: the "kantan" demos' `nnsched.c` built with `NN_SC_PERF`: a retrace thread that
  broadcasts retrace/pre-NMI messages to a client list, an audio and a graphics thread that run
  `OSScTask`s from request queues (audio yields a running graphics task), per-frame timings.
  Nothing in the ROM calls it (the game runs libultra's `OSSched`, `N64DrawState::scheduler`);
  it is linked in unused.
- Strings: none.
- Data owned: `.data` the retrace counter, perf index/flag/pointer (`framecont`…`nnsc_perf_ptr`),
  three 0x2000-byte thread stacks (`nnScStack`, `nnScAudioStack`, `nnScGraphicsStack`), defined in the C++;
  `.bss` `nnsc_perf[4]` (`nnsc_perf`) and `nnsc_perf_inptr` (`nnsc_perf_inptr`), both static, then
  linker padding `pad/main_80079354` (12 bytes) before `pak_note_name`'s `.bss`.
- Types: `NNSched`, `NNScClient`, `NNScPerf` (`include/types/nnsched.h`, the SDK's layouts and
  names).
- Versions: identical code; pal data addresses +0xB0.
- Source: paperboy-n64 `src/nnsched.cpp` (matching).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `nnScCreateScheduler` | creates the queues, events and the three threads | none | matching | `nnScCreateScheduler` |
| `nnScEventHandler` | retrace thread: broadcasts, starts the next perf frame | thread entry | matching | `nnScEventHandler` |
| `nnScExecuteAudio` | audio thread: yields graphics, runs the audio task, resumes | thread entry | matching | `nnScExecuteAudio` |
| `nnScExecuteGraphics` | graphics thread: waits for a free framebuffer, runs, swaps | thread entry | matching | `nnScExecuteGraphics` |
| `nnScWaitTaskReady` | waits until the task's framebuffer is off screen | `nnScExecuteGraphics` | matching | `nnScWaitTaskReady` |
| `nnScEventBroadcast` | sends a message to every client | `nnScEventHandler` | matching | `nnScEventBroadcast` |
| `nnScRemoveClient` | unlinks a client | none | matching | `nnScRemoveClient` |
| `nnScAddClient` | links a client | none | matching | `nnScAddClient` |
| `nnScGetGfxMQ` | the graphics request queue | none | matching | `nnScGetGfxMQ` |
| `nnScGetAudioMQ` | the audio request queue | none | matching | `nnScGetAudioMQ` |

`nnScExecuteAudio` and `nnScExecuteGraphics` are new rows: splat had folded them into `nnScEventHandler`
(its thread loops never return).

## Open questions
- `nnScWaitTaskReady` has `nnScAddClient`/`nnScRemoveClient` inlined although the SDK defines them
  later: written as `static inline` copies, as paperboy-n64 did.

## Reported to the coordinator
- Renames (status `named`: SDK `nnsched.c`, same layout and code): the ten functions above;
  data `framecont framecont`, `nnsc_perf_index nnsc_perf_index`, `nnsc_perf_flag nnsc_perf_flag`,
  `nnsc_perf_ptr nnsc_perf_ptr`, `nnScStack nnScStack`, `nnScAudioStack nnScAudioStack`,
  `nnScGraphicsStack nnScGraphicsStack`, `nnsc_perf nnsc_perf`, `nnsc_perf_inptr nnsc_perf_inptr`.
