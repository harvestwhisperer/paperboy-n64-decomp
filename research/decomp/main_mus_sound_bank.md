# src/main/mus_sound_bank — MusSoundBank, a sound bank

## Summary
- Purpose: a libmus sound-effect bank (0x1B24 bytes, paperboy-n64 `Node2`): `vfunc1(name)` loads
  `<name>.ptr` (pointer bank), `<name>.bfx` (effect bank) and `<name>.wbk` (wave bank, left in
  ROM: `getRomAddress__7RomFile` returns its address) and initialises them in libmus
  (`MusPtrBankInitialize`, `MusFxBankInitialize`, `MusFxBankSetPtrBank`,
  `MusFxBankNumberOfEffects`). It owns 48 pooled voices (`MusSoundVoice`, fire-and-forget:
  `vfunc5`), 48 pooled positioned sounds (`MusSoundSource`: `vfunc8(effect, pos, min, max,
  volume, pitch)`), and lists of allocated ones (`vfunc6`/`vfunc7`, `vfunc9`/`vfunc10`).
  `update__12MusSoundBankP13SoundListener(listeners)` (called each frame by the player, `MusAudioDriver::vfunc13`) polls
  everything (`poll__12MusSoundBank`, releasing finished pooled sounds) and updates the positioned
  ones for the listeners; `pause__12MusSoundBank`/`resume__12MusSoundBank` pause/resume.
- Strings: `".ptr"`, `".bfx"`, `".wbk"` (the bank file suffixes), `""` (assert).
- Data owned: `.rodata` the strings, `_vt.12MusSoundBank`, the local copy of
  `_vt.12Unk_80000AE0` (`D_80004168`, static); `.data` `gSoundBankHeapId` (heap id, -1; set by
  `MusSoundBank_SetHeapId`), then zeros (`pad/main_80074144`). The TU carries every section now.
- Types: `MusSoundBank`, `SoundBank` in `include/types/audio.h`.
- Versions: identical.
- Matching notes: the loops only come out unrotated (test at the top, `j` back) when their body
  calls an inline function; the ROM inlines accessors of the other classes here (`setBank`,
  `inUse`, `resume`/`pause`/`poll` of `MusSoundSource`, `setPos`/`setDistances`/`setPitch` of
  `SoundSource`), which the TU has as file-local inline copies (their out-of-line bodies are in
  `mus_sound_voice`, `mus_sound_source`, `sound_source`; the original headers probably defined them inline under
  `#pragma interface`). The extension copy is `memcpy(ext, ".ptr", 4); ext[4] = '\0';`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__12MusSoundBankPCc` | `vfunc1(name)`: load the banks | vtable | matching | |
| `unload__12MusSoundBank` | `vfunc2`: stop and free everything | vtable, destructor | matching | |
| `playEffectAt__12MusSoundBanklP5Vec3fffff` | `vfunc8`: play a positioned effect once | vtable | matching | |
| `poll__12MusSoundBank` | poll, release finished pooled sounds | `update__12MusSoundBankP13SoundListener` | matching | |
| `update__12MusSoundBankP13SoundListener` | update for the listeners | `MusAudioDriver::vfunc13` | matching | |
| `pause__12MusSoundBank` | pause | `MusAudioDriver::vfunc3` | matching | |
| `getDriver__12MusSoundBank` | `vfunc11`: owner (the player) | voices, sources | matching | |
| `resume__12MusSoundBank` | resume | `MusAudioDriver::vfunc4` | matching | |
| `destroySource__12MusSoundBankP14MusSoundSource` | `vfunc10`: delete a positioned sound | vtable | matching | |
| `createSource__12MusSoundBankl` | `vfunc9(effect)`: new positioned sound | vtable | matching | |
| `destroyVoice__12MusSoundBankP13MusSoundVoice` | `vfunc7`: delete a voice | vtable | matching | |
| `createVoice__12MusSoundBankl` | `vfunc6(effect)`: new voice | vtable | matching | |
| `playEffect__12MusSoundBankl` | `vfunc5(effect)`: play an effect once | vtable | matching | |
| `MusSoundBank_SetHeapId` | set heap id `gSoundBankHeapId` | `pak_note_name` | matching | |
| `getEffectCount__12MusSoundBank`, `isLoaded__12MusSoundBank` | `vfunc4` effect count, `vfunc3` loaded? | vtable | matching | |
| `clear__12MusSoundBank` | clear fields | constructor | matching | |
| `_._12MusSoundBank`, `__12MusSoundBank` | destructor (`vfunc2`, pools), constructor | | matching | |
| `getFxBank__12MusSoundBank`…`getNext__12MusSoundBank` | fx bank, ptr bank, owner, set owner, set/get next | | matching | |
| `func_8003FB6C` | local copy of `GolFile`'s destructor | `vfunc1` | matching (compiler-made) | |

## Open questions
- Who sets `owner`/`next` (`setOwner__12MusSoundBankP14MusAudioDriver`/`setNext__12MusSoundBankP12MusSoundBank`): the player's `vfunc7` writes the
  fields directly.
