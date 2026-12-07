# Candidate TUs after the review pass: decisions

The 12 `candidate` TUs left by the review pass (`batch_*.md`), plus three hidden boundaries that
`tools/sect_junk.py` found once labels running into junk were split (`tu_B00E0`, `tu_B1680`,
`tu_EDB10`) and one that moving a vtable to its methods' TU exposed (`tu_3D640`). Rule: a cut
needs section evidence (junk or zero padding that only a boundary explains, or `open+`) plus a
semantic reason with nothing against it; a cut that only semantics support is not made, and the
TU's notes keep it.

Tool changes behind these decisions:

- `tools/sect_junk.py` also finds junk that ends inside a splat label (13 labels split with
  `--apply`: vtables such as `_vt.9MenuInput`, `_vt.11UiModelItem`, `_vt.16GolSurfaceDevice` that ran on into the next
  object), and skips real version differences (`gPakCheckActionTable`…`gPreGameActionTable`, 110 → 112;
  `sViModeTable`, a small-integer table).
- `tools/tu_owner.py`: a table of function pointers goes with the TU of the functions only it holds
  (a vtable is emitted with its class's methods; a constructor elsewhere only refers to it), and a
  TU change right after junk is preferred. This moved `_vt.15MovieLightEvent` to `tu_108580`, `_vt.9MenuInput` to
  `tu_9E2B0`, and the `.data` tables `gHeadlineDb`…`gUiCommandHandlers` to `tu_9FDA0`.
- `tools/tu_scan.py`: a vtable counts as used by the functions only it holds, so a cut through a
  class's vtable is infeasible.

## Cut

| TU | New TU starts at | Evidence |
|---|---|---|
| `tu_43DD0` | `readLine__13GolFileSourcelPUcUlUlPUl` | `open+` once `D_80004870` ("Error reading JAM file.") and `gJamReadErrorMessage` (its pointer) are labels. Left: the stream/file base class (vtable `_vt.9GolStream`, used by ~30 derived classes) ending in uncalled 0xC inline copies; right: the JAM reader, opened by its vtable `_vt.13GolFileSource`. |
| `tu_3DE40` | `readSongNames__12MusMusicBankP7RomFile` | `.data`: each object has a heap-id word set to -1 with a one-line setter called from `tu_7FE0` (`gAudioDriverHeapId` / `MusAudioDriver_SetHeapId` for the music player T, `gMusicBankHeapId` / `MusMusicBank_SetHeapId` alone in its 0x10 slot for the `.mbk` bank U). Left ends in T's inline tail (inline-virtual copy `func_8003DCA4`, `MusAudioDriver_IsPaused`…`DCD8`). T's one read of `gMusicBankHeapId` sits by its calls into U. |
| `tu_4C060` | `applyTempo__11MusicPlayer` | `.rodata` junk at 0x80005434 ("General"/"ui"/"game" of `start__13SoundFrontEnd` before it, "GAMEDATA" after); `.data`: the left name table ends at 0x80076D14, zeros, then the right singleton pointer `gMusicPlayer` alone at 0x10. Left ends with singleton S1's dtor/ctor (`_._13SoundFrontEnd`/`__13SoundFrontEnd`, `gSoundFrontEnd`); right ends with S2's (`_._11MusicPlayer`/`__11MusicPlayer`, `gMusicPlayer`); `applyTempo__11MusicPlayer`/`MusicPlayer_ClearTempoFlag` work on S2's flag byte at +8. |
| `tu_BD9A0` | `Route_HouseIndex` | `.rodata` junk at 0x800B8B5C (us: a pointer into `tu_BFF50` code; pal: 70.0f, read by nothing): the trick/score text of `deliver__5House`/`perfect__5Housef` ends an object. `playSound__5Housel` is their helper; nothing in `addObject__5HouseP14ScriptedObject`…`playBankSound__5Housel` calls later code. |
| `tu_3D640` | `getBank__14NullSoundVoice` | `.rodata` junk at 0x80003D38 ("[ (looku" in pal); vtable `_vt.14NullSoundVoice` after it holds exactly `getBank__14NullSoundVoice`…`start__14NullSoundVoice` (eight 8-byte stubs). The inline copies before them end class S's object. |
| `tu_B1680` | `render__9UiCaption` | junk (a stale vtable slot) after the 76-slot vtable `_vt.11UiModelItem`, then "NULL" and the second 76-slot vtable `_vt.9UiCaption`; the only start that fits. |
| `tu_EDB10` | `func_80125850` | junk after vtable `_vt.16GolSurfaceDevice`; vtable `_vt.12Unk_800BD7A0` after it holds exactly `func_80125850`…`func_80125870`; the only start that fits. |
| `tu_B00E0` | `select__12UiOptionItem` | junk after "-OFF" (us " Duplicate", pal "-ON", unreferenced); the right `.rodata` starts with "NULL". Left (cheat/data class, vtable `gCheatTable`) ends with uncalled inline copies (`_._10CheatEntry`, identical in 29 TUs); right: a screen class (vtable `_vt.12UiOptionItem`, "Paperboy"/"Papergirl"). |
| `tu_10B520` | `setDirection__12Unk_801476D4P5Vec3f` | junk on both sides of `D_8012D000` (-1.0f), whose only user is `__12Unk_801476D4`, a constructor (base ctor, then fields, -1.0f); `setDirection__12Unk_801476D4P5Vec3f` is the class's other method. The `.wdb` world class before them ends in its run of 0xC inline copies. |
| `tu_108960` | `read__17MovieAmbientEventP13GolFileParser` | junk after vtable `_vt.10MovieEvent` (class B, `stop__10MovieEventP5MovieP13MovieListener`…`_._10MovieEvent`); the next `.rodata` (0x8012C9A0, a float of `read__17MovieAmbientEventP13GolFileParser`) starts the next object. `isActive__10MovieEvent`…`getPrev__10MovieEvent` are B's inline tail. (The junk after `_vt.15MovieLightEvent` ended `tu_108580`'s `.rodata`: that vtable holds `tu_108580`'s methods.) |
| `tu_D730` | `Str_ParseFixed` | `open+`: the display class (vtables `_vt.6N64App`, `_vt.11GolPlatform`, ending exactly at 0x80000CE0) vs the string/8.3-name utilities ("." and "" at 0x80000CE0, then junk) and the random seed; no calls across; the utilities are called from ~40 TUs. |
| `tu_8DA0` | `_._15GameSessionBase` | `open+`: "GAMEDATA" of the free function `Game_CloseArchives` vs the vtable `_vt.15GameSessionBase` of a small class (ctor `__15GameSessionBase`, dtor `_._15GameSessionBase`); no calls across, different callers. (The zeros after "GAMEDATA" are vtable alignment: vtables are 8-aligned.) |

## Kept whole (no section evidence)

| TU | Possible cut | Why not |
|---|---|---|
| `tu_7FE0` | `Game_InitHeaps` | the two Controller Pak character converters (used only by `tu_4A000`) have no `.rodata`/`.data`; nothing but the call graph separates them from the application object |
| `tu_8F360` | `Scb_Read` | two chunk loaders for different consumers; neither has section data |
| `tu_B38C0` | `freeAll__14ObjectBehavior` | object-list class vs scene data holder; the second part has no section data |
| `tu_E4630` | `_._17EffectType1Record` | two E3380-derived dtor/ctor pairs (every other class of that family has its own padded TU); no section data |
| `tu_BD9A0` (now `tu_BE2F0`) | `_._7ByteSet` | a byte-set class shaped like `tu_B3770` (a padded object of its own, three identical functions), called only from `tu_B38C0`/`tu_8D9F0`; no section data |
