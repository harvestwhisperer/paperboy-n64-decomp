# src/main/tu_7660 — the N64 SDK sample scheduler (nnsched.c)

## Summary
- Purpose: the "kantan" demos' `nnsched.c` built with `NN_SC_PERF`: a retrace thread that
  broadcasts retrace/pre-NMI messages to a client list, an audio and a graphics thread that run
  `OSScTask`s from request queues (audio yields a running graphics task), per-frame timings.
  Nothing in the ROM calls it (the game runs libultra's `OSSched`, `Unk_800025D0::scheduler`);
  it is linked in unused.
- Strings: none.
- Data owned: `.data` the retrace counter, perf index/flag/pointer (`D_80064470`…`D_8006447C`),
  three 0x2000-byte thread stacks (`D_80064480`, `D_80066480`, `D_80068480`), defined in the C++;
  `.bss` `nnsc_perf[4]` (`D_80078EF0`) and `nnsc_perf_inptr` (`D_80079350`), both static, then
  linker padding `pad/main_80079354` (12 bytes) before `tu_7FE0`'s `.bss`.
- Types: `NNSched`, `NNScClient`, `NNScPerf` (`include/types/nnsched.h`, the SDK's layouts and
  names).
- Versions: identical code; pal data addresses +0xB0.
- Source: paperboy-n64 `src/nnsched.cpp` (matching).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80006A60` | creates the queues, events and the three threads | none | matching | `nnScCreateScheduler` |
| `func_80006C10` | retrace thread: broadcasts, starts the next perf frame | thread entry | matching | `nnScEventHandler` |
| `func_80006D50` | audio thread: yields graphics, runs the audio task, resumes | thread entry | matching | `nnScExecuteAudio` |
| `func_80006F50` | graphics thread: waits for a free framebuffer, runs, swaps | thread entry | matching | `nnScExecuteGraphics` |
| `func_8000717C` | waits until the task's framebuffer is off screen | `func_80006F50` | matching | `nnScWaitTaskReady` |
| `func_80007294` | sends a message to every client | `func_80006C10` | matching | `nnScEventBroadcast` |
| `func_800072E0` | unlinks a client | none | matching | `nnScRemoveClient` |
| `func_80007370` | links a client | none | matching | `nnScAddClient` |
| `func_800073C8` | the graphics request queue | none | matching | `nnScGetGfxMQ` |
| `func_800073D0` | the audio request queue | none | matching | `nnScGetAudioMQ` |

`func_80006D50` and `func_80006F50` are new rows: splat had folded them into `func_80006C10`
(its thread loops never return).

## Open questions
- `func_8000717C` has `nnScAddClient`/`nnScRemoveClient` inlined although the SDK defines them
  later: written as `static inline` copies, as paperboy-n64 did.

## Reported to the coordinator
- Renames (status `named`: SDK `nnsched.c`, same layout and code): the ten functions above;
  data `D_80064470 framecont`, `D_80064474 nnsc_perf_index`, `D_80064478 nnsc_perf_flag`,
  `D_8006447C nnsc_perf_ptr`, `D_80064480 nnScStack`, `D_80066480 nnScAudioStack`,
  `D_80068480 nnScGraphicsStack`, `D_80078EF0 nnsc_perf`, `D_80079350 nnsc_perf_inptr`.
