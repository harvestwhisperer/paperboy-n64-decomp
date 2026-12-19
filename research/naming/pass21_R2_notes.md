# Pass 21, R2: notes

Evidence is the C++ in `src/`. Line numbers are those of the tree when this was written.

## Types

| Class | Offset | Now | Should be | Evidence |
|---|---|---|---|---|
| `InputDevice::func_80041D0C` | | method of `InputDevice` reading `listeners[1]` | `u32 InputEvent::getCodeType()`, `return code & 0xF0000000` | offset 4 of an `InputDevice` is a pointer, whose top nibble means nothing; offset 4 of `InputEvent` is `code`; `Input_GetCodeType`, the same mask on a plain code, follows it in the ROM |
| `GolStreamBufferView` | all | a struct of its own | `GolStream` (0x18 `bufferStart`, 0x1C `bufferEnd`, 0x20 `buffer`) | `GolFileParser::selectDriver` stores `gGolStreamArchives[archiveIndex]`'s first word, `GolFileSource::io`, a `GolStream*`; `driver` is the archive's stream |
| `N64Model_NodeList`, `_Item` | all | structs of their own | `BspTree`, `BspTree_Node` | `N64RenderContext` (n64_render_context.cpp:491) casts its tree for `computeMaxDlSize`; count, array and 0x20 stride agree. The parameter type changes the mangled name |
| `CinemaColorRamp_Arg` | all | a struct of its own | `VertexColorAdjust` | `CinemaColorRamp::apply` passes it through `adjustColors(void*)` to `N64VertexArray::adjustColors`; `unk18` of the ramp is the shifts, `value` the added colour |
| `GolWorldEntity`, `GolModelEntity`, `GolEntityGroup` `::adjustColors` | | `void*` | `VertexColorAdjust*` | `GolModelEntity::adjustColors` casts it; changes three mangled names |
| `GolImgFile` | 0x98 | four `u8` | `ColorRGBA keyColor` | the constructor clears the four as it clears `keyReplaceColor`; `setupConversion` fills r, g, b. Then drop the `keyRed/keyGreen/keyBlue` rows. Not compiled |
| `GolAnimatedEntity` | 0x90, 0xAC | two runs of fields | one struct twice (time, speed, animation, velocity, advances; 0x1C bytes) | `update` and `playAnim` copy the second run to the first when a blend ends. Not compiled |
| `GolFontBase` | 0x2C | union `GolFontBase_Pos`, "pen position" | an 8-character resource name (`GolResourceName`) | `GolFontTable::load` stores the FDB image name; `createFromTable` passes it to `build` as the file name. The word copy there (`coords`) may still need the union |
| `GolFontBase_DrawPos` | | position and flag | the name and its terminating 0 | `createFromTable` |
| `InputDevice` | 0x00 | `void* listeners[4]` | `DirectionPad* listeners[4]` | the only calls on them are `DirectionPad_Tick` and `DirectionPad_OnKeyRepeat` |
| `MusAudioDriver` | 0x74 | `void* sched` | `OSSched*` | `init` casts it for `osScAddClient` |
| `SfxBank_ReadSrb` | parameter 2 | `void*` | `SfxBank*` | cast at both uses |
| `DrawCallback_Batch` (R1's) | 0x10 | `s32` | `GdbModelIndexArray::Indices*` in `unkCC8` | `N64Model::drawTransformed` stores `faces->unk8`; in `unkCAC` `transformVertices` stores a slot there, so it needs a union |

`DirectionPad_Base` and `InputDevice::Callback` have the same three slots and arguments (pressed, released, repeat; device, code,
time). They may be one interface; the return types differ (`s32` 1, `InputEvent*`) and nothing uses a `DirectionPad` as a
`Callback`, so it is not proven. `DirectionPad`'s `userData` parameter is the time (`DirectionPad_Tick` sends `timestamp` there).

## Wrong names outside the maps

- `N64RenderContext_isBillboard` (n64_render_context.cpp:106): types 2 and 3 are the vertex arrays with normals
  (`N64LitVertexArray`, `N64ColorNormalVertexArray`; `GolModelBase::hasNormals` is the same test), and the caller turns lighting on.
  It is "has normals"; `emitModel`'s local `billboard` is "lit". R1's file.
- WDB keywords 0x3F `Spin` and 0x4C `Rotated` (`tools/assets/keywords/WDB.tsv`, `include/ids/tokens/wdb.h`, `docs/resources.md`:1233):
  texture scroll speed (s, t) and environment mapping, with the `GolModelEntity` methods. `World_Object::unk58`/`unk5C`
  (world.h:57) are the two scroll speeds (E's header).
- `ControllerDevice::pakPresent`, `isPakPresent`, `mapPakResult`, `pakInit`, `pakCheck`: the Rumble Pak (they run `motorInit`,
  `motorForceStop`); `InputRouter::hasRumblePak` calls `pakInit`.
- `GolFileParser::selectDriver`: `GolBinParser`'s opens the file; the base's only takes the archive stream.
- `CinemaScene::placeListener`: the local `up` is the camera's forward, `dir` its negated up vector.
- `InputHandler::unk34` and `unk44` (P's header): the keyboard's and the pad's axis buttons (`calcAxes`).
- `PakFileSystem::attach(arg0, mode, hasInit)`: manager, port, plugged (`PakManager::attach`). `setStateFromPfsError(mode)`: the
  libultra error. `pak_file_system.cpp`'s locals `unk4`, `unkA`, `unkC` are the controller system, company code and game code.
- `RomFile::openRom(arg1..arg4)`: ROM address, size, open flags, buffer size.

## Wrong or stale comments

- `include/types/audio_driver.h`:22, 23: `unk4`, `unk8` in comments become `listeners`, `activeListeners`; :32 flags: 1 initialised, 4 mono.
- `include/types/gol_font_base.h`:11 "The pen position": the font image's name. :30 "(vfunc3)": `getStrip`.
- `include/types/gol_model_entity.h`:13 "yaw/pitch spin": texture scroll.
- `include/types/world.h`:57-59: as above.
- `include/types/n64_model.h`:16: the list is the BSP tree. :27 `GolModelBase::unkC` is `positions`; :28 `unk20` is `commands`, whose
  kinds are 0 load vertices, 1 faces, 4 material, 5 bone, 6 end.
- `src/main/n64_model.cpp`:652: "any used entry" is every leaf, and each pass counts the whole command list, not the leaf's run;
  :653 1 is a vertex load, n / 2 + n % 2 the faces, 2 a bone. :701 "triangles (0), strips (1)": vertex loads (0), faces (1).
- `src/main/gol_bmp_file.cpp`:209: `unk68` is `paletteCount`.
- `include/types/util/input_event_queue.h`:17: `vfunc5` is `allocate`, `D_80076170` `gInputEventQueueHeapId`.
- `include/types/util/string_hash_table.h`:21: `vfunc3` is `allocate`, `D_80076380` `gStringHashTableHeapId`.
- `include/types/gol_img_file_writer.h`:8-10: `vfunc3` `open`, `vfunc5` `getExtension`, `unk5B0` `path`, `vfunc4` `close`, `vfunc10` `writeImage`.
- `include/types/gol_skeleton_base.h`:12-13: `vfunc4` `allocTransforms`, `vfunc7` `getTransform`, `vfunc5` `load`, `vfunc6` `copyFrom`.
- `include/types/gol_texture_set.h`:12 (`vfunc6`, `vfunc11`) and `n64_material_set.h`:18-19 (`vfunc8` `load`, `vfunc9` `createFromSource`,
  `vfunc10` `createDefault`): slot numbers for named slots.
- `src/seg2/gol_image_database.cpp`:118 (the destructor's row) and `src/main/n64_material_set.cpp` (above the destructor, and the atlas
  note of `_vt.14N64MaterialSet`): renames long done.
- `research/decomp/main_sound_system_base.md` and `main_sound_listener.md`: their open questions (the two floats, flag 4, the axes) are
  answered by the rows here. Flag 2 stays open.

## Left unnamed

- `AudioDriver` flag 2 and `func_8003C9A0`: tested only, never set.
- `MusSong::unk24`: no reader or writer. `MusSong::vfunc8` (`func_8003E438`): empty, uncalled.
- `SfxBank::unk6`, `SoundFrontEnd::unk10`, `GolImgFile::unk64`, `GolBinParser::unk650`: only zeroed.
- `GolImgFile::unk9B`: only zeroed (the key colour's alpha by position).
- `GolImgFile::unk5A4`, `func_8001E960`, `func_8001E968`: choose `remapRowIdx4Alt` over `remapRowIdx4`, whose bodies are the same here.
- `GolMaterial::unk10`, `func_800211A4`, `func_800211B0`, `func_80021194`: a word with a "set" flag (0x40000); nothing calls them.
- `GolMaterial::func_80021148`, `func_80021158`, `func_80021254`, `func_8002129C`, `func_800212AC`, `func_800212BC`: tests of flags the N64
  renderer never reads (MDB `Flag200000`, `Flag80000`, `Flag4000`, `Flag20000`, `Flag10000`, `Flag8000`).
- `GolTexture::func_8002923C` (0x1000), `func_8002926C` (0x200), `func_80029278` (0x100), `func_80029290` (2): flags without another reader.
- `GolSkeletonBase::unk14`, `func_8012510C`, `func_80125104`: a word with an uncalled getter and setter. `vfunc12`: empty.
- `GolAnimatedEntity::func_8002024C`/`func_80020234`: set and clear flag 0x200000, which nothing reads.
- `GolModelEntity::func_8002491C`/`func_80024908`/`func_8002492C` (flag 2, set from WDB 0x42) and `func_800248BC`/`func_800248CC` (0x10): no reader.
- `GolFileParser::unk3C`, `func_800469AC`: a float nothing writes. `unk84`: only its first byte is cleared.
- `FileInfo::unk2C`: `getFileInfo` does not fill it and nothing reads it.
- `InputDevice::unk10`, `func_80041C98`: zeroed and returned. `unk50`, `func_80041CB0`, `func_80041C80`: `ControllerDevice` sets 2; one value
  does not tell a subtype from a count.
- `InputManager::unk18`, `func_8004210C`, `func_80042148`: an uncalled getter and setter per device. `unk2C`, `unk30`, `func_80042174`,
  `func_80042168`: zeroed and returned.
- `InputDevice::vfunc14`-`vfunc18`, `vfunc21`-`vfunc26`: empty or 0, uncalled. `vfunc27`/`28`/`31` set, clear and return `flagB8`,
  `vfunc29`/`30`/`32` `flagBC`: uncalled, and nothing else reads the two flags.
- `SaveGameFile::func_80045934`: returns 8, "File not found", as `open` does; uncalled (perhaps its `rawFindFile`).
- `func_8004BF54` (sfx_voice), `GolString::func_800101F0`: empty, uncalled.
