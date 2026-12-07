# TU review, batch 2 (main 0x23450-0x462CC)

Worker 2 of 6. 27 TUs, all reviewed with the sheets plus the asm of every function that a
decision depended on. Read-only; nothing but this file was written.

## Patterns used in this batch

- **Inline tail.** Almost every pad-bounded TU ends in a run of uncalled, tiny accessors
  (getters, setters, flag tests). Many have identical code in other TUs, and inline virtuals
  referenced only by the TU's own vtable sit in the same run. This fits g++ 2.x writing a
  class's deferred inline member functions at the end of the object that holds its key method.
  So a run of such accessors **followed by ordinary code** marks an object end (kind f). Uncalled
  functions alone prove nothing: tu_41770 and the first object in tu_43DD0 have uncalled
  non-inline methods in the middle of one object. I counted only runs of trivial accessors, or
  accessors with copies elsewhere.
- **Per-object copies of the 21-entry vtable.** `_._18GolModelTextParser`, `_._19GolTextureSetParser` and
  `_._13GolTextParser` (19 identical copies) each come with their own copy of the same vtable
  (`_vt.18GolModelTextParser`, `_vt.19GolTextureSetParser`, `D_80004264`; base methods in tu_40CC0, tu_43DD0, tu_46B40,
  tu_49630). The 16-entry family (`func_8003DCA4`, `func_8003E924`, `func_8003FB6C`, 7 copies;
  `D_80003DB0`, `D_80003FA0`, `D_80004168`) works the same way. Each copy is the first function
  of its object's inline tail, so each copy means one object.
- **One-word class statics in 16-byte .data slots.** Many objects have a single `.data` word
  (`0xFFFFFFFF` or a pointer, used only at offset 0), padded to 0x10. Its setter is a 0xC-byte
  function called from `tu_7FE0` (the init code that sets each class's heap). Two such slots in
  one TU mean two objects (tu_27D10).
- **Junk in .rodata pads**: `0xFFFFFFFF` words at `80003798` (tu_3A950), and a stale copy of
  `readUvVertices__8N64ModelP13GolFileParser` at `80003C7C` (tu_3D370). These prove an object boundary in .rodata.

## Per TU

### src/main/tu_23450 (2 objects)
- Object 1 holds class A: vtable `_vt.12GolModelBase`, a derived copy `_vt.8N64Model` in tu_2F750, the
  constructor `__12GolModelBase`, and the `.gdb` string. It also has a copy of the 21-entry vtable
  `_vt.18GolModelTextParser` with `_._18GolModelTextParser`, then an inline tail `getHeap__12GolModelBase`-`hasCommands__12GolModelBase` of
  getters and setters, with copies in 5-9 other TUs.
- Object 2 holds class B: vtable `_vt.14GolModelEntity` (copies in tu_1F7F0 and tu_E5930), the
  constructor `__14GolModelEntity`, 16.16 fixed-point accessors (`65.536`, `1/65536`), and an inline
  tail from `getMatrix34Scaled__14GolModelEntityPf`.
- **Cut at `isTranslucent__14GolModelEntity` (proven):** verdict `open+`. Class A's .rodata ends at
  `D_80001D3C` (used by A's constructor). Class B's .rodata starts at `_vt.14GolModelEntity`, aligned.
  A's inline tail comes right before. Every vtable entry of A lies before the cut and every
  entry of B after it.
- Rejected: `getFaceCount__12GolModelBase`, `hasNormals__12GolModelBase`, `isDirty__12GolModelBase` and `writeTriangleCmd__12GolModelBasellll` are inside A's
  tail. `func_80023E60` belongs to the `isTranslucent__14GolModelEntity` body (see Outside scope).
  `getDrawModel__14GolModelEntityl` and `func_80024A70` are inside B's tail.

### src/main/tu_25B30 (1 object)
- One large class: vtable `_vt.15GolRenderDevice` with 70 entries. It is the base of the vtables in
  tu_318E0, tu_3A950 and tu_EDB10. The TU also has helper triplets called from seg2
  (`findMaterial__15GolRenderDevicePCc`..`addFontSet__15GolRenderDeviceP12GolFontTable`) and a long tail.
- Rejected: `release__15GolRenderDevice` is in the same vtable as `destroyResources__15GolRenderDevice`'s class.
  `hasAlphaOverride__15GolRenderDevice`, `getCameraNearFrustum__15GolRenderDeviceP15FrustumNearData`, `getLightCount__15GolRenderDevice`, `usesAlphaColorKey__15GolRenderDevice`, `isAntiAliased__15GolRenderDevice` and
  `getNext__15GolRenderDevice` are inside the tail.

### src/main/tu_27B10 (1 object)
- A small class with vtable `_vt.18GolPalettedTexture` (derived from tu_16970), its static `gPalettedTextureHeapId` and
  that static's setter `setHeapId__18GolPalettedTexturel`.
- Rejected: `loadImage__18GolPalettedTextureP15GolRenderDeviceP10GolImgFile` is an inline virtual in the same vtable.

### src/main/tu_27D10 (3 objects)
- Object C: vtable `_vt.10GolTgaFile`, the `.tga` string, and the static `gTgaExtension`, which holds a
  pointer to `.tga`. Functions `readHeader__10GolTgaFile`-`_._10GolTgaFile`.
- Object D: vtable `_vt.18GdbModelIndexArray`, static `gModelIndexArrayHeapId`, setter `GdbModelIndexArray_SetHeapId`, constructor
  `__18GdbModelIndexArray` (called from tu_23450), and an inline tail `getTriangles__18GdbModelIndexArray`-`getTriangle__18GdbModelIndexArrayl`
  (accessors on D's field 0x8; `getTriangles__18GdbModelIndexArray` has 19 copies).
- Object E: vtable `_vt.13GolTextureSet`, the `.tdb` string, static `gTextureSetLoadImages` and setter
  `TextureSet_SetLoadImages`. It has its own copy of the 21-entry vtable (`_vt.19GolTextureSetParser`, `_._19GolTextureSetParser`)
  and a tail.
- **Cut at `read__18GdbModelIndexArrayP13GolFileParser` (proven):** verdict `open+`. D's .rodata starts at `D_800022C0` and
  C's ends at `800022C0`. C and D each have a one-word static in its own 16-byte slot. The vtable
  entries do not cross the cut, and D does not call C.
- **Cut at `load__13GolTextureSetP15GolRenderDevicePCcl` (proven):** verdict `open+`. D's inline tail comes right before.
  E's .rodata starts at `D_800022F0`, aligned, and E's static has its own slot. E's helper
  `loadImages__13GolTextureSet` is called only from E.
- Rejected: `getTriangle__18GdbModelIndexArrayl` is the last function of D's tail. `findTexture__13GolTextureSetPCc` and
  `setNext__13GolTextureSetP13GolTextureSet` are inside E's tail.

### src/main/tu_29B80 (2 objects, maybe 3)
- Object F: `loadImage__10GolTextureP15GolRenderDeviceP10GolImgFile`, constructor `__10GolTexture` (vtable `_vt.10GolTexture`, flags at
  0x34/0x36), an inline tail of flag getters `func_80029194`-`func_800292A8`, and the inline
  virtual `_._10GolTexture`.
- Then two frustum tests, `Frustum_TestBox` and `Frustum_TestSphere`. They check a point or box
  against 6 planes at +0x6C..+0xCC and have no section data. Callers pass `obj+0x30`.
- Then class G: vtable `_vt.14GdbVertexArray`, with derived classes in tu_2EEA0, tu_3A0B0, tu_3B130 and
  tu_3B720. It loads a counted Vec3 array from a stream (`read__14GdbVertexArrayP13GolFileParser`), has a heap static
  `gVertexArrayHeapId` set by `setHeapId__14GdbVertexArrayl`, constructor `__14GdbVertexArray`, and a tail.
- **Cut at `Frustum_TestBox` (proven):** verdict `open+`. F's .rodata (`gZeroColorKey` and its
  vtable) ends at `800024C0`, and G's starts at `D_800024C0`. F's inline tail comes right
  before. The new side does not use F.
- Alternative, weak (not proposed): a cut at `read__14GdbVertexArrayP13GolFileParser` would separate the frustum pair
  from G. The subjects differ, but the pair has no sections, so the cut could not be checked.
- Rejected: `func_800291B0`, `getColorKey__10GolTextureP9ColorRGBA`, `func_80029260` and `func_80029290` are inside F's
  tail. `getPositions__14GdbVertexArray` is inside G's tail.

### src/main/tu_2A500 (1 object)
- A display/VI class: vtable `_vt.12N64DrawState` (derived from tu_11570). It calls `osViBlack`,
  `osViSetMode`, `osViSetSpecialFeatures` and the scheduler.
- Rejected: `getScheduler__12N64DrawState` is inside the tail.

### src/main/tu_2B9C0 (1 object)
- One class: all 19 entries of vtable `_vt.12GolTransform` are here. It calls tu_E2C0, and
  `__12GolTransform` (called from tu_2A930 and tu_38440) is the constructor.
- Rejected: `getRotation__12GolTransformPf`, `getPosition__12GolTransformPf` and `getRight__12GolTransformPf` are methods of the same vtable.
  `getLocalMatrix__12GolTransform` is inside the tail.

### src/main/tu_2C6A0 (1 object)
- A display-list buffer: fields capacity 0xC, count 0x10, Gfx* 0x14. It writes `G_GEOMETRYMODE`
  (0xD9), `G_RDPFULLSYNC`/`G_ENDDL` (0xE9/0xDF) and `G_DL` (0xDE), calls
  `osWritebackDCache`, and has a heap static `gDisplayListHeapId`.
- Rejected: `close__14N64DisplayListl` and `__14N64DisplayList` operate on the same struct fields.

### src/main/tu_2F750 (1 object)
- Draw routines called from tu_318E0, using the tu_2C6A0 buffer, plus a derived vtable
  `_vt.8N64Model` of tu_23450's class A.
- Rejected: `buildDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseff` shares the static-looking helper `computeDlSize__8N64ModellUl` with the functions
  on both sides (kind b).

### src/main/tu_313F0 (1 object)
- One class: vtable `_vt.10N64Palette`, constructor `_._10N64Palette`, static `gN64PaletteHeapId`, and a tail.
- Rejected: `getFirstFree__10N64Palette` is in the same vtable. `getData__10N64Palette` is inside the tail.

### src/main/tu_38440 (2 objects)
- Object H: two functions called from tu_318E0, then class H (vtable `_vt.11N64Skeleton`, static
  `gSkeletonHeapId`, constructor `__11N64Skeleton`), then an inline copy `getNodes__11N64Skeleton` (11 copies).
- Object 2: `setImage__12N64BillboardP11GolMaterialfff`, an entry of vtable `_vt.12N64Billboard`. That vtable sits in tu_39890's
  .rodata and its other entries are in tu_EA5D0 and tu_ED560. The object has private buffers
  `gBillboardQuads1`, `gBillboardQuads2`, `gBillboardQuads3` and `gBillboardQuads4`, plus `buildMatrix__12N64BillboardP5Vec3fT1P5Mat4f`,
  `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` (a large draw routine using tu_2C6A0 and tu_ED560) and a tail.
- **Cut at `setImage__12N64BillboardP11GolMaterialfff` (proven):** verdict `open+`. The .rodata (`D_800031B0`) and the
  .data (`gBillboardQuads1`) both start 0x10-aligned. The private .data clusters are separate,
  H's vtable entries are all before the cut, and the inline copy comes right before.

### src/main/tu_39890 (1 object)
- An object factory: vtable `_vt.11N64Platform` with 28 entries, each calling the constructor of a
  class in another TU, and a heap static `gPlatformHeapId`. It also holds the vtable copy
  `D_80003360` (`func_8003947C`; base in tu_109C0).
- Rejected: `getDrawState__11N64Platform` is in the same vtable as its neighbours.

### src/main/tu_3A0B0 (2 objects)
- Object I: vtable `_vt.17N64TexVertexArray` (a G/N-derived class), constructor `__17N64TexVertexArray` (called
  from tu_2F750), and the inline virtual `_._17N64TexVertexArray` (3 copies).
- Object J: vtable `_vt.13N64TextureSet` (derived from tu_27D10's class E), static `gTextureSetHeapId`, setter
  `N64TextureSet_SetHeapId`, constructor `__13N64TextureSet`.
- **Cut at `createTexture__13N64TextureSetlP16GolSurfaceFormatll` (proven):** verdict `open+`. J's .rodata starts at `D_800034F0`,
  aligned. J has its own static and I has none. No vtable crosses the cut, and I's inline
  virtual comes right before.

### src/main/tu_3A950 (2 objects)
- Object K: vtable `_vt.18N64OffscreenDevice`, 70 entries, derived from tu_25B30. Constructor
  `__18N64OffscreenDevice` (called by the tu_39890 factory).
- Object L: vtable `_vt.10N64Texture`, derived from tu_29B80's class F. Static `gN64TextureHeapId`, setter
  `setHeapId__10N64Texturel`, and a tail.
- **Cut at `setHeapId__10N64Texturel` (proven):** verdict `open+`. Junk `FFFFFFFF FFFFFFFF` at
  `80003798`-`8000379F` pads K's vtable out to L's .rodata at `D_800037A0`. L's static has its
  own slot, and no vtable crosses the cut.
- Rejected: the `open` candidates `drawImage__18N64OffscreenDevicePvfllll`..`_._18N64OffscreenDevice` are all entries of K's
  vtable. `setTextureFlags__10N64TextureUs` is inside L's tail.

### src/main/tu_3B720 (2 objects)
- Object M: vtable `_vt.25N64ColorNormalVertexArray`, whose base is in tu_2EEA0. Constructor `__25N64ColorNormalVertexArray` (called
  from tu_2F750), then M's inline destructor `_._25N64ColorNormalVertexArray` (3 copies).
- Object N: base class N, vtable `_vt.14N64VertexArray` (derived from tu_29B80's class G). Methods
  `adjustColors__14N64VertexArrayP17VertexColorAdjust` and `restoreColors__14N64VertexArray` are inherited by M, I and tu_2EEA0/tu_3B130. Setter
  `setVertexHeapId__14N64VertexArrayl` for `gN64VertexArrayHeapId`, destructor `_._14N64VertexArray`, constructor `__14N64VertexArray`,
  and a tail.
- **Cut at `adjustColors__14N64VertexArrayP17VertexColorAdjust` (proven):** verdict `open+`. M's .rodata ends at `80003970` and
  N's starts at `D_80003970`, aligned. M's inline destructor comes right before. Every entry
  of N's vtable is after the cut. M's vtable lists `adjustColors__14N64VertexArrayP17VertexColorAdjust` and `restoreColors__14N64VertexArray` only
  because it inherits them.
- Rejected: `__25N64ColorNormalVertexArray` is M's constructor, which stores M's vtable. `isAllocated__14N64VertexArray` is
  inside the tail.

### src/main/tu_3C030 (1 object)
- One class: vtable `_vt.8N64Scene`, 22 entries, all here. It loads `.tdf` and `.mdf` files, and
  its constructor `__8N64Scene` is called by the factory.
- Rejected: every `open+` candidate (`drawBillboards__8N64SceneP15GolRenderDevice`, `getBillboard__8N64SceneUl`, `getBspTree__8N64SceneUl`,
  `getSkeleton__8N64SceneUl`, `getModel__8N64SceneUl`, `getAnimSet__8N64SceneUl`) is in the same vtable.

### src/main/tu_3D370 (2 objects)
- Object 1: child-list add/remove (`deactivateListener__11AudioDriverP13SoundListener`, `activateListener__11AudioDriverP13SoundListener`, `removeListener__11AudioDriverP13SoundListener`,
  `addListener__11AudioDriverP13SoundListener`) and class Q (vtable `_vt.11AudioDriver` at +0x14, flags at 0x0, floats at 0xC and
  0x10, constructor `__11AudioDriver`), plus P's destructor `_._4Song` (vtable `_vt.4Song`).
  Then Q's inline accessors `func_8003C970`-`func_8003C9D8`, which match Q's fields.
- Object 2: class R (vtable `_vt.9MusicBank`, flags at 0x0 and vtable at 0x4), with destructor
  `_._9MusicBank`, constructor `__9MusicBank` and getter `getSongCount__9MusicBank`.
- **Cut at `_._9MusicBank` (proven):** verdict `open+`. A junk word (`0x800303E8`, a stale
  function pointer) at `80003C7C` pads Q's .rodata to R's `_vt.9MusicBank`. Q's inline tail comes
  right before.
- Rejected: `activateListener__11AudioDriverP13SoundListener` is a base method that sits in three vtables. `addListener__11AudioDriverP13SoundListener`,
  `func_8003C970`, `func_8003C990`, `func_8003C9A0` and `func_8003C9D0` are inside the tail.

### src/main/tu_3D640 (2 objects, maybe 3)
- Object S: geometry code using `sqrtf` (`computeWithoutListener__11SoundSource`, `computeForListener__11SoundSourceP13SoundListener`), vtable
  `_vt.11SoundSource`, and an inline tail `setDistances__11SoundSourceff`-`start__14NullSoundVoice`.
- Object 2: the music system. `init__14MusAudioDriverl` uses `genmidi.ptr` and `genmidi.wbk` and calls
  `osCreateThread`, message queues and the libmus player; class T's vtable is `_vt.14MusAudioDriver`,
  derived from tu_9E10. Then class U: the `.mbk` string, vtable `_vt.12MusMusicBank`, heap static
  `gMusicBankHeapId`.
- **Cut at `init__14MusAudioDriverl` (proven):** verdict `open+`. S's inline tail comes right before.
  The subsystem changes from sqrtf geometry to libmus, threads and genmidi banks, and no vtable
  crosses the cut.
- Not proposed (verdict `ro-no`): `readSongNames__12MusMusicBankP7RomFile` may be the T/U boundary. T has its own
  16-entry vtable copy `D_80003DB0` and inline copy `func_8003DCA4`, followed by accessors
  `MusAudioDriver_IsPaused`-`MusAudioDriver_SetScheduler`; U has its own copy `D_80003F00`/`func_8003E22C`. See
  Outside scope.
- Rejected: the `open+` starts `getVelocity__11SoundSourceP5Vec3f`, `getPitch__11SoundSource`, `getBank__14NullSoundVoice`..
  `stop__14NullSoundVoice` are inside S's tail. `setOwner__12MusMusicBankP14MusAudioDriver` and `getNext__12MusMusicBank` are inside the last
  tail.

### src/main/tu_3EE50 (1 object)
- A libmus-based sound class: `.bin` string, vtable `_vt.7MusSong`, static `gSongHeapId`, created
  from tu_3D640. It has its own 16-entry vtable copy (`D_80003FA0`, `func_8003E924`) and a tail.
- Rejected: `getOwner__7MusSong` and `setNext__7MusSongP7MusSong` are inside the tail.

### src/main/tu_3F580 (1 object)
- Class V: vtable `_vt.14MusSoundSource`, a wrapper over tu_40790's methods.
- Rejected: `isPlaying__14MusSoundSource` is in the same vtable. `poll__14MusSoundSource` and `setNext__14MusSoundSourceP14MusSoundSource` are
  inside the tail; `setPriority__14MusSoundSourcel` there is an inline virtual.

### src/main/tu_3F820 (1 object)
- A sound-effect bank class: `.ptr` and `.bfx` strings, the libmus player, vtable
  `_vt.12MusSoundBank`. It has its own 16-entry copy `D_80004168`/`func_8003FB6C` at the end.
- Rejected: `setOwner__12MusSoundBankP14MusAudioDriver` and `getNext__12MusSoundBank` are inside the tail.

### src/main/tu_40790 (1 object)
- Class W: vtable `_vt.13MusSoundVoice`, thin wrappers over the libmus player, and a buffer
  `gSemitoneTable`.
- Rejected: `getOwner__13MusSoundVoice` and `setNext__13MusSoundVoiceP13MusSoundVoice` are inside the tail.

### src/main/tu_40CC0 (1 object)
- Five tiny base-class methods shared by the whole 21-entry vtable family (`getExtension__13GolTextParser`
  returns `.txt`), with the family's own vtable `D_80004264` and inline copy `_._13GolTextParser`.
- Rejected: `nextToken__13GolTextParser` is in the same vtables as its neighbours.

### src/main/tu_41770 (1 object)
- A circular queue of 16-byte entries: vtable `_vt.15InputEventQueue`; callers in tu_9CA70 and
  tu_9CD20-tu_9E2B0.
- Rejected: `onRepeat__15InputEventQueueP11InputDevicell`, `onReleased__15InputEventQueueP11InputDevicell`, `onPressed__15InputEventQueueP11InputDevicell`, `pop__15InputEventQueue` and
  `release__15InputEventQueue`. One vtable's entries lie on both sides of each, and `clear__15InputEventQueue` is
  called from both sides (kinds b and c). The uncalled functions in the middle are push/pop
  variants of the same struct, not an inline tail. `prevIndex__15InputEventQueuel` and `nextIndex__15InputEventQueuel` are
  inside the tail.

### src/main/tu_41CE0 (2 objects)
- Object AA: vtable `_vt.11InputDevice` with 38 entries (base in tu_109C0), a buffer `gIdentityCodeMap`,
  floats pi, 2pi, pi/8 and pi/4, then an inline accessor tail `isDirty__11InputDevice`-`isEnabled__11InputDevice`.
  `getHandler__11InputDevice` reads field 0x8C, which only AA uses (`updateRepeat__11InputDevicel`, `init__11InputDevice`).
- Object BB: a struct with 4 slots at 0x40-0x4C, flags at 0x0-0xC and 0x10/0x14, children at
  0x38/0x3C, and its vtable at 0x50 (`_vt.12InputManager`). Constructor `__12InputManager`, and its own
  accessor tail `func_8004210C`-`isStarted__12InputManager`.
- **Cut at `resumeDevices__12InputManager` (proven):** verdict `open+`. AA's .rodata ends at `D_800045DC` and
  BB's vtable `_vt.12InputManager` is aligned; `gIdentityCodeMap` is used only by AA. `resumeDevices__12InputManager` and
  `suspendDevices__12InputManager` use exactly BB's layout. The TU has two separate inline tails. The cut must lie
  after `getHandler__11InputDevice` (AA's field) and before `findOrDefault__12InputManagerl`, and `resumeDevices__12InputManager` is the only
  aligned start in that range.
- Rejected: `updateRepeat__11InputDevicel`, `disable__11InputDevice` and `getDirection__11InputDevicell` belong to AA, sharing its
  vtable and helpers. The other `open+` starts from `isDirty__11InputDevice` to `getHandler__11InputDevice` are
  inside AA's tail. `getExtraDeviceB__12InputManager` and `isStarted__12InputManager` are inside BB's tail.

### src/main/tu_42D90 (2 objects)
- Object CC: vtable `_vt.12DirectionPad`, called from tu_41CE0, with inline copies `getDirection__12DirectionPad`
  (11 copies) and `isActive__12DirectionPad` (17 copies) at its end.
- Object DD: path/string handling (the `"\\"` string, libc string calls), vtable `_vt.15StringHashTable`,
  static `gStringHashTableHeapId`, setter `setHeapId__15StringHashTablel`, and a tail.
- **Cut at `intern__15StringHashTablePCc` (proven):** verdict `open+`. DD's .rodata starts at `D_80004660`,
  aligned, and DD's static is private. CC's tail comes right before. No vtable crosses the cut.
  `intern__15StringHashTablePCc` is called only from DD's side (`internCurrent__15StringHashTablePCc`).
- Rejected: `shutdown__12DirectionPad` is called by CC's `_._12DirectionPad`. `getEntryString__15StringHashTableP21StringHashTable_Entry` is inside DD,
  after `intern__15StringHashTablePCc`. `setCurrent__15StringHashTableP21StringHashTable_Entry` and `getCurrent__15StringHashTable` are inside the tail.

### src/main/tu_43DD0 (1 object by the rules, very likely 2)
- First object: the file base class whose methods (`open__9GolStreamPCcll`, `readAt__9GolStreamUlPvUlPl`, ...) fill
  the 16- and 21-entry vtable families. It does string and path work and has data
  `gGolStreamArchives`-`gGolStreamSearchPaths`, vtable `_vt.9GolStream`, and an inline tail `setCurrentDir__9GolStreamPCc`-
  `resetBufferRange__9GolStream`.
- Second part: a JAM archive reader. Strings `LJAM` and `"Error reading JAM file."`, vtable
  `_vt.13GolFileSource`, .bss `gJamNameBuffer`/`gJamLineBuffer`, heap static `gGolDirEntryHeapId`.
- No cut proposed: every aligned start is `ro-no` or inside a tail. The boundary is almost
  certainly at `readLine__13GolFileSourcelPUcUlUlPUl`, and only missing labels block it (see Outside scope).

## cuts
```
src/main/tu_23450	isTranslucent__14GolModelEntity	proven	open+; class A's inline accessor tail ends before it; vtables _vt.12GolModelBase and _vt.14GolModelEntity split cleanly; B's .rodata starts at _vt.14GolModelEntity
src/main/tu_27D10	read__18GdbModelIndexArrayP13GolFileParser	proven	open+; class C to class D (vtables _vt.10GolTgaFile / _vt.18GdbModelIndexArray); each has a one-word static in its own 16-byte .data slot
src/main/tu_27D10	load__13GolTextureSetP15GolRenderDevicePCcl	proven	open+; D's inline tail ends before it; class E (vtable _vt.13GolTextureSet, .tdb) has its own .rodata at D_800022F0 and its own static slot gTextureSetLoadImages
src/main/tu_29B80	Frustum_TestBox	proven	open+; class F's inline tail (flag getters plus inline virtual _._10GolTexture) ends before it; G's .rodata starts at D_800024C0
src/main/tu_38440	setImage__12N64BillboardP11GolMaterialfff	proven	open+; inline copy getNodes__11N64Skeleton before it; new private .data buffers D_80072C80.. and .rodata D_800031B0, both aligned; class H's vtable entries all before
src/main/tu_3A0B0	createTexture__13N64TextureSetlP16GolSurfaceFormatll	proven	open+; class I (_vt.17N64TexVertexArray) to class J (_vt.13N64TextureSet); J's .rodata D_800034F0 and static gTextureSetHeapId; I's inline virtual _._17N64TexVertexArray before
src/main/tu_3A950	setHeapId__10N64Texturel	proven	open+; junk FFFFFFFF pad in .rodata at 80003798 before L's D_800037A0; class K to class L; L's static in its own slot
src/main/tu_3B720	adjustColors__14N64VertexArrayP17VertexColorAdjust	proven	open+; class M's inline destructor _._25N64ColorNormalVertexArray before it; base class N's .rodata starts at D_80003970; N's vtable entries all after
src/main/tu_3D370	_._9MusicBank	proven	open+; junk word 0x800303E8 in .rodata at 80003C7C before R's _vt.9MusicBank; class Q's inline accessor tail before it
src/main/tu_3D640	init__14MusAudioDriverl	proven	open+; sqrtf geometry class S's inline tail before it; switches to libmus, genmidi and thread setup
src/main/tu_41CE0	resumeDevices__12InputManager	proven	open+; AA's inline tail before it; resumeDevices__12InputManager and suspendDevices__12InputManager use BB's layout; BB's vtable _vt.12InputManager is aligned; only aligned start between AA's last field user and BB
src/main/tu_42D90	intern__15StringHashTablePCc	proven	open+; CC's inline copies getDirection__12DirectionPad and isActive__12DirectionPad before it; DD's .rodata D_80004660 and static gStringHashTableHeapId; vtables split cleanly
```

## purpose
```
src/main/tu_23450	class A (.gdb resource, vtable _vt.12GolModelBase) and class B (16.16 fixed-point fields, vtable _vt.14GolModelEntity)
src/main/tu_25B30	large base class (vtable _vt.15GolRenderDevice, 70 entries) of tu_318E0, tu_3A950 and seg2 classes, plus helper triplets called from seg2
src/main/tu_27B10	small class derived from tu_16970 (vtable _vt.18GolPalettedTexture) with heap static gPalettedTextureHeapId
src/main/tu_27D10	three classes: C (.tga), D (vtable _vt.18GdbModelIndexArray) and E (.tdb, base of tu_3A0B0's class J)
src/main/tu_29B80	class F (flag getters at 0x34/0x36), frustum-plane tests, and class G (loads a counted Vec3 array, base of several classes)
src/main/tu_2A500	display/VI class (osViBlack, osViSetMode, osViSetSpecialFeatures, scheduler)
src/main/tu_2B9C0	one class with a 19-entry vtable _vt.12GolTransform that calls tu_E2C0
src/main/tu_2C6A0	display-list buffer (G_DL, G_ENDDL, G_RDPFULLSYNC, geometry mode; dcache writeback)
src/main/tu_2F750	draw routines for tu_23450's class A, called from tu_318E0, using the tu_2C6A0 buffer
src/main/tu_313F0	one class with vtable _vt.10N64Palette and heap static gN64PaletteHeapId
src/main/tu_38440	class H (vtable _vt.11N64Skeleton) plus a seg2-based class with large private buffers and a draw routine
src/main/tu_39890	object factory: vtable of 28 create functions, each calling a class constructor in another TU
src/main/tu_3A0B0	class I (derived from N/G) and class J (derived from tu_27D10's class E)
src/main/tu_3A950	class K (70-entry vtable derived from tu_25B30) and class L (derived from tu_29B80's class F)
src/main/tu_3B720	class M (derived via tu_2EEA0) and its base class N (derived from G, heap static gN64VertexArrayHeapId)
src/main/tu_3C030	model/texture loader class (.tdf, .mdf), created by the factory
src/main/tu_3D370	child-list class Q, P's destructor, and a small flags class R
src/main/tu_3D640	geometry class S (sqrtf), then the music system: libmus player thread, genmidi.ptr/.wbk, .mbk bank class
src/main/tu_3EE50	libmus sound class (.bin) created by the music system
src/main/tu_3F580	class V wrapping tu_40790's player class
src/main/tu_3F820	sound-effect bank class (.ptr, .bfx, libmus player)
src/main/tu_40790	libmus player wrapper class W (vtable _vt.13MusSoundVoice)
src/main/tu_40CC0	shared base methods (.txt) and vtable D_80004264 of the 21-entry resource vtable family
src/main/tu_41770	circular queue of 16-byte entries (vtable _vt.15InputEventQueue)
src/main/tu_41CE0	class AA (38-entry vtable derived from tu_109C0, pi constants) and class BB (4 slots and two children, vtable at 0x50)
src/main/tu_42D90	class CC (vtable _vt.12DirectionPad) and path/string class DD ("\\")
src/main/tu_43DD0	file base class of the 16/21-entry resource vtables, and the JAM archive reader (LJAM)
```

## Outside scope

1. **tu_43DD0: two missing labels hide a boundary at `readLine__13GolFileSourcelPUcUlUlPUl`.** The scan marks
   `readLine__13GolFileSourcelPUcUlUlPUl` `ro-no` ("align") only because of two unlabeled pieces:
   - `.rodata` `80004870`-`80004887`, the string `"Error reading JAM file."`, which splat
     folded into the end of vtable `_vt.9GolStream`;
   - `.data` `80076620`, a pointer to that string, folded into the end of `gGolStreamSearchPaths`.

   Both start 0x10-aligned. Together with `gGolDirEntryHeapId` (the JAM class's heap static, set by
   `GolDirEntry_SetHeapId`), `D_80004888`, the `LJAM` string and vtable `_vt.13GolFileSource`, they look like the
   start of a JAM object's `.rodata` and `.data`. With labels `D_80004870` and `gJamReadErrorMessage`
   added and the scan re-run, `readLine__13GolFileSourcelPUcUlUlPUl` should come out `open+`. It follows the file base
   class's inline tail (`setCurrentDir__9GolStreamPCc`-`resetBufferRange__9GolStream`), and all its references are JAM-side,
   so the cut would be proven. Suggested owner of both labels: the JAM side.
2. **tu_3D640 `readSongNames__12MusMusicBankP7RomFile`, a possible boundary between classes T and U, currently `ro-no`.**
   The data verdict (shared `gMusicBankHeapId`) is real: T's `createMusicBank__14MusAudioDriver` reads U's heap static,
   likely through an inline `operator new`. The .rodata verdict "order" does not follow from the
   us or pal `%hi/%lo` references: T-side labels end at `_vt.14MusAudioDriver`, and U-side labels start at
   `D_80003EB0`. This is worth checking in `tu_scan.py` / `data_map` refs. The pattern suggests
   two objects: T has its own 16-entry vtable copy (`D_80003DB0`/`func_8003DCA4`) plus a tail
   before `readSongNames__12MusMusicBankP7RomFile`, and U has its own copy (`D_80003F00`/`func_8003E22C`) at the end.
3. **Owner of `gN64VertexArrayHeapId`.** The atlas assigns it to `src/main/tu_3B130`. Its setter
   `setVertexHeapId__14N64VertexArrayl` (called from `tu_7FE0`, like every class-static setter) is in tu_3B720's
   class N, so it is probably N's static (tu_3B720). The .data piece order does not change,
   because tu_3B130 and M have no other .data.
4. **Branch targets split off as functions.** These are labels inside the preceding function,
   not real starts, so their "uncalled" flag is spurious:
   - `func_80023E58` and `func_80023E60` are inside `isTranslucent__14GolModelEntity` (0x78 bytes in all). It
     reaches `func_80023E60` by `bnez`, and `func_80023E60` branches back to `func_80023E58`.
   - `func_8002BC64` is the return-0 path of `reserve__14N64DisplayListPP3GfxUl`.
   - `func_8003C868` is the return-0 path of `removeListener__11AudioDriverP13SoundListener`.
   - `func_80040DD4`, `func_80040E18` and `func_80040E88` are the return-0 paths of
     `push__15InputEventQueueP11InputDevicell`, `popNewest__15InputEventQueue` and `pop__15InputEventQueue`.

   None of them affects a cut.
5. **The 21-entry vtable copies and their inline virtual copies** (`_vt.18GolModelTextParser`/`_._18GolModelTextParser`,
   `_vt.19GolTextureSetParser`/`_._19GolTextureSetParser`, and so on) appear once per object. A global count of them may
   find more hidden boundaries in other batches. The same holds for the 16-entry family.
