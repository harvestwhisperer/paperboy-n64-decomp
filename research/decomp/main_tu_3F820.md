# src/main/tu_3F820 — Unk_80004100, a sound bank

## Summary
- Purpose: a libmus sound-effect bank (0x1B24 bytes, paperboy-n64 `Node2`): `vfunc1(name)` loads
  `<name>.ptr` (pointer bank), `<name>.bfx` (effect bank) and `<name>.wbk` (wave bank, left in
  ROM: `func_80048D60` returns its address) and initialises them in libmus
  (`MusPtrBankInitialize`, `MusFxBankInitialize`, `MusFxBankSetPtrBank`,
  `MusFxBankNumberOfEffects`). It owns 48 pooled voices (`Unk_800041F0`, fire-and-forget:
  `vfunc5`), 48 pooled positioned sounds (`Unk_80004090`: `vfunc8(effect, pos, min, max,
  volume, pitch)`), and lists of allocated ones (`vfunc6`/`vfunc7`, `vfunc9`/`vfunc10`).
  `func_8003F388(listeners)` (called each frame by the player, `Unk_80003E38::vfunc13`) polls
  everything (`func_8003F1EC`, releasing finished pooled sounds) and updates the positioned
  ones for the listeners; `func_8003F4AC`/`func_8003F5E0` pause/resume.
- Strings: `".ptr"`, `".bfx"`, `".wbk"` (the bank file suffixes), `""` (assert).
- Data owned: `.rodata` the strings, `_vt.12Unk_80004100`, the local copy of
  `_vt.12Unk_80000AE0` (`D_80004168`, static); `.data` `D_80074140` (heap id, -1; set by
  `func_8003F97C`), then zeros (`pad/main_80074144`). The TU carries every section now.
- Types: `Unk_80004100`, `Unk_80004100_Base` in `include/types/audio.h`.
- Versions: identical.
- Matching notes: the loops only come out unrotated (test at the top, `j` back) when their body
  calls an inline function; the ROM inlines accessors of the other classes here (`setBank`,
  `inUse`, `resume`/`pause`/`poll` of `Unk_80004090`, `setPos`/`setDistances`/`setPitch` of
  `Unk_80003CE8`), which the TU has as file-local inline copies (their out-of-line bodies are in
  `tu_40790`, `tu_3F580`, `tu_3D640`; the original headers probably defined them inline under
  `#pragma interface`). The extension copy is `memcpy(ext, ".ptr", 4); ext[4] = '\0';`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003EC20` | `vfunc1(name)`: load the banks | vtable | matching | |
| `func_8003EF28` | `vfunc2`: stop and free everything | vtable, destructor | matching | |
| `func_8003F094` | `vfunc8`: play a positioned effect once | vtable | matching | |
| `func_8003F1EC` | poll, release finished pooled sounds | `func_8003F388` | matching | |
| `func_8003F388` | update for the listeners | `Unk_80003E38::vfunc13` | matching | |
| `func_8003F4AC` | pause | `Unk_80003E38::vfunc3` | matching | |
| `func_8003F5D4` | `vfunc11`: owner (the player) | voices, sources | matching | |
| `func_8003F5E0` | resume | `Unk_80003E38::vfunc4` | matching | |
| `func_8003F648` | `vfunc10`: delete a positioned sound | vtable | matching | |
| `func_8003F6D0` | `vfunc9(effect)`: new positioned sound | vtable | matching | |
| `func_8003F78C` | `vfunc7`: delete a voice | vtable | matching | |
| `func_8003F814` | `vfunc6(effect)`: new voice | vtable | matching | |
| `func_8003F8D8` | `vfunc5(effect)`: play an effect once | vtable | matching | |
| `func_8003F97C` | set heap id `D_80074140` | `tu_7FE0` | matching | |
| `func_8003F988`, `func_8003F994` | `vfunc4` effect count, `vfunc3` loaded? | vtable | matching | |
| `func_8003F9A0` | clear fields | constructor | matching | |
| `_._12Unk_80004100`, `__12Unk_80004100` | destructor (`vfunc2`, pools), constructor | | matching | |
| `func_8003FB2C`…`func_8003FB60` | fx bank, ptr bank, owner, set owner, set/get next | | matching | |
| `func_8003FB6C` | local copy of `Unk_80000AE0`'s destructor | `vfunc1` | matching (compiler-made) | |

## Open questions
- Who sets `owner`/`next` (`func_8003FB50`/`func_8003FB58`): the player's `vfunc7` writes the
  fields directly.
