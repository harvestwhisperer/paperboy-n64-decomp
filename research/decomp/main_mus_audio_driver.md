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
- Data owned: `.rodata` the strings, the local copy of `_vt.12Unk_80000AE0` (`D_80003DB0`,
  from `init`'s file object), `_vt.14MusAudioDriver`;
  `.data` heap id `gAudioDriverHeapId` (`gMusicBankHeapId` is mus_music_bank's), the thread flag `gAudioThreadStarted`, the two scheduler
  messages `gAudioSyncReplyMsg`/`gAudioSyncRequestMsg`; `.bss` the thread, its stack and message queues.
- Types: `MusAudioDriver`, `MusSoundBank`(+`_Base`), `SoundListener` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `init__14MusAudioDriverl` | `vfunc1(channels)`: load banks, `MusInitialize`, start the thread | matching |
| `shutdown__14MusAudioDriver` | `vfunc2`: stop, free lists and banks | matching |
| `MusAudioDriver_ThreadMain` | audio thread | matching |
| `MusAudioDriver_SetHeapId` | set heap id `gAudioDriverHeapId` | matching |
| `syncAudioThread__14MusAudioDriver` | sync with the audio thread | matching |
| `update__14MusAudioDriverl` | `vfunc13`: update every `MusSoundBank` | matching |
| `resumeAll__14MusAudioDriver` | `vfunc4`: pause all | matching |
| `pauseAll__14MusAudioDriver` | `vfunc3`: resume all | matching |
| `destroyListener__14MusAudioDriverP13SoundListener` | `vfunc10(l)`: deactivate, unlink and delete a listener (`SoundListener`) | matching |
| `createListener__14MusAudioDriver` | `vfunc9`: new listener `SoundListener` | matching |
| `destroySoundBank__14MusAudioDriverP12MusSoundBank` | `vfunc8(node)`: unlink and delete an `MusSoundBank` | matching |
| `createSoundBank__14MusAudioDriver` | `vfunc7`: new `MusSoundBank`, push on `unk6C` | matching |
| `destroyMusicBank__14MusAudioDriverP12MusMusicBank` | `vfunc6(group)`: unlink and delete a music group | matching |
| `createMusicBank__14MusAudioDriver` | `vfunc5`: new music group, push on `unk68` | matching |
| `clear__14MusAudioDriver` | clears the fields | matching |
| `_._14MusAudioDriver` | destructor (`vfunc2`) | matching (was asm in paperboy-n64) |
| `__14MusAudioDriver` | constructor | matching |
| `func_8003DCA4` | local copy of `GolFile`'s implicit destructor (with `init`'s local `GolFile`) | matching |
| `isPaused__14MusAudioDriver` | `unk70` (paused) | matching |
| `getChannelCount__14MusAudioDriver` | channel count | matching |
| `setScheduler__14MusAudioDriverPv` | set the scheduler | matching |

## Notes
- Pass 2: `vfunc1` takes the channel count (`GameMusic::open__9GameMusicl` passes its argument
  on), `vfunc8` the node, `vfunc10`/`vfunc11`/`vfunc12` a listener (`AudioDriver`).
- The unlink loops match the shape `cur = prev->next; while (1) { if (cur == NULL) break; ... }`
  (a `for` loop is rotated: `bnez` back instead of the ROM's `j` to the test).
- Built `-O3` (pass 15), whole: `init`, `shutdown` and `MusAudioDriver_ThreadMain` in place, the rest the reversed tail.
  `func_8003DCA4` is `_._7GolFile`, the local copy for `init`'s `GolFile file`. Its place between the accessors and the
  constructor, and its vtable (`D_80003DB0`) ahead of `_vt.14MusAudioDriver`, say that `gol_stream.h` was included after
  `MusAudioDriver` and the three accessors (probably in-class bodies). `audio.h` no longer includes it.
- `"genmidi.ptr"` before `""`: `init` is ahead of the `create*` methods in the source.
- The order of `init`'s config stores: those through `$v0` keep theirs, the others float to the end; the place of `li $s5, 1`
  and of the four loads gave the rest (`syn_retraceCount` between `syn_rsp_cmds` and `syn_num_dma_bufs`).
- `osCreateThread` gets the start of the stack array, not its end (as in the ROM).
- Pass 15: the `delete` methods copy their argument after its `NULL` test: probably a parameter of the base type
  (`SoundBank*`, `MusicBank*`) cast to the derived one.
