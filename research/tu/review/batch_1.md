# TU review, batch 1 (main: nnsched … gol_material)

I reviewed all 23 TUs. I read the asm for every TU that has a candidate. math, gol_bmp_file, gol_camera_base,
gol_draw_state, gol_display_surface, gdb_model_index_array_base, gol_font_base and gol_img_file got a shorter look: their candidates are all
inside one class or one homogeneous module.

How to read the evidence:

- **Rodata junk.** An unreferenced, non-zero gap in `.rodata` whose bytes differ between us and pal
  is linker fill. It is a sure object boundary, the same as a `.text` pad. I found two of them inside
  TUs, at 0x80000B68 (game_component) and 0x800018F8 (gol_animated_entity).
- **Rodata ordering is weak evidence here.** Vtables sit at the end of an object's rodata (game_sub_context,
  game_music, game_close_archives, game_component), or straight after the functions that first need them (gol_camera_base:
  floats of __13GolCameraBase follow the vtable). So "vtable before a later function's constants" does
  not separate objects.
- **Inline-virtual copy.** The 0x1C-byte inline-virtual copy that calls rom_file has 7 identical
  copies: 800091EC, 8000CB14, 8001EBD0, 8003DCA4, 8003E22C, 8003FB6C, 80045F18. The variant that
  calls `_._13GolFileParser` has 19 copies: 80011614, 80020F18, 80021904, … Each copy sits in the object
  that emits the loader vtable holding it, usually at or near the object's end (kind f).

## src/main/nnsched

- **Purpose:** an RCP/VI scheduler derived from the SDK `sched.c`. nnScCreateScheduler creates the
  message queues and registers `osViSetEvent(…, 0x29A)`, `osSetEventMesg(OS_EVENT_SP, …, 0x29B)` and
  `OS_EVENT_DP` with 0x29C. These are the SDK's VIDEO_MSG 666, RSP_DONE_MSG 667 and RDP_DONE_MSG 668.
  nnScEventHandler is the main loop (`osSpTaskYield`, `osViSwapBuffer`).
- **Name evidence (tentative):**
  - nnScAddClient adds a client to the list at +0x668 under `osSetIntMask`, like `osScAddClient`.
  - nnScRemoveClient removes one, like `osScRemoveClient`.
  - nnScGetGfxMQ and nnScGetAudioMQ return `sc+0x40` and `sc+0x8` (queue getters, like `osScGetCmdQ`).
- **Rejected:**
  - 800072E0, 80007370, 800073D0: same scheduler struct and client list as func_80006A60. No cut.

## src/main/pak_note_name

- **Purpose:** the main application object.
  - It creates the subsystems (Game_InitHeaps).
  - It reports errors ("Invalid error condition", "Out of memory error occured", …).
  - It loads segments: mainLoop__11GameContext does PI DMA and cache invalidation; Seg2_RunConstructors runs seg2's
    ctor list.
  - It holds the "Paperboy" message queue (createApp__11GameContextlPPUc).
  - It has the ctor 80007898 and the dtor 800078B8.
- **Cut, likely: func_80007660.**
  - Sections are silent (`open`).
  - Pak_NoteNameToAscii and Pak_AsciiToNoteName convert between N64 font codes and ASCII: 0x0F = space,
    0x10–0x19 digits, 0x1A–0x33 A–Z. They are the Controller Pak note-name character codes.
  - Both are called only from pak_file_system (a save/file-list module). They call nothing in the TU, and
    nothing in the TU calls them (kinds b and e).

## src/main/game_close_archives

- **Purpose:**
  - Game_CloseArchives is a free function. It runs resetRoot__13GolFileSource over the 0x34-byte entries of
    `(*gGameContextPtr)->0x48`, then copies "GAMEDATA" into the current-directory buffer D_80076404.
  - The rest is a small class with vtable _vt.15GameSessionBase: dtor 80008230, ctor 8000827C, setters on
    +0x8/+0xC. Its base methods are the 12 empty stubs in game_component.
- **Cut, likely: func_80008230.**
  - The verdict is `open+`: the string at 0x80000670 (0x10 bytes) is used only by 800081A0, and the
    vtable at 0x80000680 only by the class.
  - The two sides share no callers (800081A0 is called from game_state_machine; the class from game_session and
    session_runner) and do not call each other.
  - The semantic evidence is only moderate, so I rate this likely rather than proven.

## src/main/game_sub_context

- **Purpose:** the game-flow singleton class.
  - __14GameSubContext stores `this` in gGameSubContext; _._14GameSubContext (its deleting dtor) clears it.
  - Strings: "TITLES", "PLAYER", "GAMEEND", "\GameData\nothing.txt".
  - Its sub-object vtable D_80000770 ends with the inline copy 800091EC.
- **Rejected:**
  - 800091C0 (`open`): it is the destructor matching ctor 800082B0 (both write the private global
    gGameSubContext, kind d). D_80000770 is stored by 800085B8 (left of the cut) and holds 800091EC (right).

## src/main/game_music

- **Purpose:** an audio-manager singleton.
  - It sets audio paths ("GAMEDATA\AUDIO\AUDION64", "GAMEMSC", "GAMEDATA").
  - Its class has vtable _vt.9GameMusic, derived from sound_source's class.
  - Ctor 80009458 and dtor 8000942C set and clear gGameMusic; 800094A0 returns D_8006AB20.
- **Rejected:**
  - 80009270: the helper 80009210 is called only by 80009270 and 800092F8, which both lie to the right.
  - 800094A0: it is the getter of the singleton gGameMusic that 8000942C and 80009458 write.

## src/main/game_component

- **Purpose (two objects):**
  1. 8000C660–8000CB14: 12 empty virtual stubs, then an abstract base class.
     - The stubs are inherited unchanged by _vt.11GameContext, _vt.15GameSessionBase and D_800B1938.
     - The base class has vtable _vt.6GolApp (with pure virtuals), dtor C7D4 and ctor C8E0.
     - C8E0 builds two members with vtable D_80000AE0.
     - Then come the unused accessors C9B8–CB08 on the same fields (+0x68…+0x98), and the inline copy
       CB14 (in D_80000AE0).
  2. 8000CB30–8000D6B4:
     - The static object gN64Platform: ctor-list CB30, dtor-list CB60. Its derived vtable is
       _vt.11N64Platform in n64_platform; its base is the abstract _vt.11GolPlatform with dtor D120.
     - The derived display/system class with vtable _vt.6N64App: ctor D0B0 (called from pak_note_name),
       dtor D040. CB9C reads `osTvType`; the class also uses `osGetTime`.
     - Generic string utilities D150–D620:
       - D150 parses a decimal string to a float.
       - D270/D2C0/D2FC/D374/D454/D490/D508 handle 8.3 names around ".".
       - D5CC joins name "." ext.
       - D620 is a bounded strcat.
       - They are called from about 40 seg2/seg3 TUs.
     - The random seed D690: `gRandIndex = osGetTime() & 0x3FF`. It indexes the 1024-entry random
       table D_8006ADE0.
- **Cut, proven: func_8000CB30.**
  - `.rodata` has junk at 0x80000B68–0x80000B70, after the 0x88-byte vtable D_80000AE0. In us it is
    "ere open"; in pal it is 0D0A0D0A 0D0A0D0A. So _vt.6GolApp/D_80000AE0 end one object and
    D_80000B70 starts the next. That pins the cut between C8E0 (last user of D_80000AE0) and CB60
    (first user of _vt.11GolPlatform).
  - Among the aligned starts there, only CB30 lies after CB14, the inline copy that belongs with
    vtable D_80000AE0 (kind f, the same placement as 800091EC at the end of game_sub_context).
  - Kind c: _vt.6N64App's class derives from _vt.6GolApp's. It inherits C71C and C780 and calls the base
    ctor and dtor C8E0/C7D4 across the cut, which is ordinary cross-file inheritance.
  - Kind g: the cut puts the ctor/dtor pair in the second object.
- **Rejected:**
  - C670…C6B0: inside the run of 12 stubs.
  - C780: base-class method in D_80000A60.
  - CA60, CAB0, CAE0, CAF0: inside the accessor run of the base class.
  - D620: string helper with the same callers as D5CC.
- **Weak alternatives (not proposed):**
  - C6C0: the 12 stubs form a different class from the abstract base, but the sections are silent.
  - D690: the random seed after the string helpers. It uses its own .data, but sections are silent
    on the left.
- **Blocked by an artifact:** D150 (start of the string utilities). See "Outside scope".

## src/main/math

- **Purpose:** vector/matrix maths.
  - Matrix multiplies, normalisation with `sqrtf`, rotation from angles with `sinf`/`cosf`.
  - vec3_normalize is called from about 30 TUs.
  - The float constants are in exact function order. The acos table gAcosTable starts at π.
- **Rejected:**
  - DD20, E130: sections silent, same module.
  - E6A0 (`open+`): its rodata starts at 0x80000D30 only because E130 and E3E4 each use exactly 8
    floats. E6A0 and F858 share the private table gAcosTable (kind d, against).

## src/main/gol_string

- **Purpose:** a 16-bit (wide) string class plus wide-char helpers. Members: buffer +0, capacity
  +4, start +6, end +8. The helpers are wstr↔str copy, wide itoa (800107E8–8001091C), wstrcmp and
  wstrlen.
- **Rejected:**
  - 800101F0, 80010280, 800103F0, 800105E0, 80010680: all on the same struct.
  - 80010640: called by 80010680 and 800106BC, on both sides.

## src/main/gol_common_draw_state

- **Purpose:**
  1. 80010970–80010C74: a class with vtable _vt.18GolCommonDrawState (33 entries).
     - Its ctor C14 calls the base ctor __12GolDrawState (gol_draw_state).
     - It has a child list (+0x18 head, +0x44 next: A10 removes, A6C adds), stubs, and accessors.
  2. 80010C90–80010F34: a 0x34-byte key/element struct.
     - C90 parses it with the gol_file_parser tokenizer and a jump table.
     - E74/E90 set and get the vec3 at +0x28; EAC wraps time against +0x26; EF0 initialises it.
     - The .adb class (gol_animation_table) uses it as an array element, and so do gol_animated_entity, track_obj_manager and
       scripted_object.
- **Cut, proven: func_80010C90.**
  - The verdict is `open+`: vtable _vt.18GolCommonDrawState lies at 0x80000DA0–0x80000EB0; jtbl_80000EB0 and the
    floats ED0/ED4 serve the right side.
  - Kind b: the caller sets are disjoint (left: n64_draw_state, n64_render_context, gol_surface_device; right: gol_animation_table,
    gol_animated_entity, track_obj, track_obj_manager, scripted_object), and there are no cross calls.
  - Kind c/e: a polymorphic list class against a plain data struct.
  - Kind e: the same "element file, then database file" pattern appears in gol_material (Material, then
    the .gdb loader).
- **Rejected:**
  - 80010980…80010A00: stub run in D_80000DA0.
  - A10: list helper on the class's +0x18/+0x44.
  - B60, BC0: in D_80000DA0.
  - C50: C5C–C74 that follow it are in D_80000DA0.

## src/main/gol_animation_table

- **Purpose:** the ".adb" animation-database class.
  - It holds an array of 0x34-byte elements (the struct from gol_common_draw_state) at +0x28, with the count at
    +0x2C.
  - It has a loader vtable _vt.22GolAnimationTextParser with the inline copy 80011614.
  - 80011500 is the global setter for gAnimationTableHeap, called from pak_note_name.
  - The rest are accessors.
  - The TU-end junk in `.rodata` at 0x80000FD8 reads "version ".
- **Rejected:**
  - 80011630, 800116D0, 800117C0, 80011870: all accessors of the same +0x28/+0x2C array.

## src/main/gol_bmp_file

- **Purpose:** the ".bmp" image reader class with vtable D_80001068. Its ctor 80013A70 is used for the
  static gBmpReader in tiled_surface.
- **Rejected:**
  - 80013AB0: in _vt.10GolBmpFile together with every other function of the TU.

## src/main/gol_camera_base

- **Purpose:** a class with vtable D_800010C8.
  - It does transform/orientation work: `sinf`/`cosf`, a π/360 constant, and math maths.
  - It has float members at +0x4…+0x20 and flags at +0x2C, with a run of accessors.
- **Rejected:**
  - 80015050, 80015090, 800150C0, 80015160, 80015180, 80015210, 800153A0, 800153D0: all are accessors
    or thunks on the same +0x2C flags and +0x0 sub-object vtable.

## src/main/gol_surface_format

- **Purpose:** pixel-format channel-mask helpers. They take the shift or width of the masks at
  +0/+4/+8/+C/+10 and +14, and extract or pack components (80015510, 80015730). The callers are
  image classes in gol_surface, gol_img_file and gol_render_device.
- **Rejected:**
  - Every `open` start is in the same homogeneous helper set.
  - 800159A0 and 80015B10 are not function starts (see "Outside scope").

## src/main/gol_transform_base

- **Purpose:** an abstract list-node base class.
  - Vtable _vt.16GolTransformBase holds only pure virtuals.
  - The ctor is 80015D44. 80015CC0 unlinks a node and 80015D20 links one.
- **Rejected:**
  - 80015CE0: not a function start.
  - 80015D20: works on the same list fields as 80015CC0.

## src/main/gol_surface

- **Purpose:** an image/surface base class.
  - Vtable _vt.10GolSurface is inherited by about 10 classes.
  - It has a pixel-format descriptor at +0, dimensions and flags up to +0x28, and the vtable at +0x2C.
  - The rest are accessors and thunks into gol_surface_format.
- **Rejected:**
  - All `open` starts are in the accessor tail on the same fields.

## src/main/gol_draw_state

- **Purpose:** the base class with vtable _vt.12GolDrawState (list/owner management), base of gol_common_draw_state's
  class. It ends in an accessor tail.
- **Rejected:**
  - 80016890, 800168C0, 800168D0, 80016A60: all in D_800012D0.
  - The tail candidates are accessors.

## src/main/gol_display_surface

- **Purpose:** a small image-derived class with vtable _vt.17GolDisplaySurface (base in gol_surface).
- **Rejected:**
  - 80016C70: an inline copy at the end.

## src/main/gdb_model_index_array_base

- **Purpose:** a small class with vtable D_800013A0.
- **Rejected:**
  - 80016CF0: an inline copy with 12 identical copies elsewhere.

## src/main/gol_font_base

- **Purpose:** the font class ("Incomplete font image: %s\nmissing character %x\n").
  - Vtable _vt.11GolFontBase; static instance sFontTexture with ctor/dtor 80018F2C/80018F6C.
  - The rest are font accessors (colour +0x38, flags +0x28).
- **Rejected:**
  - 80019DB0, 80019E00: font accessors in the tail.

## src/main/tiled_surface

- **Purpose:** an image/texture class with vtable D_800015D0.
  - Static instances gBmpReader (the .bmp reader from gol_bmp_file) and gTgaReader (gol_tga_file), with
    ctor/dtor 8001AD40/8001AD6C.
  - The tail accessors work on +0x38/+0x3C flags, the +0x3E name and the +0x28–0x34 size.
- **Rejected:**
  - All `open` starts are in the same accessor tail.

## src/main/gol_img_file

- **Purpose:** the ".img" image class.
  - Its loader is 8001DEC0. 8001BAE0 dispatches to about 15 pixel-format converters.
  - Strings: "\nFile: " and ".img".
  - Vtable D_80001728. The inline copy 8001EBD0 (in D_80001778) is the last function.
- **Rejected:**
  - The tail candidates are accessors and pixel-format thunks; they share D_80001628 with the rest.

## src/main/gol_animated_entity

- **Purpose (two objects):**
  1. 8001EBF0–8001FFC8 and 8002004C–800203DC: an animated-object class.
     - Vtable _vt.17GolAnimatedEntity, ctor 8002004C. Its base methods are in gol_material and gol_model_base.
     - It samples .adb keys through 80020860/80020B00.
     - It ends in accessors. 80020330–800203DC use the helper 8001FF28.
  2. 80020410–80020F34: the ".adb" loader/sampler.
     - 80020410 loads "<name>.adb"; 80020548 parses it (also called from gol_animation_table).
     - 80020860/80020B00 interpolate position and rotation keys.
     - 80020DA4 is the global setter for gTrackDataHeap, called from pak_note_name.
     - 80020DB0–80020EF8 are helpers that gol_animation_table calls.
     - Loader vtable _vt.18GolTrackTextParser; its inline copy 80020F18 ends the object.
- **Cut, proven: func_80020410.**
  - `.rodata` has junk at 0x800018F8–0x80001900: 80009F20 80009F20 in us, "ocated;\r" in pal. No
    alignment inside one object needs this gap (D_80001900 is a word). So D_800018F4 (used by
    8001FFC8) ends one object and D_80001900 (used by 80020410/80020548) starts the next.
  - Every caller of the static-looking helper 8001FF28 (80020330, 8002036C, 800203A0, 800203DC) must
    stay on the left. That leaves 80020410 as the only aligned start in the allowed range; it is also
    the first user of the new rodata.
  - Kind d: the private .data gTrackDataHeap is used only on the right.
  - Kind e: the right side matches the .adb/.gdb loader pattern of gol_animation_table and gol_material
    (loader vtable with 21 entries, a global setter called from pak_note_name, the inline copy).
  - **Against:** 80020860/80020B00 (right side) have no caller outside the TU, and the left side calls
    them. As public sampling methods of the .adb class this is plausible. The rodata junk outweighs it.
- **Rejected:**
  - FC50, 200B0, 200C0, 20130, 201F0, 20260, 202E0–20330, 203A0: they would separate 8001FF28 from
    its callers, or fall before the rodata boundary.
  - 20DB0, 20E40: 80020410 calls 80020E40.

## src/main/gol_material

- **Purpose (three objects proposed):**
  1. 80020F40–80021374: the Material class.
     - Vtable _vt.11GolMaterial holds only its dtor 800210B4; the ctor is 800210E4.
     - It has a texture pointer at +0, flags at +4, colours at +8, and bytes at +0x1C–0x1F.
     - 20F40/20FA4 are copy and merge helpers. The rest are accessors.
  2. 80021380–80021904: the ".gdb" material-library loader.
     - String "<name>: Material assignment failed".
     - Global setter 8002151C (gMaterialTableHeap, called from pak_note_name).
     - Loader vtable _vt.21GolMaterialTextParser; its inline copy 80021904 is last.
  3. 80021920–80022844: a 3D-object base class.
     - Its methods fill _vt.17GolOrientedEntity (ctor 80022590) and are inherited by _vt.17GolAnimatedEntity (gol_animated_entity),
       _vt.14GolModelEntity (gol_model_base) and _vt.17GolBspModelEntity (gol_bsp_model_entity).
     - It uses math maths.
- **Cut, proven: func_80021380.**
  - The verdict is `open+`: the 0x10-byte vtable _vt.11GolMaterial is the Material object's only rodata;
    0x800019E0 onwards belongs to the loader.
  - Kind b: the call graphs are disjoint.
  - Kind c: two classes, each with its own vtable, and neither table spans the cut.
  - Kind e: this is the same "element type, then database loader" split that gol_common_draw_state[C90…] and
    gol_animation_table show across a sure pad.
- **Cut, proven: func_80021920.**
  - The verdict is `open+`: the loader's rodata ends with vtable _vt.21GolMaterialTextParser at 0x80001AC0; the right
    side has vtable _vt.17GolOrientedEntity and the floats at 0x80001B60.
  - Kind f: the loader's inline copy 80021904 sits directly before the cut, as 80020F18 does at the
    end of gol_animated_entity's loader.
  - Kind c: everything right of the cut fills 3D-object vtables. Nothing left of it does.
  - Kind e: different callers (left: gol_model_base, track_obj_manager, text_renderer, n64_scene; right: vtables,
    player, trail).
- **Rejected:**
  - 21180, 211B0, 211E0, 21260, 21290, 212E0, 21310, 21320, 21350: Material accessors.
  - 218F0: the loader's init.
  - 220D0: _vt.17GolOrientedEntity holds methods on both sides of it.

## Outside scope

- **Branch targets split as functions.** These labels are branch targets inside the previous
  function (`b…`/`bnel` to the label), not function starts. Their sheet rows, and the `open`
  verdicts at 800159A0 and 80015B10, are spurious.
  - func_8000D200 is the tail of func_8000D150.
  - func_8001093C is the "return 0" tail of func_8001091C.
  - In gol_surface_format: 800159A0, 800159F4, 80015A64, 80015A9C, 80015B10, 80015B80, 80015BD4, 80015C28 and
    80015C7C are the tails of 8001596C, 800159E0, 80015A50, 80015A88, 80015AC0, 80015B6C, 80015BC0,
    80015C14 and 80015C68.
  - In gol_transform_base: 80015CE0 and 80015CF4 are tails of 80015CC0.
  - In gol_font_base: 80017964 and 8001796C are tails of 800178D0; 800190B0 is the tail of 8001908C.
  - In tiled_surface: 8001ADC0 and 8001ADD0 are tails of 8001ADA0.
  - In gol_img_file: 8001EA0C is the tail of 8001E9A4.
  - In gol_animated_entity: 800200E4, 80020124, 8002016C, 800201E4 and 800202D8 are tails of 800200C0, 80020104,
    8002014C, 800201C4 and 800202B8.
- **Spurious `ro:order` from cross-TU constant references.** The scan counts these as the TU's own
  rodata.
  - game_component: _GLOBAL_.I.src_main_n64_app.cpp and __6N64App reference _vt.11N64Platform, a vtable in n64_platform's rodata. That
    makes D150, D200, D270 and D2C0 `ro-no ro:order`.
  - Without _vt.11N64Platform, a cut at **Str_ParseFixed** would be `open+`: the left side uses D_80000B70,
    _vt.6N64App and _vt.11GolPlatform; the right uses the 0x10-aligned D_80000CE0 "." and gEmptyName "".
  - Semantically D150–D690 are generic string/8.3-name utilities with no calls to or from the
    _vt.6N64App class, and callers in about 40 seg2/seg3 TUs.
  - I would rate it likely. The coordinator should rescan with foreign labels excluded.
  - tiled_surface: load__12TiledSurface copies the 8-byte constant gZeroColorKey from gol_texture's rodata. That causes
    the `ro:order` verdicts at 8001A470, 8001AD40, 8001ADA0–8001AEC0.
- **Rodata junk inside TUs.** `.rodata` gaps filled with junk are object boundaries.
  `tools/tu_split.py` only looks at `.text`. A check for non-zero, unreferenced, version-differing
  gaps in the `.rodata`/`.data` pieces would find more hidden cuts: it found game_component's and
  gol_animated_entity's here.
- **Labels that absorb end-of-TU junk.**
  - D_80000AE0 is 0x88 + 8 bytes of junk.
  - D_80000ED4 (gol_common_draw_state) continues into "thou…" junk at 0x80000ED8.
  - _vt.17GolAnimationTable (gol_animation_table) ends in "version ".
  - D_80000770 (game_sub_context) ends in "e \"gvtx.".
  - gEmptyName (game_component) is "" followed by "\r\n//TReal s".
- **The .data owner of the cosine table may be wrong.** gRandIndex (the random index, owner game_component)
  is followed by 0xC zero bytes and then an unreferenced 0x1000-byte cosine table at 0x8006B5F0
  (1.0, 0.99998, …). The acos table gAcosTable of math follows it directly. The cosine table
  probably starts math's `.data` (boundary at 0x8006B5F0, not 0x8006C5F0).
- **Another worker's TU:** sound_source has the inline-virtual copy (identical to 800091EC/8000CB14) in
  the middle, at 8003DCA4, as well as at its end (8003E22C). That suggests a hidden boundary right
  after 8003DCA4.
- **Name evidence (no renames made):**
  - nnsched: SDK `sched.c` message constants 666/667/668. Client add/remove at 80007370/800072E0.
  - pak_note_name: 800073E0 and 8000752C are N64 font-code↔ASCII converters.
  - gol_string: a 16-bit string class.
  - game_component: D150 parses a decimal string to a float; D5CC builds name.ext; D620 is a bounded
    strcat; D690 seeds the random table.
  - __pure_virtual (boot) fills every pure-virtual slot (`__pure_virtual`-like).
  - gol_material: the Material class and the ".gdb" material library.
  - gol_animated_entity/tu_11B40: ".adb" animation data.
  - gol_bmp_file: ".bmp" reader. gol_img_file: ".img".

## cuts
```
src/main/pak_note_name	Game_InitHeaps	likely	800073E0/8000752C are font-code<->ASCII converters used only by pak_file_system; rest is the main app object (sections silent)
src/main/game_close_archives	_._15GameSessionBase	likely	open+: free GAMEDATA/list function 800081A0 vs small class with vtable _vt.15GameSessionBase; disjoint callers
src/main/game_component	_GLOBAL_.I.src_main_n64_app.cpp	proven	rodata junk at 0x80000B68 (us "ere open", pal CRLF) ends base-class rodata; inline copy CB14 closes object 1; ctor/dtor + derived class follow
src/main/gol_common_draw_state	read__16CmbModelPartDataP13GolFileParser	proven	open+: list class with vtable _vt.18GolCommonDrawState vs 0x34-byte .adb element struct; disjoint callers, no cross calls
src/main/gol_animated_entity	load__21CmbModelPartTrackDataPCcl	proven	rodata junk at 0x800018F8 (us 80009F20x2, pal "ocated;\r"); .adb loader object (vtable _vt.18GolTrackTextParser, gTrackDataHeap, copy 80020F18)
src/main/gol_material	read__21GolModelMaterialTableP15GolRenderDeviceP13GolFileParser	proven	open+: Material class (vtable _vt.11GolMaterial) vs .gdb material-library loader (vtable _vt.21GolMaterialTextParser); disjoint calls
src/main/gol_material	setOrientation__17GolOrientedEntityP5Vec3fT1	proven	open+: loader ends with inline copy 80021904; 3D-object base class (vtable _vt.17GolOrientedEntity, shared by 1820/1D40/BCB00) follows
```

## purpose
```
src/main/nnsched	SDK sched.c-style RCP/VI scheduler (VIDEO/RSP/RDP msgs 666/667/668, client list at +0x668)
src/main/pak_note_name	font-code/ASCII converters + main application object (subsystem setup, error strings, segment loading, ctor/dtor)
src/main/game_close_archives	GAMEDATA directory/list reset function + small class with vtable _vt.15GameSessionBase
src/main/game_sub_context	game-flow singleton class (gGameSubContext; TITLES/PLAYER/GAMEEND)
src/main/game_music	audio paths (GAMEDATA\AUDIO\AUDION64, GAMEMSC) + audio-manager singleton (gGameMusic, vtable _vt.9GameMusic)
src/main/game_component	12 base virtual stubs + abstract base class _vt.6GolApp; derived system class _vt.6N64App with static object gN64Platform; string/8.3-name utilities; random seed
src/main/math	vector/matrix maths (sqrtf/sinf/cosf, acos table gAcosTable)
src/main/gol_string	16-bit wide string class and wide-char helpers
src/main/gol_common_draw_state	list-owning class with vtable _vt.18GolCommonDrawState + 0x34-byte .adb key/element struct
src/main/gol_animation_table	.adb animation database class (array of 0x34-byte elements, loader vtable _vt.22GolAnimationTextParser)
src/main/gol_bmp_file	.bmp image reader class (vtable _vt.10GolBmpFile)
src/main/gol_camera_base	transform/orientation class with vtable _vt.13GolCameraBase (sin/cos, pi/360)
src/main/gol_surface_format	pixel-format channel-mask helpers (shift/width/extract)
src/main/gol_transform_base	abstract list-node base class (vtable _vt.16GolTransformBase, all pure virtual)
src/main/gol_surface	image/surface base class (vtable _vt.10GolSurface) with pixel-format accessors
src/main/gol_draw_state	base class with vtable _vt.12GolDrawState (owner/list management), base of gol_common_draw_state's class
src/main/gol_display_surface	small image-derived class (vtable _vt.17GolDisplaySurface)
src/main/gdb_model_index_array_base	small class (vtable _vt.22GdbModelIndexArrayBase)
src/main/gol_font_base	font class ("Incomplete font image"), static instance sFontTexture
src/main/tiled_surface	image/texture class (vtable _vt.12TiledSurface) with static readers gBmpReader/gTgaReader
src/main/gol_img_file	.img image class with pixel-format converters
src/main/gol_animated_entity	animated-object class (vtable _vt.17GolAnimatedEntity) + .adb animation loader/sampler
src/main/gol_material	Material class + .gdb material-library loader + 3D-object base class (vtable _vt.17GolOrientedEntity)
```
