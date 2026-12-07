# Pass 7 merge notes (naming)

Names below are as the workers proposed them (pre-rename placeholders where they were).

## How the proposals were applied

- Workers: `research/naming/pass7_<W>.tsv` (4650 rows). Coordinator decisions:
  `research/naming/pass7_overrides.tsv` (they win over every worker; `-` keeps the placeholder).
- Checks before applying (`build/merge/pass7_check.py`, scratch): old names exist; new names are
  identifiers and unused; one name per old symbol (the owner's, unless overridden); a method name
  must not equal a member of its class's bases or subclasses, nor be given twice in one family; a
  file-local helper of the same name gets its calls qualified (`::name(`) instead.
- Order: free functions and data (`atlas.py rename --map`), methods and slots with constructors
  (`tools/atlas/method_rename.py --ctors`), classes (`atlas.py class-rename --map`), TUs
  (`atlas.py tu-rename --map`); each stage built in both versions with `check-nm` and lint.
- Fixed by hand after the tools: `ObjectNameTable::add` (a local named `hash` hid the method:
  `this->hash(name)`); slot calls the compiler only warned about once per file; TrackObj's
  setters (the `.set` alias block for their pending names went; their rows take the compiled
  names); N64TiledSurfaceSet's stand-in overrides name GolImageDatabase's `load`/`createEmpty`.
- Before applying: `tu_4C060` included a stale partial copy of the game-state class
  (`include/types/unk_800b1b40.h`, case twin of the real header); it now includes the real one.

## Coordinator decisions

- Audio driver family (`Unk_80003BF8`, `Unk_80003BA0`): M3's names (`AudioDriver`, `Song`, slot
  names), not owner M2's: the code shows vfunc3 pauses (`paused = 1`) and vfunc4 resumes, and the
  slot names match M3's subclasses (`MusAudioDriver`, `MusSong`, `MusicBank`, `MusSoundBank`).
- Platform factory slots (`Unk_80000BF8`, owner M1): M2's names where they create M2's classes
  (`createScene`, `createTextureSet`, `createSkeleton`, `createOffscreenDevice`,
  `createTiledSurfaceSet`, `createFontSet`, ...); M1's `createBspTree`/`destroyBspTree`.
- "Bsp" over "Vis" (the movie strings say ": Unable to find bsp model"): `GolBspModelEntity`
  (`Unk_800316E4`), `BspTree` (`Unk_800BCC90`), `BspWorldObject`, their TUs and heap-id names.
- `GolNameTable::vfunc3` is `clear` (M1 and T1; M2's `destroy` clashed with a subclass method).
- Renamed to avoid hiding a base's member or a slot: `GameMusic::open`/`close`, the
  `setup` of UiManager / GameObjectManager / ObjectRecordList, `GolOrientedEntity::getRotationRows`,
  `N64FrameBuffer::fillBuffers`, `N64Billboard::drawQuad`, `MenuSlider::get/setSliderValue`, the
  slots `startObject` (GameObject), `begin` (MotionState, CinemaElement, MovieEvent).
- Heap-id setters that are `extern "C"` functions: `<Class>_SetHeapId`; GameObject's free
  accessors `GameObject_IsActive`/`GetNext`/`SetNext`.
- Kept as placeholders: `Unk_801476D4` (T1's DirectionalLight: same layout as M2's
  `DirectionalLight`, to fold), `func_8002EB00`/`func_8002EB08` (declared in two unrelated classes),
  `Unk_800B5968` (no class body), and functions that are both a method and an `extern "C"`
  declaration (`func_80107500`, `func_8012110C`, `func_800BD7E0`, `func_8012100C`), and
  `func_800CF644` (declared twice in one class).

## Open from pass 7

Type unifications the workers found (two classes for one):
- `Unk_80024F30` (GolTiledSurfaceSet) is a partial model of `Unk_800BCE78` (GolImageDatabase);
  N64TiledSurfaceSet should derive from GolImageDatabase.
- `Unk_80003018` == `Unk_80002C28` (N64Material); `Unk_800CAA20` == TrackObj; `Unk_80129DA0_Arg` ==
  `PotorooTruffle` (VertexColorAdjust); `Unk_801476D4` == DirectionalLight; `ParrotDriver` is a
  view of GolStream (type `GolFileParser::driver` as `GolStream*`); `PeacockContext` is the render
  device's first word; `PossumInfo` is unused.
- `GolRenderDevice` and `Unk_80002BC8` both declare `func_8002EB00`/`func_8002EB08`.

Field names (proposed in the workers' reports, not applied): GolApp, GolDrawState, GolSurface,
GolFontBase, GolModelBase, GolMaterial, GolModelEntity (`anim[]` are LOD models), GolRenderDevice,
N64RenderContext, GameContext, GameSubContext (lives, health, state, recording, paused, ...),
GameSettings (girl, zoom, throwAngle), LevelDb, LevelTable, CameraDriver, ChaseCamera, Player
(input-held flags, damages), GameObject (regions, paths, groupDefs), ObjectDesc, ObjectBehavior,
ObjectRecord, UiManager, RouteMap, HeadlineDb, World, Movie, UiRoundResults, GolBillboard,
Particle, Effect, ParticleEffect. Flag names: GAMEOBJ_LISTED is pass-through, GAMEOBJ_NO_Z on the
ground, GAMEOBJ_10 frozen, ScriptedObject flag 4 awake.

Notes that the workers found wrong (now under the new names): the chase camera is not the bike
(Unk_800B4F90, and the tu_98F50/984C0/9CD20 notes); Player's actions 0x184..0x190 are poses, not
throws; `main_tu_146D0` func_80014BF0 places the camera; `main_tu_1F7F0`'s animation slots are LOD
models; the audio notes have pause and resume swapped; `N64RenderContext_isBillboard` means
"lit"; `InputDevice::pakInit` calls osMotorInit; the tu_2EBF0 note's tiled-set slot numbers.

Data owners: `D_80129040` belongs to tu_D9810, not tu_D6330; `D_80127680`, `D_80127710` (input
maps) and `D_801282C0` have no tu; the tutorial step texts' `.rodata` cut should move to
0x800B8040; `D_80129690` should be a segsym. About 1960 `.rodata` labels with a blank scope are
strings and floats of asm-only functions: they become literals as those functions are matched.

Placeholders the workers kept (role unknown): flag getters and setters of unknown bits (GolApp,
GolDrawState, TiledSurface, GolMaterial, GolTexture, GolRenderDevice), empty slots with no
callers (GolRenderDevice 14-17, 20, 21, 25, 33, 38, 40, 50-54, 59; GolCommonDrawState 11-33;
InputDevice 14-32), six empty ScriptedObject subclasses (description classes 6, 10, 13, 15 and
two without callers) and their TUs, the LevelTable score counters, ChaseCamera accessors.
