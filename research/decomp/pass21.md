# Pass 21: readability: types, fields, the names left

Every game function matches since pass 20. This pass takes what phase 8 left open: the classes that are one class under two
names, about 960 `unkNN` fields, the `func_` and `Unk_` names, and the notes open from earlier passes.

The coordinator does the type unifications and every edit. Six workers research names read-only and propose; the coordinator
checks the proposals and applies them (`tools/field_rename.py`, `tools/atlas/method_rename.py`, `atlas.py rename --map`).

## Result
Both versions still match, `make lint` is clean and `make assets-check` rebuilds every file byte-identically.

| | Before | After |
|---|---|---|
| Unnamed fields (`unkNN`) in `include/types/` | 964 | 180 |
| `func_` rows in game TUs | 457 | 242 (20 of them the compiler's local copies) |
| `Unk_` classes | 15 | 4 |
| Unnamed `.data`/`.bss` objects in game TUs | 30 | 18 |

What is left is listed with its reason in the workers' notes ("Left unnamed"): never read, only zeroed, empty and not called, or
flag bits that nothing explains.

### Types
- One class under two names: `Unk_800CAA20` is `TrackObj`, `Unk_801476D4` `DirectionalLight`, `Unk_80003018` `N64Material`,
  `Unk_80123340` `N64Platform`, `Unk_800CA08C` `EffectType1Record`, `GolStreamBufferView` `GolStream`, `SortedTreeNode`
  `BspTree_Leaf`, `N64Model_NodeList` `BspTree`, `GolRenderDeviceCaps` `GolRenderDevice`, `CinemaColorRamp_Arg`
  `VertexColorAdjust`, `EffectRecordVec3` and `GameSubContext_Sub` `Vec3f`, `UiLevelIntro_Pair` `Vec2f`.
- Object classes named from the archive: class 6 `HouseObject`, 10 `BrightObject`, 13 `VehicleObject`, 15 `CharacterObject`, and the
  UI's 31 `UiBackgroundItem`. `ObjectDesc::kind` follows the second letter of the description's name (A animal, C person,
  O prop, S structure, V vehicle) in 285 of the 292 descriptions with such a name. Both are constants now: `include/ids/objects.h`.
- Values read through casts have their types: the render device and surface of `GolApp`, the map placement (`RouteMap`,
  `GameSubContext`, `UiLevelIntro`, `ObjectRecord_Props4`), `LevelDb`'s camera, the player's aim target, the effects' handles.
- 63 free functions with a `self` argument are methods: `GolSurface`'s 31, `MusAudioDriver`, `MusicPlayer`, `DirectionPad`,
  `GolModelBase`, `RouteMap` (17), `TextRenderer`, `RomFile`, `GolBoundingVolume`.

### Names that were wrong
- The chase camera is the camera behind the player, not the bike; its "gear" is the zoom preset.
- `GolModelEntity`'s yaw, pitch and "rotated" are texture scroll and environment mapping; its "animations" are LOD models.
- `Player`: "no target" is airborne, "ramp" is turbo, "fast" is the monster potion, "pause" is the Look button.
- `GameObject` flags: 4 awake, 8 always active, 0x40 movable, 0x80 pass-through, 0x200 the player.
- `TiledSurface`'s rows and columns were swapped, and the frustum's near and far corners.
- `GameSubContext` 0x10 is an automatic run through all levels, not the attract mode; 0xFE is the health, not the subscribers.

### What the ROM says about the original
- `BspTree_Leaf` has an array of two links: with two fields, `drawSortedModel` gets other registers.
- A vector is cleared last component first in six files and in the effect records: one `Vec3f::clear()`.
- `RouteMap::applyLevelPlacement` goes through small accessors: with direct stores it is short enough for `-O3` to move it.
- `GameSession::runFrame` sets `running` through its address (`setFlag`), and `GolFileParser::selectDriver` computes the archive's
  address as an integer; the plain forms compile differently.

### Tools
- `tools/field_rename.py` resolves each compiler error to its class, so a map of 780 fields is one pass; it renames named methods too.
- `tools/atlas/sync_mangled.py`: after a signature or a method's name changes, gives the atlas rows the compiler's names.
- `tools/comment_names.py`: `func_`/`D_` addresses in comments whose symbol has a name now.

### Open
- `GolAnimatedEntity` 0x90 and 0xAC are probably one struct twice (time, speed, animation, velocity, advances); not tried.
- `DirectionPad_Base` and `InputDevice::Callback` have the same three slots, with other return types: not proven to be one.
- `IdList` has the layout of `LevelTable`'s coin objects, in a class nothing uses.
- `GolFontBase` 0x2C is the font image's name, still read as a union of position and name.

## Assignments
A worker owns the `unkNN` fields of its headers (`include/types/`), and the `func_` rows of its TUs.

| Worker | Headers | TUs (`src/`) |
|---|---|---|
| R1 | `app`, `bsp_tree`, `gol_bounded_entity`, `gol_bsp_model_entity`, `gol_surface*`, `gol_texture_source`, `n64_scene`, `render/*`, `camera/*`, `surface/*`, `scene/*` | `main/`: `game_component`, `gol_app`, `n64_app`, `gol_*draw_state`, `gol_surface`, `gol_display_surface`, `tiled_surface`, `gol_render_device`, `n64_*`; `seg2/`: `bsp_tree`, `gol_bounding_volume`, `empty_virtuals` |
| R2 | `audio*`, `sfx`, `sound_front_end`, `mus_song`, `gdb_*`, `gol_animated_entity`, `gol_bin_parser`, `gol_bmp_file`, `gol_file_*`, `gol_font_base`, `gol_img_file`, `gol_material`, `gol_model_base`, `gol_skeleton_base`, `gol_stream`, `gol_string`, `n64_*vertex_array`, `n64_controller_system`, `n64_model`, `pak_*`, `save_file_system`, `input/*`, `util/*` | the rest of `main/` except G's; `seg2/`: `gol_skeleton_base`, `gol_image_database`, `gol_material_database` |
| G | `game` (except `RouteMap`), `game_session*`, `game_settings`, `game_state`, `*_state`, `level_*`, `round_clock`, `demo_recording`, `world_level_db`, `flag_mask`, `id_list` | `main/`: `game_context`, `game_session_base`, `game_sub_context`; `seg2/`: `game_session*`, `level_*`, `round_clock`, `demo_recording`, `pak_save_menu` |
| P | `player`, `chase_camera`, `camera_driver`, `camera_input`, `camera_rig`, `*_motion`, `route`, `path`, `tutorial`, `collision_*`, `ground_table`, `input_handler`, `menu_input` | `seg2/`: `player`, `player_input`, `chase_camera`, `camera_*`, `path`, `region`, `house`, `tutorial`, `collision_grid`, `input_router`, `menu_input` |
| U | `game.h`'s `RouteMap`, `ui_*`, `round_hud`, `cheat_codes`, `controller_pak_menu`, `headline_db`, `text_renderer`, `level_sign`, `menu_name_entry`, `game_object*`, `object_record*`, `object_table`, `dispatch_entity`, `object_record_props` | `seg2/`: `ui_*`, `headline_*`, `round_hud`, `route_map`, `controller_pak_menu`, `cheat_codes`, `object_*` (not `object_desc*`), `game_object*`; `seg3/`: `menu_*`, `level_sign`, `ui_*` |
| E | `effect*`, `model_effect_record`, `palette_cycle_record`, `particle_*`, `trail*`, `cinema_*` (not `cinema_state`), `gol_movie_set`, `world`, `track_obj*` | `seg2/`: `obb_loader`, `odb_reader`, `track_obj_manager`, `object_desc*`, `trail_effect`; `seg3/`: `cinema_*`, `particle_*`, `movie*`, `world` |

## Brief (each worker)

You work read-only in the main checkout beside five other workers. The coordinator edits `include/` and `src/` at the same time
(the classes still named `Unk_<vram>`, `game_component`'s and `ui_background_item`'s classes): leave those classes to it.

1. No builds, no compilers, no `make`, no splat, no `wibo`, no subagents, no git commands that change anything. Read, grep,
   `tools/atlas/atlas.py show`, small read-only scripts. Scratch files go only in your own scratch directory.
2. Read `CLAUDE.md`, `atlas/README.md`, this file; then, for each TU, its source, header and note (`research/decomp/<seg>_<tu>.md`).
3. For each `unkNN` field: find every read and write (the field's class, its subclasses, friends and callers; the same `unkNN`
   exists in many classes, so check the object's type). Name it from what the code does with it. Evidence, strongest first: strings,
   keywords of the file format (`docs/resources.md`, `tools/assets/keywords/`, `include/ids/`), SDK constants, named callees and
   callers, behaviour; then a related project's name (lego-racers, paperboy-n64; it is evidence, not proof).
4. For each `func_` row: name it if its role is clear. A getter/setter of a field takes the field's name (`getX`, `setX`, `isX`),
   so name the two together. Leave alone: rows whose note says "local copy", and empty bodies that nothing calls.
5. Keep the placeholder when the role is not clear: never read, only zeroed, one ambiguous use. A wrong name is worse than `unkNN`.
   Say what is known in the notes file instead.
6. Style: fields, methods camelCase (`isX`/`hasX` for flags, a unit or sense in the comment, not in the name); free functions
   `Subsystem_Verb`. A new name must not be a member of the class, its bases or subclasses, nor a macro. Check the methods that
   use the field without `this->`: if a parameter or a local has the new name, choose another name or say so in the `why` column.
7. Look for what is wrong, too: comments and notes the code contradicts, a field with the wrong type (pointer typed `s32`,
   `f32` read through a cast), two classes for one, two fields that are one array or vector.

Deliver three files in `research/naming/` (tab-separated, `#` comments allowed), and nothing else in the repo:
- `pass21_<W>_fields.tsv`: `Class  old  new  why`. `Class` is the class whose body declares the field.
- `pass21_<W>_names.tsv`: `kind  old  new  status  why`: kind `func` (free function), `method` (`func_X  newName`), `vslot`
  (`Root::vfuncN  newName`), `data`, `class`; status `tentative`, or `named` with direct evidence (a string that names it, SDK source).
- `pass21_<W>_notes.md`: type changes (class, offset, now, should be, the code that proves it), wrong comments (file:line, the
  correction), unifications, and what stays unnamed and why, in one line each.

`why` is the evidence in one short phrase with the function that shows it. Your final message: the counts, and the findings
the coordinator must decide on (at most 15 lines).
