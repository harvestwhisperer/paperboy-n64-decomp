# src/main/mus_audio_driver — MusAudioDriver, the libmus music player (paperboy-n64 `StructWWBase`)

## Summary
- Purpose: the game's wrapper around libmus. `vfunc1` loads `genmidi.ptr`/`genmidi.wbk` from
  ROM, sizes the audio heap from the largest free block of heap `gAudioDriverHeapId`, fills a
  `musConfig` and calls `MusInitialize`, then (once) adds a scheduler client and starts the
  audio thread `MusAudioDriver_ThreadMain` (waits for retrace/pre-NMI/0x63 messages; `syncAudioThread__14MusAudioDriver` posts
  0x63 and waits for the next retrace). It keeps two lists: music groups (`MusMusicBank`,
  `unk68`) and `MusSoundBank` nodes (`unk6C`), with create/destroy virtuals; `vfunc2` stops all
  music and frees everything.
- Strings: `"genmidi.ptr"`, `"genmidi.wbk"` (libmus pointer and wave banks), `""` (assert).
  They stay `INCLUDE_RODATA` (used by the asm `vfunc1`); the C names `D_80003D9C` for `""`.
- Data owned: `.rodata` the strings, the local copy of `_vt.12Unk_80000AE0` (`D_80003DB0`,
  from `vfunc1`'s file object; stays asm with it), `_vt.14MusAudioDriver` (compiled now);
  `.data` heap ids `gAudioDriverHeapId`, `gMusicBankHeapId`, the thread flag `gAudioThreadStarted`, the two scheduler
  messages `gAudioSyncReplyMsg`/`gAudioSyncRequestMsg`; `.bss` the thread, its stack and message queues.
- Types: `MusAudioDriver`, `MusSoundBank`(+`_Base`), `SoundListener` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `init__14MusAudioDriverl` | `vfunc1(channels)`: load banks, `MusInitialize`, start the thread | NON_MATCHING tier 1 (scheduling of four loads) |
| `shutdown__14MusAudioDriver` | `vfunc2`: stop, free lists and banks | matching |
| `MusAudioDriver_ThreadMain` | audio thread | matching |
| `MusAudioDriver_SetHeapId` | set heap id `gAudioDriverHeapId` | matching |
| `syncAudioThread__14MusAudioDriver` | sync with the audio thread | matching |
| `update__14MusAudioDriver` | `vfunc13`: update every `MusSoundBank` | matching |
| `resumeAll__14MusAudioDriver` | `vfunc4`: pause all | matching |
| `pauseAll__14MusAudioDriver` | `vfunc3`: resume all | matching |
| `destroyListener__14MusAudioDriverP13SoundListener` | `vfunc10(l)`: deactivate, unlink and delete a listener (`SoundListener`) | matching |
| `createListener__14MusAudioDriver` | `vfunc9`: new listener `SoundListener` | matching |
| `destroySoundBank__14MusAudioDriverP12MusSoundBank` | `vfunc8(node)`: unlink and delete an `MusSoundBank` | NON_MATCHING tier 1 (argument copy placement) |
| `createSoundBank__14MusAudioDriver` | `vfunc7`: new `MusSoundBank`, push on `unk6C` | matching |
| `destroyMusicBank__14MusAudioDriverP12MusMusicBank` | `vfunc6(group)`: unlink and delete a music group | NON_MATCHING tier 1 (argument copy placement) |
| `createMusicBank__14MusAudioDriver` | `vfunc5`: new music group, push on `unk68` | matching |
| `MusAudioDriver_Clear` | clears the fields | matching |
| `_._14MusAudioDriver` | destructor (`vfunc2`) | matching (was asm in paperboy-n64) |
| `__14MusAudioDriver` | constructor | matching |
| `func_8003DCA4` | local copy of `GolFile`'s implicit destructor (with `init`'s local `GolFile`) | NON_MATCHING tier 1 (emitted with init's draft, after the vtables) |
| `MusAudioDriver_IsPaused` | `unk70` (paused) | matching |
| `MusAudioDriver_GetChannelCount` | channel count | matching |
| `MusAudioDriver_SetScheduler` | set the scheduler | matching |

## Notes
- Pass 2: `vfunc1` takes the channel count (`GameMusic::open__9GameMusicl` passes its argument
  on), `vfunc8` the node, `vfunc10`/`vfunc11`/`vfunc12` a listener (`AudioDriver`).
- The unlink loops match the shape `cur = prev->next; while (1) { if (cur == NULL) break; ... }`
  (a `for` loop is rotated: `bnez` back instead of the ROM's `j` to the test).
- `func_8003DCA4` is `_._7GolFile` (proposed name; scope static): the compiler emits it, with the
  local vtable copy `D_80003DB0` (`_vt.7GolFile`), for `init`'s `GolFile file`. It sits before
  `MusAudioDriver_IsPaused`..`SetScheduler`, so those three are likely the TU's deferred inline
  tail (`#pragma implementation`), with the local copy ahead of them.
