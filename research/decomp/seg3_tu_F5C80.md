# src/seg3/tu_F5C80 — CinemaScene, the scene (".ceb" loader, effects)

## Summary
- Purpose: `CinemaScene` (vtable `_vt.11CinemaScene`, 0x228 bytes), a scene read from a binary
  `<name>.ceb` (`GolBinParser`) or a text file (`GolTrackTextParser`, extension from the parser) by
  `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl`. Its tokens: 0x27 `.emb` sets (tu_FD0A0's `ParticleEffectSet`, each with a
  tu_10FA40 `MaterialAnim`), 0x28 string tables (`GolStringTable`, `<name>.srf`), 0x29 fonts
  (`N64FontSet`, made by the platform's slot 14), 0x2A image sets (`N64TiledSurfaceSet`, slot 13),
  0x5C sound banks (`MusSoundBank`, from the sound player's slot 7), seven kinds of tu_F5430
  scene elements kept in name tables (0x2B tu_FBD10, 0x2F tu_FA860, 0x36 tu_FAC90, 0x3C
  tu_FA220, 0x60 tu_FB9B0 with one tu_FC500 object, 0x3F tu_FB4B0, 0x4D tu_F9800), and twelve
  kinds of effects (0x50..0x5B; tu_F5430's `CinemaEffect`): `token { name { kind on|off element } }`,
  effects of one name chained from the first, each switching an element found by name
  (": Unable to find effect" otherwise). After parsing it loads the files: `.emb` sets, string
  tables ("Unable to open: "), sound banks, fonts, image sets, then two element passes.
- The twelve virtuals (`vfunc1`..`vfunc12`) are the movie listener interface `MovieListener`
  (tu_108960): a start/stop pair per movie event class, each given the movie, the event as the
  base and as itself. They run every effect named like the event (its name is at offset 0)
  through tu_F5430's dispatchers.
- `update__11CinemaScenel` advances the elements (`dt` in ms, `* 0.001f` for the float ones),
  `drawScreen__11CinemaSceneP15GolRenderDevice`/`drawEffects__11CinemaSceneP15GolRenderDevice`/`drawEffectsLate__11CinemaSceneP15GolRenderDevice` draw (the cinema's `vfunc5`), `placeListener__11CinemaSceneP13GolCameraBase`
  puts the scene's `SoundListener` listener at the camera's node (position, up, negated
  forward, their cross product normalised). The sound player gets the listener on load
  (slot 11) and loses it on release (slot 12).
- Strings: `""` (assert), `.ceb`, `.srf`, `Unable to open: `, `: Unable to find effect`; float
  0.001f. All are literals.
- Data owned: `.rodata` the literals, two jump tables, the compiler's local copy of
  `_vt.18GolTrackTextParser` (`D_80129940`, static), `_vt.11CinemaScene` (`_vt.11CinemaScene`); `.data`
  `gCinemaSceneHeapId` (heap id, -1; then linker junk, `pad/seg3_801481A4`). The object carries every
  section now.
- Types: `include/types/cinema_scene.h` (`CinemaScene`, on `MovieListener`). Stand-ins for
  worker B's classes (only what this TU needs): `cinema_element.h` (tu_F5430 base),
  `cinema_effect.h` (effect), `cinema_screen_element.h`/`cinema_image.h` (tu_F9800), `cinema_particles.h`,
  `cinema_sound.h`, `cinema_positional_sound.h`, `cinema_text.h`, `cinema_fade.h`, `cinema_color_ramp.h`,
  `particle_effect_set.h` (tu_FD0A0), `screen_fade_pool.h` (tu_FC500).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `__11CinemaScene` | constructor (listener, 19 name tables, `clearFields__11CinemaScene`) | tu_88A80 | matching (alias of `__11CinemaScene`) | `__11CinemaScene` |
| `_._11CinemaScene` | destructor (`release__11CinemaScene`, name tables) | vtable | matching (alias) | `_._11CinemaScene` |
| `clearFields__11CinemaScene` | clears every count and pointer | ctor, `release__11CinemaScene` | matching | |
| `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | loads a scene (platform, device, sound player, movie set, name, binary) | tu_88A80 | matching | |
| `release__11CinemaScene` | frees everything | dtor, `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `readEmbSets__11CinemaSceneP13GolFileParser`..`readImages__11CinemaSceneP13GolFileParser` | token readers (see Summary) | `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `loadStringTables__11CinemaScene` | loads the string tables | `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `readEffects__11CinemaSceneP13GolFileParserlPUlPP12CinemaEffectP12GolNameTable` | reads one effect kind | `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `update__11CinemaScenel` | advances the elements | tu_88A80 | matching | |
| `placeListener__11CinemaSceneP13GolCameraBase` | listener from the camera | `drawEffectsLate__11CinemaSceneP15GolRenderDevice` | matching | |
| `stopElements__11CinemaScene` | elements' `vfunc7` (reset) | — | matching | |
| `CinemaScene_SetHeapId` | sets the heap id | tu_885D0 | matching | |
| `getStringTable__11CinemaSceneUl` | string table `i` (table 0 replaceable) | tu_FB4B0 | matching | |
| `findBspModel__11CinemaScenePCc`, `findJointedModel__11CinemaScenePCc`, `findModel__11CinemaScenePCc` | name lookups in the movie set (tu_10A650) | tu_F5430 | matching | |
| `drawScreen__11CinemaSceneP15GolRenderDevice`, `drawEffects__11CinemaSceneP15GolRenderDevice`, `drawEffectsLate__11CinemaSceneP15GolRenderDevice` | draw passes | tu_88A80 | matching | |
| `onLightStop__11CinemaSceneP5MovieP10MovieEventP15MovieLightEvent`..`onEventStart__11CinemaSceneP5MovieP10MovieEventT2` | `vfunc12`..`vfunc1`: run the effects of a name | vtable | matching | |
| `bindImages__11CinemaScene`, `bindTexts__11CinemaScene` | tu_F9800 / tu_FB4B0 element passes after loading | `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `loadImageSets__11CinemaScenel`, `loadFonts__11CinemaScenel`, `loadSoundBanks__11CinemaScene`, `loadEmbSets__11CinemaScenel` | load image sets, fonts, sound banks, `.emb` sets | `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl` | matching | |
| `fileExists__11CinemaScenePCcT1` | whether `name`+`ext` is a file (inlined twice in `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl`) | — | matching | |
| `func_80131400` | the compiler's local `_._18GolTrackTextParser` | local vtable | matching (static) | |
| `getTextCount__11CinemaScene`..`isLoaded__11CinemaScene` | inline accessors (emitted after the vtable) | — | matching | |

## Open questions
- `GolApp::unk78` is the `GolRenderDevice*` (stored as the scene's device, `->unk8` is its
  camera): tu_88A80 casts it.

## Reported to the coordinator
- Renames: `__11CinemaScene __11CinemaScene`, `_._11CinemaScene _._11CinemaScene`,
  `_vt.11CinemaScene _vt.11CinemaScene` (auto); then delete the `.set` aliases in tu_F5C80.cpp.
- Class name: tu_88A80's `Unk_8012D950` (forward declaration and `CinemaState::player`) is
  this class, `CinemaScene` (vtable rule).
