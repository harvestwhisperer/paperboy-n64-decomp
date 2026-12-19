# Compiler

**Game code: SN Systems "2.8.1 SN32 BUILD 4.0.0010": `cc1pln64` (C++) and `cc1n64` (C), `-O2 -G0`,
assembled the way SN ASN64 2.78 does it. The build uses `tools/modern-asn64` in front of GNU as.**
This is the toolchain paperboy-n64 and Lego Racers used. It is *not* SN's older
2.7.2 Build 0001: 8/8 probe functions (main, seg2, seg3; C-style and C++ methods) match with
2.8.1 and 1/8 with 2.7.2.

## Evidence in the ROM

Counts over `us` `.text` (splat output; main includes the libraries, `research/libs/README.md`):

| Sign | main (96k insns) | seg2 (107k) | seg3 (28k) | Reading |
|---|---|---|---|---|
| `addu rd, rs, $zero` moves | 8,489 | 10,172 | 3,270 | GCC family with an old assembler |
| `or rd, rs, $zero` moves | 0 | 0 | 0 | not IDO or modern GNU as |
| branch-likely | 767 | 668 | 136 | GCC `-O2` |
| `$gp`-relative accesses | 3 | 0 | 0 | `-G0` |
| `jr $ra` delay slot `addiu $sp` / `nop` / other | 1,244 / 558 / 951 | 1,659 / 478 / 630 | 431 / 156 / 130 | slots mostly filled: egcs / GCC 2.8.1, not 2.7.2 (which leaves `nop`) |
| `jal` delay slot filled / `nop` | 3,200 / 481 | 5,800 / 969 | 1,808 / 219 | |
| `break 7` / `break 6` | 90 / 22 | 24 / 10 | 3 / 1 | GCC `div` macro checks |
| `ldc1`/`sdc1` | 294 / 187 | 270 / 253 | 68 / 67 | doubles move as `ldc1`/`sdc1` (no `--no-ldc1`) |
| `lui $at` (symbol loads through `$at`) | 586 | 848 | 310 | asn64-style expansion |

## Probes

C++ in `research/compiler/probes.cpp`: three functions from paperboy-n64's matched code (the LZSS
decompressor `lzss_decompress`, `HeapPool::alloc`/`free` at 0x8004ABD0/0x8004AD70) and five
written from the asm here (float leaves in main, seg2 and seg3; seg2's seg3 loader). Re-run with:

```
tools/compare_func.py -t <tc> [--opt="-O2"] [--as asn64|modern] research/compiler/probes.cpp \
    getScaledMatrix__17GolOrientedEntityP5Mat4ff setPos__17GolOrientedEntityP5Vec3f lzss_decompress alloc__13ProbeHeapPoollUl:alloc__8HeapPoollUl \
    free__13ProbeHeapPooll:free__8HeapPooll stepSpring__11ChaseCameral bindSeg3Heap__9GameState getBasis__15ParticleEmitterP5Mat3f
```

| Toolchain | probes (8) |
|---|---|
| SN 2.8.1 Build 4.0.0010 `cc1pln64` + modern-asn64 | **8** |
| SN 2.8.1 Build 4.0.0010 `cc1pln64` + real ASN64 2.78 | 8 |
| SN 2.7.2 Build 0001 `cc1pln64` + modern-asn64 | 1 (`getBasis__15ParticleEmitterP5Mat3f`, nine float copies) |
| KMC GCC 2.7.2 `cc1plus` + KMC as | 1 |

2.7.2 leaves the `jr $ra` slot empty and schedules differently. Flags with 2.8.1: `-O2`, `-O3`,
`-O2 -g` and `-O2 -fno-builtin` all give 8/8, `-O1` 1/8. Those probes don't
inline; the emission order tells `-O3` for all the game's C++ (pass 19), which the build uses. `pal`: the same
probes at their `pal` addresses match (6 directly; `lzss_decompress` and `HeapPool::alloc` differ
only by splat's boundaries in `pal`, a junk tail word and a split made by a junk `jal`).

## C++ facts so far

- Mangling is GCC 2.x / cfront style: `alloc__13ProbeHeapPoollUl` = `ProbeHeapPool::alloc(long,
  unsigned long)`. `s32`/`u32` are `long`/`unsigned long` (libultra's `ultratypes.h`), so they
  mangle as `l`/`Ul`.
- `.rodata` regions end with G++ 2.x vtables (`{delta, index; function}` 8-byte entries,
  `docs/rom_layout.md`).
- paperboy-n64's notes (to be confirmed here as code is decompiled): the vtable pointer follows a
  class's data members; destructors take a `__in_chrg`-style second argument (2 = destroy, 3 =
  destroy and free); calls on objects of statically known type are devirtualized.

- Asm labels work on methods and constructors (`void f() asm("func_8000C660");`): the
  definition, every call and the vtable slots use the label. A destructor cannot carry one
  (`no ~X() member function declared`). The atlas uses this to keep placeholder names for
  unnamed methods (`atlas/README.md`).
- A vtable is `_vt.<class>` in `.rodata`, 8-byte aligned: an empty first entry, then one
  `{delta, index; function}` entry per virtual in declaration order (`game_component`: twelve empty
  virtuals, laid out in reverse ROM order). It is emitted with the class's first non-inline
  virtual. A class whose virtuals are all inline or defined elsewhere gets a local copy of its
  vtable, plus local copies of its inline virtuals (an implicit destructor), in each TU that
  constructs one (confirmed in `gol_app`: `D_80000AE0` and `func_8000CB14` are the compiler's
  `_vt.12Unk_80000AE0` and `_._12Unk_80000AE0`; the "inline tail" copies in many TUs).
- `#pragma interface` / `#pragma implementation "foo.h"` decide which TU owns a header's vtables
  and inline bodies (paperboy-n64 uses them for three headers). They are scoped by the line
  markers, so C++ is preprocessed without `-P` (with it, the pragma covers every class after it).
- Emission order ([paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64)'s probes, its `.claude/skills/n64-cpp-emission`):
  ordinary definitions first, in source order; `inline` and in-class bodies are deferred and
  emitted after the vtables in reverse order; vtables in reverse class-declaration order; a
  polymorphic class's inline members are all emitted where its vtable is.
- Asm labels and inline bodies don't mix (pass 1): cc1pln64 never emits an inline method that has
  an asm label, in class (`virtual inline ... asm(...)`) or out of class. A virtual declared with a
  label and defined `inline` later still counts as the key function, so the vtable and every
  deferred inline body of the TU (the constructor included) disappear. An in-class body can't
  take a label at all (parse error). So inline placeholder methods keep mangled names
  (`func_80049DA0__12Unk_800051A0`) or get real names; until then they stay `INCLUDE_ASM`. The
  atlas keeps the placeholder identifier (`getManager`): renaming it rewrites the identifier too.
  `#pragma interface` in the header plus `#pragma implementation` in the TU is the way out
  where a header's accessors must be labelled (`gol_model_base.h`, `gol_model_base`).
- The key function is the first virtual, in declaration order, not declared inline; the vtable
  is emitted only in the TU that defines it.
- A class with only pure virtuals, or one whose derived class adds none, has no key function:
  its vtable is a local copy where it is constructed (`_vt.16GolTransformBase`), and a derived
  class that adds no virtuals stores its base's vtable (`GolBoundedEntity`).
- Inline members of a non-polymorphic class are local (`t`) symbols in each TU that uses them
  (BspNode's `dot__7BspNodeP5Vec3f`...`setNormal__7BspNodeP5Vec3f`).
- An implicit destructor of a class with nothing to destroy is emitted after the vtable, does not
  store the vptr, and only calls the base destructor (`_._18GolCommonDrawState`).
- Data: a global string pointer (`char* p = "...";`) puts its literal at the start of the TU's
  `.rodata`, ahead of every function's literals. Explicitly zero-initialised globals go to
  `.data`, in definition order; a C++ global without initialiser also lands in `.data`, so
  `.bss` scratch is `static` (`.lcomm`). A namespace-scope `const` array is static and emitted
  after the vtable (`sArrayTokenSequence`). A per-TU heap id (`s32 = -1`) in `.data` is a recurring pattern.
- Literal order: string literals are emitted when the function using them is parsed, so an
  inline function's literals come where it is defined, not where its body is output; jump
  tables are emitted with their function's body, after its literals. A string the ROM places
  after a later function's literal can't be reproduced as a literal (`gol_model_material_table`). `__assert("")`'s
  empty string is the zero word at the start of several TUs' `.rodata`; as the last literal it
  ends mid-word, followed by linker junk (`RODATA_JUNK`).
- A vtable that the ROM places before the float literals: write every body from the first
  literal user onward `inline`, in reverse ROM order, after an ordinary prefix (`gol_world_entity`,
  `gol_transform`); `#pragma interface`/`implementation` does not move the vtable.
- libultra's `PR/gu.h` has no C++ guard: include it inside `extern "C"` (`include/ultra_gu.h`),
  or `sqrtf` gets C++ linkage and is not the inline `sqrt.s` the ROM has. Same for `PR/sched.h`.
- A comparator passed to libc `qsort` from C++ must return `int`, not `s32` (`long`).

## Pipeline

`cpp -x c++` (C: `-x c`) → `wibo tools/sn/gcc-2.8.1-sn/cc1pln64.exe -quiet -G0 -O2` (C:
`cc1n64.exe`) → `tools/modern-asn64/modern-asn64.py mips-linux-gnu-as ... --no-pad-sections`
(Makefile `CPP`, `CC1`, `CC1PL`, `ASN64`, `C_ASFLAGS`). `tools/compare_func.py` reads the
preprocessor and assembler flags from the Makefile (`make print-cpp`, `print-cxxcpp`,
`print-c-asflags`), so the tool and the build are one definition. The SN kits are installed by
`tools/setup/setup_sn.sh` into the gitignored `tools/sn/`.

modern-asn64 is [paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64)'s copy (upstream:
[RocketRet/modern-asn64](https://github.com/RocketRet/modern-asn64)) plus fixes. Its
switches (`--keep-commons`, `--bss-align4`, `--no-ldc1`) are off until this game's objects show
which apply (phase 6). Fixed here: a 32-bit `li` (`lui` + `ori`) and `la` count as two
instructions in the `mflo`/`mfhi` hazard window (libmus `__MusIntSamplesInit`; real ASN64 2.78
agrees).

## Libraries

| Library | Version | How it is checked | Flags |
|---|---|---|---|
| libultra | 2.0J `libgultra_rom` (ultralib submodule) | `tools/ultralib.py scan`: 130 members (`pal` 132) in one run, relocations masked | archive build |
| libmus | 3.14 minus three dated changes, with `SUPPORT_NAUDIO` | `tools/lib_syms.py check`: 7/7 objects exact | `-O2 -G0`, `-Iultralib/include/PR -DSUPPORT_NAUDIO` |
| n_audio | the `n_gaudio_sc` source plus three edits (`tools/setup/setup_libmus.py`) | `tools/lib_syms.py check`: 29/29 objects exact | `-O2 -G0 -DN_MICRO` |
| libgcc | GCC 2.8.1 `libgcc2.c` (`L_divdi3`, `L_udivdi3`, `L_umoddi3`, `L_op_vnew`, `L_op_vdel`) | exact | `-O2 -G0` |
| libc | the developer's MSVC-style CRT (rewritten as C, `lib/libc/README.md`) | `tools/lib_syms.py check`: 1/1 object exact | `-O2 -G0` |
| RSP | `rspboot`, F3DEX2.NoN fifo 2.08, `n_aspMain` | bytes / version string / code references | — |

Everything but libultra was compiled by the game's own compiler and flags (`cc1n64`, C), so
these libraries can be built from source in phase 6. Details: `lib/<lib>/README.md`,
`research/libs/README.md`.

## Open

- Linker: junk-filled pads, rodata-first section order (`docs/rom_layout.md`).
- Exceptions/RTTI: none seen so far (no `__throw`, no type-info strings).

## Pattern log

One line per "this C/C++ shape gives that asm" finding, with the function that showed it.

- `-(a * b) + -(c * d)` folds into `neg; sub`; the ROM's `neg; neg; add` comes from two locals,
  `spring = -(...)`, `damper = -(...)`, added afterwards (`stepSpring__11ChaseCameral`).
- A float literal (`0.001f`) is loaded `lui $at; lwc1 %lo($at)` from a pooled `.rodata` word
  (`stepSpring__11ChaseCameral`: `D_800B5228` is that literal, not a variable).
- A `void` function whose last store is `= 1` keeps the 1 in `$v0`; giving it a return value of
  1 adds a copy (`bindSeg3Heap__9GameState`).

- `ptr->Class::vfuncN()` gives the direct `jal` the ROM has for a call on an embedded member of
  known type (`N64DrawState::vfunc10`).
- A per-case local copy of a parameter (`u32 v = fill;`) and a separate row-size variable
  reproduce extra moves; reusing the parameter drops them (`fill__10GolSurfaceUl`).
- `while (d < end) { *d = *s; d++; s++; }` puts `s = src` in the branch delay slot; the
  `if (d < end) { s = src; do ... }` form adds an instruction (`blitRaw__10GolSurfacellPUclP7GolRect`).
- `x > 0x40 ? 0x40 : x` inverts the branch; an if/else matches (`GolFileSource::readLine`).
- `archive[i].io` on a 0x34-byte struct hoists the `lui`; the ROM's late global load comes from
  `*(T**)((u32)(i * sizeof(GolFileSource)) + (u32)gGolStreamArchives)` (`getRomAddress__7RomFile`, `selectDriver`).
- A local `union { s32; f32; }` is the same code as `*(f32*)&s32var`.
- Leaving a `do`/`while` with `goto` past the code after it lays blocks out differently from
  `break` (`strncpy`, `strncat`).
- `s32 err = x & 8; return err != 0;` is `andi; sltu`; `return (x & 8) != 0;` is `srl; andi`
  (`ControllerDevice::vfunc6`).
- A function with its own copy of another function's float literals has that function inlined:
  write the body as a `static inline` helper (`sendStickChanges__16ControllerDevice`, `vfunc6`).
- `lwl`/`lwr` + `lh`, then `swl`/`swr` + `sh`, is a 6-byte, 2-aligned struct copy (`OSContPad`).
- `strnicmp` matched only with `u8` locals assigned inside the call,
  `to_upper(a = *s1) != to_upper(b = *s2)`, then `to_upper(a) > to_upper(b)`.
- splat turns a `j` target inside a function into a function row; delete the row when C covers
  the range (`func_800483BC`, `func_80048694`).
- Once a callee is defined before its callers (as reverse inline order requires), the compiler
  inlines it one level by itself; paperboy-n64 sometimes wrote that level out by hand
  (`gol_transform`: `vfunc1`, `updateWorldScaled__12GolTransformf` around the recursive `updateFromParent__12GolTransformP12GolTransform`).
- Float literals (`li.s`) are pooled by the assembler where the function stands in the `.s`, so
  a body deferred after the vtable has its literals after the vtable (`sound_source`, `mus_sound_voice`).
- `#pragma interface` with no `#pragma implementation` keeps the compiler from emitting a vtable
  even when its key function is defined in the TU: the vtable can stay `INCLUDE_RODATA` while
  every body is ordinary, in ROM order, and a parked body keeps its place (`sound_source`,
  `mus_sound_source`, `mus_sound_voice`). A body deferred after the vtable can't be parked otherwise.
- Out-of-class `inline` definitions with asm labels are emitted after the vtable, in reverse
  order of definition, when the vtable is emitted (another virtual defined non-inline, or
  `#pragma implementation`); with neither, nothing is emitted (`sound_system_base`, `mus_song`).
- Vtables, the compiler's local copies included (`_vt.12Unk_80000AE0`), come out in reverse
  order of class definition: include order decides it (`mus_song` includes its class first).
- A loop whose body calls an inline function stays unrotated (test at the top, `j` back);
  `while (1) { if (cur == NULL) break; ... }` does the same without one. Plain `for`/`while`
  loops are rotated (`bnez` at the bottom) (`mus_sound_bank`, `sound_system_base`).
- Fields of a local object read through an inline accessor's `this` load from a register
  (`lw 0x10($s0)`), not `$sp` (`file.fileSize` via `sizeOf(&file)`); `pool->heaps[id]` through
  a pointer parameter sums `id * 24 + 0xC` before adding the base (`mus_audio_driver`, `mus_sound_bank`).
- A call on a local object through an inline helper's pointer is virtual (`jalr`): the ROM's
  string-token reads (`nextString`, `smb_reader`); `expectToken(6)` through an inline
  `expectCloseBrace` re-materialises the parser address after a loop.
- `memcpy(ext, ".ptr", 4); ext[4] = '\0';` gives `swl/swr` + `sb $zero`; `strcpy` loads the
  terminator (`lb`) (`MusSoundBank::vfunc1`).
- `return (s16)i;` from an `s32` function gives the `sll`/`sra` pair; an `s16` return type alone
  does not (`findEffect__6SfxSetPCc`).
- A local declared inside a loop body keeps the loop top-tested (`sltu; beqz` at the top, `j`
  back): the C++ block's notes stop jump.c from copying the exit test. Declared before the
  loop, the same loop is rotated (`if (n) do ... while`). Both forms occur in one function
  (`computeGrid__12TiledSurface`: outer loop top-tested, inner rotated); a top-tested loop behind its own
  `if (count != 0)` is an explicit guard around a loop with an in-body declaration
  (`N64TiledSurfaceSet::vfunc5`, `computeDlSize__8N64ModellUl`).
- A loop bound compared with `slt` against a register is a local (`s32 bits = 32;`), not a
  literal (`slti`): the loop header is a join, so cse never sees the constant
  (`roundUpPow2__12TiledSurfaceUl`, inlined into `pickTileSize__12TiledSurfaceUlUlUl` from one `static inline` helper).
- `u32 n = count; return total / n;` loads the divisor first; `total / count` loads it second
  (`getAvgTileHeight__12TiledSurface`).
- The `(T*)(i * sizeof(T) + (u32)base)` form (offset + base) also fixes element addresses in
  loops and accessors (`N64TiledSurfaceSet::vfunc5`, `GolAnimatedEntity::vfunc20`).
- Two floats the ROM keeps on the stack and reads back as registers are a small array
  (`f32 rad[2]`), not two `volatile`s (`GolAnimatedEntity::vfunc20`); a 16-byte buffer reused as a
  `Vec3f` and then a quaternion sets the frame size (`poseSkeleton__17GolAnimatedEntityl`).
- A Vec3f lerp written per component with a temporary (`d.x = v->x * s; ... v->x = a->x +
  d.x;`) keeps the ROM's stores of the temporary (`GolAnimatedEntity::vfunc4`).
- A one-slot loop (`i < N_ANIM_SLOTS`, 1) compiles to `beq i, $zero` back with a `u32`
  counter and `blez` with `s32` (`clearPosedFrames__17GolAnimatedEntity`).
- A `switch` on masked bits inside a loop is a binary decision tree on the middle case with
  every case constant hoisted into a register (`computeMaxDlSize__8N64ModelP7BspTree`, `computeDlSize__8N64ModellUl`).
- Junk after a vtable can read as one more `{0, function}` entry (`0, func_8000C6A0` after
  `TiledSurface`'s, `0, restoreColors__14GolWorldEntity` after `N64TiledSurfaceSet`'s, `open__9GolStreamPCcll` after
  `N64Material`'s): count slots from a subclass's vtable or from pal, where the junk differs.
- `&this->dl[this->frame]` adds `this` last (`addu $v0, $s0, $v0`); the ROM's `addu $v0, $v0, $s0`
  came from `(this->frame + this->dl)` (`N64RenderContext::vfunc23`, `vfunc60`; `vfunc13`:
  `*(i + this->unk2D44)`).
- `if (!reserve(...)) { B } else { A }` gives the ROM's branch-likely to `A` placed after `B`
  (`applyCameraFor__16N64RenderContextP13GolCameraBase`, `N64RenderContext::vfunc24`).
- `for` loops keep their test at the top here; the ROM's bottom-tested loops are `do`/`while`
  (libultra's `guMtxF2L` copied inline: `emitCamera__16N64RenderContextPP3GfxP9N64Camera`, `emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl`).
- The inline unrolled `guMtxF2L` of `N64RenderContext` addresses the row through
  `f32* row = ctx->mtxF.m[i]`: that gives the ROM's offset induction variable plus `this`
  (`drawModelScrolled__16N64RenderContextP14GolModelEntityff`); `mf->m[i][j]` through a pointer strength-reduces to a moving pointer.
- `t == 2 || t == 3` folds into a range test (`addiu -2; sltiu 2`); the ROM's two compares came
  from `if (t == 2) r = TRUE; else if (t == 3) r = TRUE;`. Likewise `(f & 0x20) && !(f & 0x80)`
  folds into one mask test unless written `s32 x = FALSE; if (f & 0x20) x = !(f & 0x80);`.
- A callee re-extends an `s16` parameter (`sll`/`sra`); a slot whose overriders store the
  argument raw takes `s32` (`GolRenderDevice::vfunc46`).
- A struct passed by value makes the callee store `$a1`-`$a3` to their home slots
  (`N64OffscreenDevice::vfunc70`, which then reads the struct's last word from the caller's frame).
- Identical calls at the ends of both arms of an `if`/`else` are cross-jumped into one `jal`
  (`N64RenderContext::vfunc23`, `vfunc34`).
- A `static const` array is emitted after the vtables only if a compiled function uses it; a use
  in an unused inline helper does not count (`sRenderModeTable`, used only by `emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`).
- Width/height `u16` fields used in gbi macros with unsigned arithmetic (`srl`, `sltiu`, `divu`,
  unsigned int-to-float) and reloaded at every use came from inline accessors returning `u32`
  (`Surface_width`/`Surface_height` in `n64_render_context`); a `(u32)` cast on the field folds away.
- `flags |= a; flags &= ~b;` keeps `flags` in one register; `flags = (flags | a) & ~b` uses a
  temporary (`emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`). `(u32)this->flags >> 2` gives `srl` on an `s32` field.
- `a == 6 && b == 1` on adjacent `u8` fields becomes one `lhu`/`xori`; the ROM's byte loads came
  from `s32 x = FALSE; if (a == 6) x = b == 1; if (x)` (`emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`).
- `case 1: case 0:` sharing a body becomes a range test; the ROM's separate tests came from two
  identical bodies, and its case order from writing them 3, 2, 1, 0 (`emitLights__16N64RenderContextP11GolMaterialPP3Gfx`).
- Calls on an embedded member of known type need the qualified name for the ROM's direct `jal`
  (`zbuffer.GolSurface::vfunc2`, `setupFrame__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA`).
- A struct copy followed by a float store whose value was loaded before the copy (no reload,
  the address-taken local's own store sunk below) comes from an inline setter taking the object
  pointer and the float by value (`mirrorY__17GolAnimationTable`, `setPartVec2`).
- `if (p != NULL) return a; return b;` puts `b` first (`bnez` to `a`); `if (p == NULL) return b;
  return a;`, the ternary or an if/else all give the ROM's fall-through to `a` (`findAnimIndex__17GolAnimationTablePCc`).
- A `u16` field assigned from an `s32` struct member loads it with `lhu` of the low half; the
  ROM's `lw` + `sh` needs the value in a local first (`s32 v = info.unk20; tex->unk34 = v;`,
  `loadImages__13GolTextureSet`).
- Locals get stack slots in declaration order, lowest first: a local the ROM places below the
  function's top-level structs is declared before them, even if only an inner block uses it
  (`loadImages__13GolTextureSet`: name and path buffers at sp18/sp20, the info structs above).
- `for (; i < n; i++)` with `i` declared and zeroed before an enclosing `if` keeps the loop
  unrotated (test at the top, `j` back), as the ROM often has (`loadImages__13GolTextureSet`, `release__13N64TextureSet`).
- A class with only pure virtuals declared in a `#pragma interface` header gets its vtable
  emitted in the `#pragma implementation` TU; keep such interfaces in a header of their own.
- gbi macros on a member pointer (`gDPPipeSync(this->dl++)`) give the ROM's
  `lw; addu; addiu; sw` per command. A cached-state update the ROM schedules between the
  command's constant and its store is written after the macro, as `state |= a; state &= ~b;`
  (`beginDraw__7N64FontP15GolRenderDeviceUl`).
- Two locals the ROM keeps in swapped registers: declare them (without initialiser) in the
  other order; pseudos are numbered at declaration (`drawGlyph__7N64FontP7GolRectT1`, `du`/`dv`).
- Values the ROM loads once and reuses after a store through `this` are locals in the source
  (`drawGlyph__7N64FontP7GolRectT1`: the rectangles' coordinates).
- A loop whose body declares a local is not rotated (the test stays at the top, `j` back at the
  bottom); declaring the local before the loop gives the rotated loop (`measureCString__11GolFontBasePUcPlT2`; the
  unrotated loops of `loadImages__13GolTextureSet` declare `tex` in the body).
- A run of early `return 0;` gives the ROM's chain of branches with `v0 = 0` in the delay slots;
  `if (a && b && c)` around the body made a flag register here (`getClipRect__11GolFontBaseP15GolRenderDeviceP7GolRectT2`).
- `if (x < 0) y = 0; else y = x;` falls through to the zero store, with a branch-likely to the
  other (`bgezl`), as the ROM's clamps have; the `>=` form inverts it (`getClipRect__11GolFontBaseP15GolRenderDeviceP7GolRectT2`).
- A pointer parameter the loop advances is a local copy in the source when the ROM keeps the
  parameter in a different saved register (`drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl`, `u8* s = str;`).
- A `static const char x[] = "."` becomes a string literal (`$LC`), placed where first used. A
  `const char x[1] = { 0 }` defined after the functions (extern in the header) lands after
  every literal, with `RODATA_JUNK` after it; a static or `""`-initialised one does not
  (`name_utils`: `"."` before `gEmptyName`).
- Products later scaled by one factor: write `x * y * t` in each local; `xy = x * y; ...;
  xy *= t` schedules the multiplies differently (`mat4_from_axis_angle`, `vec3_rotate_axis_angle`).
- A float literal duplicated in the ROM pool (two copies of 1.0, 1/3) means an inlined helper:
  its constants are copied fresh into the caller's pool where it is called (`atanf`).
- A vector helper inlined from a pointer argument loads through a register copy of the address
  (`addiu $s0, $sp, 0x10`); writing the code in place does not (`vec3_move_toward`, with
  `static inline` copies of `vec3_normalize` and scale/dot helpers).
- A 1-bit signed bitfield is tested `sll 1; bltz`; an unsigned one `srl; andi` (`LevelSlotFlags`).
- `(u32)sym - 0x80000000` keeps the subtraction at run time (`addu` with `lui 0x8000`), reusing
  the address register; `OS_K0_TO_PHYSICAL(sym)` folds it into the relocation
  (`mainproc`).
- `x[i] = -1; i--;` reuses the -1 for the decrement; `x[i--] = -1` does not (`Heap_PopId`).
- A loop inlined from another function keeps its test at the top (`j` back, induction
  variables still reduced); the same `for` in an inline helper written here is rotated
  (`Game_CloseArchives`, open).
- A class whose vptr is at 0 with data after it derives from an interface (pure virtuals only,
  no destructor: else its destructor stores the base vtable, `PakManager`).
- An in-class inline constructor/destructor of a class is inlined into derived constructors in
  other TUs; the ROM calls `__13PakFileSystem`: such bodies belong `inline` in the class's own
  `.cpp`, not in its header (`pak_manager`).
- `.lcomm`/`.comm` objects of 16 bytes or more are 16-aligned by ASN64 (`boot`'s statics);
  `tools/modern-asn64` does so now.
- `#pragma implementation` emits a non-polymorphic class's inline members too, in-class and
  out-of-class (without asm labels), after the ordinary functions in reverse order of
  definition, with their string literals where they are parsed: a ROM whose literals run
  ahead of the functions' order (effect_master's "OBF"/"Master.EDB" before "FX") has such an
  inline tail (probe in pass 3; `effect_master`, `effect_database`, `effect_resource_list`).
- A store through a function's result before the value moves to a saved register
  (`sw $v1, 4($v0); addu $s2, $v0`), with the next field read after it, comes from a
  `static inline` wrapper that does the store and returns the pointer; written in place the
  load is scheduled above the store (`create__12EffectMasterPCcP10GameObject`).
- `x = (a >> 4) & 1; flag = x == 0;` through an `s32` local gives `srl; andi; sltiu`; the
  same in one expression folds to `srl; xori; andi` (`ModelEffect::vfunc4`).
- `if (n != 0) { for (t += dt; n < t; t -= n) f(); } else { t = 0; }` gives the ROM's
  `beql n, $zero` with the clear in the delay slot and a rotated loop; `if (n == 0)` first
  inverts it (`PaletteCycleEffect::vfunc3`, `ParticleEffect::vfunc3`).
- `a[i++] = v;` reuses the loaded index for the increment; `a[i] = v; i++;` reloads it
  (`refillJitter__11TrailEffect`).
- A loop walking an array with a pointer the ROM keeps (`a0`, `a1 = a0 + 16`) is written with
  that pointer (`entry++` beside `i++`, in the ROM's increment order) (`removeHandle__18EffectResourceListP8TrackObj`).
- A loop whose body calls an inline helper (even a cast-only accessor) stays unrotated: write
  the cast in place where the ROM's loop is rotated (`findByName__14EffectDatabasePCc`).
- `delete` of an object whose class has a destructor calls `_._<class>` with 3; until the
  destructor's row carries that name, the caller can't be built from C (`shutdown__12EffectMaster`).
- A 4-byte struct passed by value that the caller first copies to a temporary (`lwl/lwr`,
  `swl/swr`) and then packs into a register byte by byte (`lbu`, `sll`, `or`) has a
  constructor; a POD struct is passed directly, and its constant bytes fold into one `li`
  (`TrackObjManager_Color`, the seg2 game states' `vfunc3`).
- A `void` function whose last value (`new` result) stays in `$v0` while a later counter update
  uses `$v1` returns that value: `T* p = new T; tab[n] = p; n++; return p;`
  (`LevelTable::addLevel__10LevelTable`).
- `if (match) { found = tab[i]; break; } ... return found;` gives the ROM's copy into a saved
  register and `j` to the epilogue; `return tab[i];` inside the loop does not
  (`find__10LevelTablePCc`).
- `s32 r; if (p) { ...; r = x != 0; } else { r = 0; } return r;` puts the `r = 0` block after the
  `j`, as the ROM has; `if (p) return x != 0; return 0;` puts the 0 in the branch's delay slot
  (`GameState_IsStartHeldAtBoot`).
- A store through a second local copy of a pointer (`GameSubContext* s = sub;` ... `s->f = 1`)
  gives the ROM's `addu $s1, $s0` copy made in a delay slot (`MemCardState_Leave`).
- A string literal the ROM places at the head of a TU's `.rodata`, before an earlier function's
  float literals, comes from a `static inline` helper defined before those functions and
  inlined into a later one (`debug_text`, "game.fdb").
- An `INCLUDE_RODATA` vtable stub after compiled `.rodata` that ends on a 4-byte boundary needs
  an `.align 3` before it (the compiler emits that alignment for a vtable): `front_end_state`,
  `level_table`.
- The seg2 game states' `enter`: the address of a local `char[8]` used twice across a call is recomputed when the first use is in an
  inline helper (see the end).
- A gbi macro whose arguments are shifted fields (`gSPTexture(gfx++, w << 9, h << 9, ...)`)
  loads the fields in the ROM's order but shifts them in the other only when the shifted values
  are locals first (`u32 tw = Surface_width(tex) << 9; u32 th = ...;`) (`emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`).
- Two arms that assign the same value under different tests (`if (a) { if (b) A; else C; } else
  if (b) B; else C;`) are cross-jumped into one block; when the ROM tests a flag twice with a
  shared fall-through, write the ladder as `else if (!b) C; else ...` (`computeGrid__12TiledSurface`).
- An induction variable the ROM keeps as a sum (`xEnd += maxW` in a spilled slot after a
  `row * 4` temporary) is a product in the source (`totalWidth - row * maxW`): loop strength
  reduction makes the sum, and its stack slot comes after the compiler's own temporaries
  (`computeGrid__12TiledSurface`).
- `#pragma interface` in a class's header lets its key function (here the destructor) be
  ordinary C while the vtable stays an `INCLUDE_RODATA` (`N64Skeleton`, `n64_skeleton`).
- 64-bit stores of pre-shifted index pairs (`*(u64*)gfx = (pair << 1) | ((u64)G_TRI2 << 56)`)
  give the ROM's `sll`/`srl 31`/`or` with a `lui`/`addiu 0` constant pair (`n64_model`).
- A `.rodata` piece that starts with another TU's vtable (the key function there) followed by
  the 16-aligned `""` of this TU means the cut is right after the vtable: the vtable is not a
  local copy (`_vt.12N64Billboard`, `N64Billboard`, `n64_billboard`/`n64_platform`).
- A local `char buf[N] = "literal";` copies the literal with `lwl`/`lwr`/`swl`/`swr` (a char
  array is byte-aligned); the ROM's aligned `lw`/`sw` block copy of exactly the literal's length
  comes from `char buf[N]; strcpy(buf, "literal");` (the builtin knows both alignments)
  (`setByName__11MaterialKeyP15GolRenderDevicePCcl`).
- A string-scan loop the ROM rotates with the pointer in its own register and an index in the
  delay slot is `for (len = 0; s[len] != '\0'; len++)`; walking a pointer `p` alongside `len`
  schedules differently (`open__16GolImgFileWriterPCc`).
- A derived class may make an inherited virtual pure again (`const char* vfunc5() = 0;`): the
  ROM's vtable has `__pure_virtual` in a slot the base defines (`GolImgFileWriter`).
- The compiler's local implicit destructor of a constructed class (`_._18GolTrackTextParser`) comes
  before the TU's deferred inline bodies only if those bodies are defined before the class's
  header is included (`gol_image_database`; `gol_bounding_volume` gets it from its header's include order).
- A Vec3f stored component by component with the first value still in a register and the
  other two reloaded from the stack is `dst.x = v.x; dst.y = v.y; dst.z = v.z;` after the local
  is computed; `dst = v` copies through integer registers (`spawn__14ParticleSystemP5Vec3fT1Ul`, `ParticleSystem`).
- `&arr[i] + 1` gives the ROM's `+ sizeof` on the element address; `&arr[i + 1]` recomputes
  the index (`freeAll__14ParticleSystem`).
- A deleting destructor's atlas name can't be kept with an asm label; while the rename is
  pending, `__asm__(".globl func_X\n.set func_X, _._5Class\n")` keeps asm callers linking
  (`gol_image_database`, to delete with the rename).
- A class that declares no virtual of its own but its (implicitly virtual) destructor gets its
  vtable emitted, global, in the TU that defines its constructor, even with the destructor
  defined elsewhere (`dispatch_entity`, `_vt.14DispatchEntity`).
- Stores the ROM makes before an embedded member's constructor call are member initialisers
  (`: a(0), b(-1)`), not assignments in the body (`__11LevelRecord`).
- `#pragma interface` in a header and `#pragma implementation` in the TU emit the header's
  inline members, global, at the end of `.text` in reverse definition order, while still
  inlining them in the TU; non-polymorphic classes included (`demo_recording`, `object_name_table`,
  `long_name_table`). A function emitted in place that is also inlined into earlier functions has its
  body twice in the source: a `static inline` helper and the function (`insertSorted__15ObjectNameTablePP20ObjectNameTable_PairP20ObjectNameTable_Pairl`).
- A load the ROM repeats at loop entry and at the bottom of the body (bisection) is written
  before the loop and again at the end of the body; cross-jumping merges them
  (`findPair__15ObjectNameTablePCc`, `pair = pairs[mid]`).
- A switch tree that tests `== N` and then `< N+1` before the next case has an empty case below
  N (`Odb_Read`: `case 0x2B: break;`).
- One token variable reused by nested loops and switches keeps the ROM's register and copies
  (`Odb_Read`, `Obb_CompileScript`); a body-local (`s8 index = i;`) keeps an inner loop
  top-tested.
- A local object constructed after a call is declared after it (`strcpy(path, name);
  GolBinParser parser;`, `Dmb_Read`); slots still follow declaration order.
- A global read through a `static inline` getter is loaded into the argument register and
  copied to the saved one (`lw $a0; ... addu $s3, $a0`); read into a local it is loaded into
  the saved register (`load__9UiLevelDbPCcT1`).
- Parser calls through `GolFileParser* p = &parser` keep the parser address in `$s0` from the
  first call, and a field read through an inline accessor loads from that register
  (`Pgb_Read`, `lw $s4, 0x38($s0)`).
- A reloaded field as an array size (`new T*[this->count]` after `this->count = count;`) gives
  the ROM's extra copy of the parameter (`allocate__17MessageDispatcherll`).
- `(T*)(i * sizeof(T) + (u32)base)` also orders `addu` as offset + base for array elements
  taken by address (`framesDiffer__13DemoRecordingll`).
- `switch (getKind__8TrackObj())` through an inline accessor (`return flags & 0x1FF0000;`) keeps the
  value in a second register for the later case tests (`addu $a2, $v1, $zero`);
  `switch (flags & 0x1FF0000)` or a local does not (`TrackObj::getPos`, `track_obj`).
- Inline members defined in the `.cpp` after their first caller are called (`jal`), not
  inlined, and `#pragma implementation` emits them at the end of the TU in reverse order of
  definition; in-class bodies come after those, in declaration order. Place the inline block
  between the callers that call them and the ones that inline them (`track_obj`).
- `if (binary) f(path, name, "TDB"); else f(path, name, "TDF");` gives the ROM's arms that set
  the arguments and join at one `jal`; `f(path, name, binary ? "TDB" : "TDF")` loads the
  string into a register first (`track_obj_manager`, every resource loader).
- `strcpy(buf, "GAMEDATA\\TRACKS\\")` is expanded inline as an aligned `lw`/`sw` copy of the
  literal; `char buf[0x50] = "..."` copies with `lwl`/`lwr` and zero-fills the rest
  (`enterTrackDir__15TrackObjManager`).
- A struct argument passed by value is copied to a temporary allocated when the call is
  expanded: locals the ROM places above that temporary are declared after the call (C++
  mid-block declarations) (`loadHouseSets__15TrackObjManager`, a `ColorRGBA`).
- `p->~T(); delete[] (u8*)p;` gives the virtual destructor call with 2, then
  `__builtin_vec_delete`; `(T*)new u8[sizeof(T)]` then `T tmp; memcpy(p, &tmp, sizeof(T));`
  gives `__builtin_vec_new`, the temporary's constructor, an inline 16-byte block copy, and
  the temporary's destructor at the end of the block (`acquireAnims__15TrackObjManagerPCcl`, `releaseAnims__15TrackObjManagerPCcP17GolAnimationTable`).
- `return f() ? 1 : (x != 0) * 2;` gives `bnel $v0, $zero` with the 1 in the delay slot; the
  `if (f()) return 1;` form does not (`AnimWorldObject::vfunc3`).
- A literal shared by an `INCLUDE_ASM` function and a compiled one is emitted at the compiled
  one's place: keep the functions that share a literal on the same side of `NON_MATCHING`
  (`track_obj_manager`: the house set names of `loadHouseSets__15TrackObjManager` and `releaseHouseSets__15TrackObjManager`).
- A destructor or constructor whose atlas row is still a placeholder can be compiled now:
  `asm(".globl func_X\n.set func_X, _._5Class")` gives the asm callers the old name (the
  reverse of the pass-2 aliases), so the class's vtable compiles too (`visual`, `world_object`).
- Static initialisation: defining a global with a constructor makes cc1pln64 emit
  `_GLOBAL_.D.<global>` before `_GLOBAL_.I.<global>`, after the TU's ordinary functions, with
  every `-O2` flag combination tried (`-g`, `-fno-default-inline`, `#pragma interface`/
  `implementation`, statics, class statics). The ROM has the constructor first in every pair
  (`game_main`, `n64_app`, `gol_font_base`, `tiled_surface`); only `-O3`/`-finline-functions` gives I before
  D, and it emits the whole TU in reverse. A TU with only a constructor (`heap_pool_global`) compiles
  to the ROM's code under the name `_GLOBAL_.I.<global>`.
- A `li.s` float literal goes into `.rodata` where its function stands (modern-asn64); the ROM
  can have a later function's string before it (`music_player`: "GAMEDATA" before
  `setVolume__11MusicPlayerUc`'s 150.0f). Kept as an `INCLUDE_RODATA` stub.
- An array indexed by a loaded value, `*((char*)table + offset)` with `s32 offset = i * 8`,
  keeps the ROM's `lw; sll` before the table's `lui`; `table[i]` hoists the `lui` into a branch
  delay slot (`start__13SoundFrontEnd`).
- A getter whose result comes back through a branch-likely in `$v0` (`bnel ...; li $v0, 1`)
  came from early returns on a local copy of the tested pointer (`isPlaying__8SfxVoice`); without the
  copy the result is built in another register and moved.
- A pointer an inline helper returns is copied into its saved register after the load
  (`addu $s2, $v0, $zero`): `set = soundSet(slot)` rather than `set = sets->banks[slot]`
  (`assign__8SfxVoiceP10GameObjectP5Vec3flP8SfxSound`). `(u8)((u32)x >> 16)` as an index gives `srl 14; andi 0x3FC`.
- `if (p != NULL) { ... } else { memset(...); }` puts the `NULL` block last behind a `beql`;
  `if (p == NULL)` first lays it out first (`update__8SfxVoice`).
- An argument passed on to a callee that ignores it is still in the call (`a1` copied):
  declare the callee with the parameter (`SfxPlayer::update__9SfxPlayerl(s32)`).
- `new T[n]` of a class with an implicit inline constructor and a destructor gives the ROM's
  cookie, loop and inlined base/member constructors (`allocTiles__15N64TiledSurface`, `startup__9SfxPlayer`).
- A 12-byte temporary zeroed with `memset` and then filled, copied word by word into a `Vec3f` local, is a
  class derived from `Vec3f` whose inline constructor takes `const f32&` and memsets: `Vec3f a =
  V(p->x, p->y, p->z);` (the loads follow the memset; a later local reuses the temporary's slot)
  (`snapToGround__14WorldCollisionP5Vec3fP11GolTriangleT1ll`). With an offset argument (`p->z + 4.0f`) the sum is computed before the memset;
  the ROM's after it is open (`liftToGround__14WorldCollisionP5Vec3f`, `followGround__14WorldCollisionP11GroundProbe`).
- Vectors zeroed z, y, x with the address in a register (`addiu $v0, $a0, 0xC; sw 8($v0); sw 4($v0);
  sw 0xC($a0)`) come from a `static inline void zero(Vec3f* v)` helper; float zeros stored directly
  go through `sw $zero`, a chained `x = y = z = 0.0f` through an FPR (`reset__11GroundProbe`).
- List code that keeps an object's embedded link in a saved register (`addiu $s2, $a1, 0x38`) and walks
  with an unrotated loop is `Link* link = &obj->link;` plus `while (1) { if (cur == NULL) break; ... }`
  (`insertSorted__13CollisionBandP10GameObject`).
- `if (!f()) r = 0; else { ...; r = 1; } return r;` gives the ROM's `bnez` over a `j` with the 0 in
  the delay slot; early returns put the 0 last (`testAndSeparate__14WorldCollisionP10GameObjectT1`).
- `#pragma implementation` emits a class's inline *members* defined in the .cpp (static ones
  too) at the end of `.text` in reverse order of definition, unreferenced ones included; free
  `inline` functions are never emitted that way (not in the .cpp, not declared in an interface
  header, not declared `inline` there). Their literals come out where they are parsed, which
  orders `.rodata` ahead of the TU's ordinary functions (cheat_codes's cheat functions; a whole-TU
  build matched).
- An inline function's string literals are emitted in every TU that parses its body, used or
  not: a widely included header with such a body explains the unused "NULL" at the head of many
  TUs' `.rodata`; bodies with literals belong where only their TU sees them (cheat_codes).
- `strcpy(field, "TT1")` is expanded inline; the ROM's `jal strcpy` with a constant source came
  from a `static inline` setter taking the string as a parameter (`cheatObvious__10CheatCodesl`).
- `p->field = f()` with `p` a global loads `p` after the call; the ROM's load into a saved
  register before the call came from `T* p = global; p->field = f();` (`cheatObvious__10CheatCodesl`).
- A search loop whose found pointer the ROM copies to another saved register (`addu $s3, $s0`)
  before the compare is written with a `static inline` accessor returning `&entries[i]`
  (`run__17UiCommandRegistryPCcll`, `find__17UiCommandRegistryPCcl`).
- `while (!done) { if (i >= n) break; ...; i++; }` gives the ROM's loop with the bound tested
  at the top and `done` at the bottom (`beqz` back, `i++` in its delay slot); indexing
  `table[i]` there keeps the base register where an advancing pointer becomes `table + 5`
  (`HighScore_AddName`).
- `if (e != NULL) { e->f(); return 1; } return 0;` gives `bnez` to the call with the 0 return
  laid out first, as the ROM has (`run__17UiCommandRegistryPCcll`).
- A deleting destructor's loop over a member array of a class with an empty inline destructor
  stays as an empty counting loop (`_._10CheatCodes`); a member initialiser (`: count(0)`)
  gives the store before the array's construction loop.
- A flag the ROM materialises and then tests (`li v1, 0` in a delay slot, `sltu v1, $zero, v0`,
  `beqz v1`) comes from a `static inline` helper returning `a && b` (`return c->down[11] &&
  c->player->unk1B4 != 0;`); the same `&&` written in the `if` branches directly
  (`handleEvent__11PlayerInputlUl`, `pressPose4__6Player`).
- `if (a) { x = 0; if (b) x = f() != 0; }` after `x = 0` at the top gives the ROM's second
  zero in a delay slot; `if (a && b) x = ...` drops it (`updateArrows__6Player`).
- Switch cases that each end in the same test (`if (tab[i] == code) return i;`) are
  cross-jumped into the first case's copy, which the other cases jump back to; one test after
  the switch puts it after the last case instead (`findLayoutSlot__11PlayerInputUs`).
- A `u8` field read into a `u8` local is masked again (`andi 0xFF`) before compares; a `u32`
  local is not (`pressAccelerate__6Player`).
- A call result the ROM compares without masking (`lbu` in the callee) has an `s32` return
  type, not `u8` (`getAt__9TokenListl` from `isInTurbo__6Player`).
- The vtable of a class whose methods are all overrides is emitted with the first virtual
  *declared* in the class: when that one is parked (`INCLUDE_ASM`), declare a compiled virtual
  first (`PlayerInput::vfunc5`, player_input).
- A u16 parameter is re-truncated (`andi 0xFFFF`) by both the caller and a callee that passes it
  on; ids passed through raw are `s32` all the way, the `u16` conversion inside the last callee
  (`SfxHandle::hasSound__9SfxHandlel`, game_object's sound virtuals).
- `addiu $a0, $a0, 0x98` before testing a member object's field is a local pointer to the member
  (`SfxHandle* s = &sounds; if (s->bank != NULL) s->f();`); `sounds.bank` tests first
  (game_object vfunc45-51).
- Two locals' addresses the ROM keeps in saved registers from before the first call (`addiu $s1,
  $sp, 0x10` ahead of `getPos`) where one is used only twice: an explicit `Vec3f* p = &pos;`
  (`showDebugSphere__10GameObject`).
- `(flags >> 16) & 1` on a `u32` field gives `lhu; andi 1`, `(flags >> 7) & 1` gives `lbu 3;
  srl 7` (game_object's in-class accessors).
- An in-class accessor `if (a) return x; return 0;` lays out differently out of line and inlined;
  `s32 r; if (a) r = x; else r = 0; return r;` matched both (`isRunning__10GameObject`).
- Locals declared in a loop body keep it top-tested even when only assigned there: declaring
  `r`, `g`, `b` before the loop gave the ROM's rotated loop (`setBrightness__10GameObjectl`).
- A body-local result (`s32 differs = cmp(...); if (differs == 0) return p;`) keeps a list
  search top-tested with the `return NULL` after the loop (`findEffect__10GameObjectPCc`).
- `&colors[i]` in a loop gives the ROM's `a1 = i` set in the branch delay slot; `colors++`
  orders the argument registers the other way (`setVertexColors__10GameObjectP9ColorRGBAUl`).
- `char name[8] = "";` copies the `""` byte from `.rodata` and memsets the other 7.
- A loop counter zeroed by the `for` initialiser lands in the delay slot of the call before
  the loop, as the ROM has; declared and zeroed earlier (`u32 i = 0;` at the top) it is
  scheduled before the call's argument setup (house_events `deliver__5House`, `perfect__5Housef`).
- A method that ignores an argument the callee still gets (`handlesEvent__14ScriptedObjectlUc(key)` passes its own
  `$a1` on to `findTriggerScript__14ObjectBehaviorl` without setting it): the ROM's missing `li $a1` means the
  argument is the caller's parameter, not a constant (scripted_object).
- Self tail recursion in a `void` function stays a `jal` here (with or without
  `return f(...)`); the ROM's jump back to the top (`j Str_CopyLower`, no frame) is not
  reproduced yet (object_desc_db).
- In-class bodies of a non-polymorphic class under `#pragma implementation` came out in reverse
  declaration order (round_clock's event class, three bodies); defined `inline` out of class in the
  `.cpp` (before their first caller, so they are still inlined) they come out in reverse
  definition order, which `gen_c --check` also sees (`TimedEvent`).
- A global the ROM loads before stores through `this` (which could alias it) is read into a
  local at that point in the source; reading it later where it is used gives a late load
  (`update__10RoundClockUl`: `GameSubContext* sub = gGameSubContext;` before the `shown` ladder).
- A method one caller calls with an extra argument it ignores (the ROM sets `$a1` there and not
  at another call): declare both forms with the same asm label (`RoundClock::startEnding__10RoundClock`).
- `switch` range tests come out `slti` on an `s32` and `sltiu` on a `u32` operand: the ROM's
  `sltiu` needs `switch ((u32)field)` (`isGoalMet__10LevelTable`).
- `if (i == 0) { if (x != 0) return 1; } return 0;` gives the ROM's `bnel` with the 0 in the delay
  slot and a branch on `x`; `return i == 0 && x != 0` and flag forms fold into `sltu`
  (`isGoalMet__10LevelTable`).
- A loop whose head reads `a = active` into one register and then copies it to the loop's own
  (`addu $a1, $a0`) is `while (1) { T* head = active; if (head == NULL || ...) break; e = head; ...}`
  (`-O2` wording; see the end for the one that matches).
- A struct copy the ROM does with integer `lw`/`sw` of a local `Vec3f` is `dst = local;`; the
  component form uses `lwc1`/`swc1` (`addLine__5TrailP5Vec3f`).
- An unused argument register at a call site with no visible setter: the callee's other caller
  passes something there; give the method an unused parameter only where the ROM sets it.
- `done = (a & BIT) != 0;` after `done = FALSE` gives `srl; andi`; the ROM's `and` + `sltu
  $flag, $flag, $bit` (reusing the flag's zero) comes from `u32 bit = a & BIT; done = bit !=
  0;` (`testBackFlip__8Tutoriall`, `testForwardFlip__8Tutoriall`, `testSpin__8Tutoriall`).
- A string literal of a `static inline` helper is emitted even when nothing calls the helper:
  keep such helpers with their users on the same side of `NON_MATCHING` (ui_model_item, controller_pak_menu).
- Identical string literals share one label: an inline tail function (emitted after the vtable)
  and its copy inlined into an earlier function, written as a `static inline` helper plus the
  ordinary function, put the literal at the helper's place, as the ROM has ("Free Pages %d",
  `drawFreePages__17ControllerPakMenuP12TextRenderer`/`drawDialogue__17ControllerPakMenu`).
- Two globals the ROM loads before the first test of a `||` chain (the second in the first
  branch's delay slot) are locals declared at the top (`clock = gRoundClock; hub =
  gUiManager;`), not read in the condition (`draw__8Tutorial`).
- A `char buf[N]` sets the frame: size it from the ROM's frame and saved-register offsets
  (`drawDialogue__17ControllerPakMenu`: 0x68 and an inlined helper's 0x20; `deleteNote__17ControllerPakMenu`: 0x18).
- Open: `(a & 0x10) || (a & 0x20)` folds into one `andi 0x30` test; the ROM tests the bits one
  by one (`testPowerslide__8Tutorial`, `testAnySpin__8Tutorial`); if/else-if flags and `== 0x20` did not stop it.
- `asm(".set _._12Base, func_X")` with `func_X` defined in another object lets compiled code call
  a base class's destructor still under its placeholder: the relocation goes to `func_X`
  (`camera_driver`, `_._14ScriptedObject`).
- `v->x = v->y = v->z = 0.0f;` in a `static inline` helper taking the member's address gives the
  ROM's zeroing order (z, y through a copied pointer, x later from `this`) in constructors
  (`CameraDriver`, `ChaseCamera`).
- A `.rodata` vector several functions copy (`lw`/`sw` of three words from one label) is a shared
  constant: write `Vec3f v = D_X;` with `D_X` an extern stub; a local aggregate initialiser
  gives each function its own copy (`chase_camera`).
- In-class inline members of a `#pragma interface` header that the TU's `#pragma
  implementation` emits are not seen in the source by `gen_c --check` (it counts them from the
  built object once `make` has run); defining them `inline` out of class in the TU, before their
  first user, also works (`InputRouter_Port`, `input_router`).
- A clamp the ROM writes as `lwc1 v; lwc1 max; c.lt.s max, v` is `if (v > max)`; `if (max < v)`
  loads `max` first (`updateSideOffset__11ChaseCamera`, `updateCamera__10FreeCamerall`).
- A switch's case bodies are laid out in source order: the ROM order of the bodies gives the
  case order, with `case -1: break;` when the jump table starts one below the first case
  (`menu_input`, `camera_input`, `processEvents__11InputRouter`).
- A destructor that destroys two subobjects with 2 and then frees itself (`flags & 1`) has them
  as members; a base's destructor is passed the caller's flags instead, a second base gets 0
  (`CollisionManager`, collision_manager).
- `.set alias, undefined_symbol` (a compiler name for another TU's asm function, e.g.
  `_._14ScriptedObject = _._14ScriptedObject`) resolves inside the one object only and is not exported:
  repeat it in every TU that needs it (vehicle_object .. collide_object).
- A message object built in a named local and passed by value to a global's method loads the
  global after the argument copy only when it is read through a `static inline` getter
  (`dispatcher()->send__17MessageDispatcherG15DispatchMessagel(msg, 1)`, `advance__11Collectablel`). An out-parameter scalar declared in
  the loop body (`f32 depth;`) gets its stack slot after that block's message temporaries.
- Zeroing a float vector one statement per component gives `sw $zero`; the chained
  `a.x = a.y = a.z = 0.0f` goes through `mtc1` (`advance__11Collectablel`).
- A test of bit 16 of a `u32` flag word compiled as `lhu 0x94; andi 1` is `(flags >> 16) & 1`
  (the accessor `isPaper__10GameObject`); no `u16` view is needed (`begin__16StationaryMotion`).
- A ROM vtable placed before the literals of the functions after it: either those functions are
  an out-of-class `inline` tail emitted by `#pragma implementation` in reverse order (rising_motion,
  rotating_motion, chase_motion; a subclass constructor defined after the base's inline one inlines it), or,
  when one of them stays asm, the vtable is kept as an `INCLUDE_RODATA` stub under `#pragma
  interface` with `.set _vt.<class>, D_<vram>` (driving_motion). The compiler otherwise emits the
  vtable at the end of `.rodata`.
- While the key function (the first declared non-inline virtual) is parked, declare another,
  compiled virtual first so the vtable is still emitted (attached_motion, slide_motion, forward_motion); with no
  compiled virtual left, keep the vtable stub and `.set _vt.<class>, D_<vram>` (wander_motion).
- A jump table that starts one below the lowest real case has a `case N:` label sharing the
  default (`create__18MotionStateFactorylP14ScriptedObject`).
- A virtual whose overriders store their argument as a pointer in one class and a float in
  another takes a register-sized union (`MotionState_Arg`); passed by value it stays in `$a1`.
- `p->x *= s` written through an inline helper taking the vector's address (`vec3_scale(&v, s)`,
  `vec2_scale`) gives the ROM's `addiu $a1, $sp, N` and `lwc1 4($a1)` loads, and loads the
  scale literal first (`begin__13ForwardMotion`, `update__12AimingMotionl`); likewise `vec3_add`, `vec3_sub`,
  `vec3_clear` (stores z, y, x through the pointer) (`update__10GotoMotionl`, `__16StrictPathMotion`).
- A distance written through `static inline f32 vec3_dist(Vec3f* a, Vec3f* b)` with the squared
  terms in their own locals gives the ROM's `sqrt.s`/`sqrtf` sequence (`getThrowDistance__9Newspaper`).
- Return values narrower than a word are not extended by the callee: a `u8`/`s8` function
  returning a wider value emits no `andi`/`sll`+`sra` unless the `return` casts explicitly, and
  its callers mask or sign-extend the result themselves (`findVariableIndex__14ObjectBehaviorl` keeps
  `return (u8)...`; `getVar__14ScriptedObjectl` returns `s8` straight from an `s32` array, and its callers'
  `sll`/`sra` need no cast).
- A member's address the ROM computes in the delay slot of the test of its first field
  (`lw v0, 0x218(a0); beqz v0; addiu a0, a0, 0x218`) is a local pointer to it:
  `GolNameTable* names = &effectNames5B; if (names->entries != NULL) names->findByName(name);`
  (the twelve effect slots of `CinemaScene`).
- A count loop after an assert that the ROM zeroes the counter in both paths (`bnez` delay slot
  and after the `__assert` call) and keeps top-tested is `i = 0; while (1) { if (i >= n) break;
  ...; i++; }` after the `if`; `for` (or `i = 0` before the `if`) rotates it (`readEmbSets__11CinemaSceneP13GolFileParser`).
- The array a loop walks, stored before the loop and its register reused for the end pointer, is
  `arr = new T[n]; ...; *out = arr; e = arr; for (end = e + n; e < end; e++)`; `e = arr` first
  stores the copy (`readEffects__11CinemaSceneP13GolFileParserlPUlPP12CinemaEffectP12GolNameTable`).
- Stores of parameters to fields come out in the scheduler's order: the ROM's stack-argument load
  ahead of an earlier store needed the stack argument's assignment written first
  (`this->movies = movies; this->sound = sound;`, `load__11CinemaSceneP11N64PlatformP15GolRenderDeviceP11AudioDriverP11GolMovieSetPCcl`).
- A float constant the ROM loads once into `$f20` before a loop (two stores of `1.0f` per
  iteration) is a local set before the loop (`f32 one = 1.0f;`); the literal written at each
  store is reloaded every iteration (`readCameras__5WorldP13GolFileParser`).
- A compiler-made local copy of a class's implicit destructor (`_._18GolTrackTextParser`, a leaf parser
  constructed with `new`) sits in the `#pragma implementation` inline tail by where the class's
  header is included: including it between two inline definitions puts the destructor between
  their bodies; its vtable copy still comes before the TU's own vtable (`world`).
- A lookup `if (table.entries) return find(name); return NULL;` lays the `NULL` out first; the
  ROM's call, `j` over a zero, came from `GolNameTable* names = &table; T* r; if
  (names->entries != NULL) r = find(name); else r = NULL; return r;` (`findCamera__5WorldPCc`).
- `for (i = 0; i < n; i++) { next(); char* name = (char*)&names[i]; strncpy(name, ...); }` keeps
  the loop top-tested, as the ROM's name-list readers are; `strncpy(&names[i++], ...)` without
  the body-local rotates it (`readMafNames__5WorldP13GolFileParser`).
- Switch cases that end in the same code are separate in the ROM when each repeats it (only the
  last statements are cross-jumped); falling through from one case into the next shares more and
  makes the function shorter (`readAnimEntities__5WorldP13GolFileParser`, cases 0x33/0x2C).
- A test against 0 that the ROM makes with `slti $v0, $x, 0` + `bnel` (not `bltz`) compares with a
  local that is 0 (`s32 first = 0; if (anim >= first && ...)`): the comparison is expanded against
  a register and folded later (`stepAndPose__10MenuSlider`).
- `li $s2, 1` both in the delay slot of the `e != NULL` branch and after the fallback call is one
  assignment after the join (`if (e == NULL) e = f(4); s32 searching = TRUE;`); assigning it in
  both arms keeps only one (`findNextLocked__9LevelSign`).
- A `switch` whose four cases end alike is cross-jumped into one tail; the ROM's case 0 with its own
  copy and cases 1-3 sharing one came from an `if`/`else if` chain (`advance__9LevelSignl`).
- One pointer local reused for each element looked up (`e = find("LGAR"); e->vfunc26(dt); e =
  ...`) gives the ROM's `addu $v1, $v0` copy before each virtual call; chained
  `find("LGAR")->vfunc26(dt)` does not (`updateArrows__9LevelSignl`). Reusing an earlier local for the last
  element (`box = find("MBOX")`) fixed the whole register allocation of `drawCounts__9LevelSignP14LevelSlotFlagsP11LevelRecordP9LevelInfol`.
- `u8 anim = data->indexOf__9TokenListl(0x4D); blendTo(obj->obj->animEntity, anim);` reloads the entity
  after the call as the ROM does; passing the call as the argument loads it first
  (`advance__9LevelSignl`, `finishEntry__13MenuNameEntry`).
- Two stores through a member pointer (`sound->minDist2 = ...; sound->maxDist2 = ...;`) reload
  the pointer from `this` after each store (no type-based aliasing); the ROM's single load came
  from a `static inline` helper taking the pointer (`setDistances(sound, min, max)`,
  `setVelocity(sound, &vel)`, cinema_positional_sound).
- In a token-parsing loop, `u8field = parser->readFloat() * 256.0f;` lets loop.c hoist the 256.0f
  literal into `$f20` (saved, frame grows); `(s32)(f * 256.0f)` keeps the load in its case, as the
  ROM has (`parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable`).
- Stack arguments the ROM loads all before storing any (five `lwc1`, then five `swc1`) come from
  inline getters (`d->getWidth()`): a call argument is pre-evaluated into a register, a plain
  field read is stored as it is loaded (`start__15ParticleEmitterP11EmitterDesc`).
- A constructor declared with an asm label (`CinemaFade() asm("__10CinemaFade");`) compiles
  under its atlas name; with the vtable still an `INCLUDE_RODATA` stub under `#pragma interface`,
  `asm(".set _vt.10CinemaFade, _vt.10CinemaFade");` after the stub gives the vptr store its symbol
  (seg3 cinema_element..emitter_desc). Destructors can't carry labels and stay parked.
- An if/else-if chain on a field the ROM keeps in two registers (`addu $a2, $v1` in the first
  branch's delay slot) reads it through a `static inline` getter (`eventKind(ev)`,
  `onModelEvent__12CinemaEffectP10MovieEvent`).
- Struct copies to locals made before a test whose arm passes their addresses: through a
  `static inline void vec3_copy(Vec3f*, Vec3f*)` the addresses are computed in the arm, as the
  ROM has; `pos = ev->pos;` hoists them above the test (`onPlaceEvent__12CinemaEffectP10MovieEvent`).
- Two `if (p->q != NULL) p->q->f();` in a row: written in place, jump threading sends the first
  test's NULL branch past the second; the ROM's branch into the second test came from two
  `static inline` helpers taking `p` (`update__15CinemaParticlesl`).
- `if (a & 0x40) { if (!(a & 0x80)) ... }` keeps the ROM's two bit tests; `&&`, a flag local or
  early returns fold into one `andi 0xC0` test (`update__19CinemaScreenElementf`).
- A `u16` field loaded into one saved register and copied to another after the next call was
  read through a `static inline` accessor returning `u32` (`draw__19CinemaScreenElementP15GolRenderDevice`).
- An `s32` field passed where the ROM loads its low half with `lhu` takes `(u16)field` at the
  call (`bindText__10CinemaTextP11CinemaSceneP15GolRenderDevice`, `getStringTable__11CinemaSceneUl`).
- A list walk whose ROM loop has the `link(next)` call at its top, the null test right after it
  and a redundant `bnez e` back at the bottom is `while (1) { if (e == NULL) break; ...; if (e !=
  NULL) e = e->next(); }`; the first element handled before the loop with `i = 0` and a loop
  `while (1) { if (e == NULL) break; e = e->next(); if (e == NULL) break; ... }` (ui_scroll_list).
- A `switch` whose case bodies come out in the order of each body's last case label while its
  string literals come out in the order of their first: one body per case label in label order,
  the duplicates cross-jumped (`drawGoalAndTargets__12UiLevelIntro`, the units "SECONDS".."ALIENS").
- Register copies of a global the ROM loads once (`addu $a1, $v1`, `addu $s2, $s0`) come from a
  `static inline` getter read at each use (`gGameSubContext`, `gWorldLevelDb`, `gLevelTable`:
  `focusIn__12UiLevelIntro`, `focusIn__13UiTitleScreen`, `render__12UiLevelIntro`).
- Argument setup the ROM schedules before stores that precede the call in the source comes from
  an inline helper taking the arguments (`drawCaption(text, e, str)`, `render__12UiLevelIntro`).
- `if (n == 1) .. else if (n == 2) .. else if (n == 3)` keeps the ROM's compare chain; a switch
  makes a range test (`render__13UiTitleScreen`).
- Two operands the ROM loads before a float compare (`atanf` quadrant code) are locals read first
  (`f32 x = dir.x; f32 y = dir.y;`, `advance__13UiTitleScreenl`).
- `if (c) f(a); else f(b);` keeps the ROM's two vtable loads joined at one `jalr`; a local
  argument chosen by the `if` loads it once (`updateSubscriberCount__14UiRoundResults`).
- A count loop that reloads its bound global every turn and indexes the field (`sll`, `addu`) is
  top-tested with a body-local (`s32 v = map->unk70[i]; if (v) ...`) (`updateHouseCount__14UiRoundResults`).
- A derived class whose destructor is declared but defined in no TU still gets its vtable
  emitted where its other overrides are defined; `#pragma interface` in its header keeps the
  vtable an `INCLUDE_RODATA` stub (with `.globl _vt.X; .set _vt.X, D_<vram>` for compiled
  constructors), while the destructor keeps its placeholder (movie_camera_event, movie_light_event, movie_placement_event).
  A base whose destructor is its first virtual needs nothing (movie_event).
- A zero word between a TU's last string and its vtable that nothing references is the
  vtable's `.align 3`, not a second `""` (movie_model_event, material_anim).
- Flags updated in both arms of an `if`/`else` before a call (`flags = (flags & ~0xC) | 8;` /
  `flags &= ~0xC;`) keep the ROM's shared store ahead of the call; one store after the `if`
  through a local is scheduled into the call's delay slot (`advance__5Moviel`).
- `a < n && b <= c` with the second test materialised (`sltu; xori 1; beqz`) is a `static inline`
  helper returning `b <= c` (`startStopEvents__5MovieUlUl`).
- A jump table whose entries all lead to one body is a `switch` with each case written out with
  its own copy of the body (cross-jumped after the table is built); `case 1: case 2: ...` sharing
  one body folds into a range test (`Ldb_ReadPropsName`, `Ldb_ReadPropsColor`, `Ldb_ReadPropsHidden`).
- Stores to a local vector nothing reads (`axis = (0, 0, 1)` after a call) are in the source and
  set the frame: the ROM keeps them (`drawMap__8RouteMap`).
- A small stack struct initialised through a register (`addiu $v0, $sp, 0x10; sw $zero, 8($v0)`)
  comes from a `static inline` initialiser taking its address (`initMask(&bits, &mask)`,
  `Ldb_ReadSpheres`); the same helper inlined one level deeper (an inline helper calling it) loses
  the register form: write the body in the function (`Ldb_ReadValues`).
- An inner read loop the ROM keeps top-tested (`j` back) with the store after the call is
  `while (j < n) { u8 v = read(); data[j++] = v; }` (`Ldb_ReadDataBlocks`).
- String literals of `static inline` helpers come out in the order the helpers are defined: the
  helper with the ROM's first string goes first (`placeHers` before `readScbHeader`, route_map's
  "HVhers3", "GameData", "LEVELS\%s.scb" before `loadHouses__8RouteMap`).
- `#pragma implementation "x.h"` for a header whose class has only an implicit destructor emits the
  vtable and `_._<class>` at the end of the TU as the ROM has them (`_._9ObbParser`, with a
  `pad/` piece after the vtable). `gen_c --check` counts it from the built object (run `make`
  first).
- An implicit destructor emitted with the vtable (`jal` to the base destructor only, no vptr
  store) needs the class to declare no destructor; an explicit empty `~X() {}` stores the vptr.
  With the key function compiled and no `#pragma interface` the vtable and that destructor come
  out at the end; when the ROM's vtable precedes later functions' literals, those functions are an
  inline tail under `#pragma implementation`, the implicit destructor last (seg3 cinema_fade ..
  cinema_positional_sound).
- Two vtables compiled in one TU (the class's and a leaf parser's local copy) come out in reverse
  order of class definition; the local copy's implicit destructor lands ahead of the TU's inline
  accessors when the parser's header is included after their definitions (`particle_effect_set`).
- `t->a[0] = t->a[1] = 0.0f` stores `a[1]` first through an FPR (`mtc1 $zero`); the separate
  stores give `sw $zero` (`startJump__12TrickCounter`'s out-of-line copy).
- `half = strlen(s) >> 1` converted to float goes through a double (unsigned); the ROM's
  `srl; cvt.s.w` is `(s32)(strlen(s) >> 1)` (`emitText__14ParticleEffectPCcP10GameObject`).
- The low byte of a `u16` table entry (`lbu 1(addr)`) is `(u8)table[i]`; reading it through a
  `u8*` folds the 1 into the table's address (`draw__11TrailEffect`).
- A product the ROM loads first (`e->scale * anim->unk40` before `speed * 30.0f`) is a local
  computed before the expression that uses it (`begin__15AnimationMotion`).
- The four main TUs with a static constructor/destructor pair (`game_main`, `n64_app`,
  `gol_font_base`, `tiled_surface`) were compiled `-O3` (2.8.1: `-O2` plus `-finline-functions`):
  every function small enough to inline is deferred and written at the end of the TU in reverse
  order of definition, the static pair (created last, `I` after `D`) first; larger functions
  come out in place. With the source in that order, n64_app and gol_font_base match whole and
  tiled_surface too; game_main's pair and functions match. The tail of small functions after
  `_GLOBAL_.D` is the same TU's. The Makefile's `O3_SRCS` (every game `.cpp`) is built `-O3` (`check-nm` and
  `compare_func` follow it). A `static` global's pair is named
  after the source file (`_GLOBAL_.I.src_main_n64_app.cpp`), a TU with an earlier public
  definition after that (`_GLOBAL_.I.Game_InitHeaps`); a plain uninitialised global goes to
  `.data`, a `static` one to `.bss`.
- Under `-O3` a non-inline function is still inlined into later callers and also emitted.
- Declarations at function scope vs block scope decide stack-slot reuse: a block's slots are
  freed at its end (`makeObject__17GameObjectManagerP12ObjectRecordl`'s frame).
- A float argument passed through a local gives `lwc1`/`mfc1`; a literal argument gives `lui`.
- `if (a || b) given = TRUE;` gives one store, which changes register priority
  (`checkCoin__10GameObject`).
- A pointer local made after the first call gives the address computation before the branch
  (`openSounds__10GameObject`).
- A literal the ROM has twice comes from a `static inline` call wrapper (`makeBillboard`'s 1e37).
- A function whose `a0` is overwritten unused and whose argument comes in `a1` is a method with an
  unused `this` (`resetBar__8RoundHudPCc`, `placeAtPlayer__9UiManager...`).
- A `u16` field written `lw` + `sb` from an `s32` needs the value in a local first:
  `T* p = helper(); s32 v = sub->x; p->f = v;` (`UiCmd_FillLayoutChoice`).
- A string at the head of a TU's `.rodata` that only later functions use is placed by a
  `static inline` getter defined at that point; all its users must then be compiled
  (ui_commands' "MCB0", "CCPT").
- A switch where case 1 falls into case 0 unless a test sends it to default:
  `case 1: if (!(w <= 1.0f)) goto centred; case 0: ...; default: centred: ...` (`drawChar`).
- A character passed unextended (`lbu`, no `sll/sra`) goes to a plain `char` parameter (unsigned
  here: `-D__CHAR_UNSIGNED__`), not `s8` (`getAdvance__12TextRendererc`).
- A string that appears twice in one TU's `.rodata` is two TUs (identical literals share a label),
  unless one copy is written differently (`"%d\0"`): `round_hud`/`ui_manager`.
- A result copied into `$v0` before its test (`addu $v0, $s0; beqz $v0`) after an inlined function is
  one variable assigned from both calls of that function (`playable`, `showLevelSelect__9UiManager`).
- `$a3` stored to its home slot and the floats after it read back from the caller's frame: a `Vec3f`
  passed by value, not three `f32`s (`placeAtPlayer__9UiManagerP9UiElementP10GameObjectG5Vec3f`).
- `if (flag == TRUE)` lets cse use the flag's register for later 1s (`draw__8RoundHud`).
- `x >>= 4; x = 0x100 - x;` in steps keeps one register; the single expression takes a temporary
  (`drawTime__8RoundHudP12TextRendererP10RoundClockP15ObjectNameTable`).
- `i = field; field = i + 1; switch (i)` with a `u32` gives `lw $v1; addiu $v0, $v1, 1`; `switch
  (field++)` adds a move (`updateIntro__9UiManagerUl`).
- `s8 now = value;` before `field = now; if (now != last)` gives the ROM's copy of an `s32`
  (`drawPowerUp__8RoundHudP15ObjectNameTable`).
- Include `ultra_gu.h` right after `common.h`: further down in `sound_source` and `player` (both drafts)
  the calls came out as `sqrtf__Ff`, which nothing defines (cause not traced).
- Functions after a TU's vtable whose literals stand among the ordinary functions' are inline members
  defined there: the literals give each one's place in the source, the reverse of the `.text` order the
  rest (`ui_round_results`). One inlined into a caller calls another (`jal`) when that one is defined later
  (`drawStep` → `drawMap`).
- `slots[i]` beside another array indexed by `i`, against a pointer advanced with `slot++`: the same
  instructions out of line, other registers once inlined (`countMapHits__14UiRoundResults`).
- A literal loaded into a saved FPR in both arms of an `if` and used by their shared tail: each arm has the
  whole tail in the source (`y -= 1.5f; sprintf(...); draw(...)`), cross-jumped later
  (`drawCollected__14UiRoundResults`).
- A copy of a loaded value used only in one arm (`bne $a2, $v1; addu $a3, $v1`) is a second local set before
  the difference is computed; set before an intervening call it lands in a saved register
  (`goal = total;`, `drawCollected`, `drawHitTally__14UiRoundResults`).
- `return a() >= 3 && b() > field;` in a `static inline` helper loads `field` into its own register;
  `field < b()` loads it before the call (`gotAllCoins`, `tickStepTimer__14UiRoundResultsl`).
- A global's value copied to two saved registers (`lb $v0; addu $s0, $v0; addu $s3, $v0`) is an `s8` local
  set from a `static inline` getter returning `s32`, then an `s32` local set from it
  (`drawUnlocks__14UiRoundResults`).
- The same test twice in a row on one register (`bnez $v0; nop; bnez $v0`) is an outer test on a `u32` copy of
  a `u8` field and an inner one on a `u8` copy (`best >= medal`, `had >= medal`,
  `drawMedalResult__14UiRoundResults`).
- `if (!a && !b) { x = 5; break; } ...; x = 4; break;` keeps the store of 5 apart from the next case's;
  `if (a || b)` first merges them (`advanceStep__14UiRoundResults`).
- `-O3` source order shows in the calls: a small function is inlined into callers defined after it and
  called (`jal`) by those defined before it (`findGlyph__11GolFontBaseUs`). The limit is 8 * (8 + arguments)
  RTL instructions (less a few for the arguments): `cc1pln64 -dr` dumps them, so a function the ROM has in
  place can be measured against it (`isSeparatorColumn__11GolFontBasePlPUcll`).
- A variable declared in a loop's body keeps the loop unrotated (test at the top, `j` back); declared at the
  top of the function it lets the test move to the end (`measureString`, `isSeparatorColumn`).
- `w += a + c;` in one arm of an `if` and `w += b + c;` in the other, merged later by cross-jumping, gives the
  sum in `$v0` and no temporary; one `w += x + c` after the `if` does not (`measureString`, `measureWrapped`).
- `srl $a2; addu $a2, $s4, $a2` outside the loop and again at its end: two variables set in both places
  (`off = pos >> 1; p = &addr[off];`), the first taking the second's register (`countGlyphColumns`).
- A clip written `d = hi - lo; src -= (s32)(d * s); dst -= d;` stores `lo` (combine simplifies `hi - (hi - lo)`)
  but keeps the extra references, which decides the registers of everything inlined around it
  (`Font_ClipGlyph`, `drawGlyphs`).
- Unrelated values sharing a saved register in a large function can be one reused variable: try that before
  statement orders (`drawWrapped`: the word's start and width, then the glyph index and run length).
- `if (a && b) x = f(); else if (!b) x = size; else ...` gives the same code as nested `if`s with `x = size` in two
  arms (the second test of `b` is jump-threaded), with one reference to `size` instead of two. References in
  loops weigh most in the allocator's priority, so this decides which of two values takes the lower saved
  register (`computeGrid__12TiledSurface`).
- The same register for an index in one loop and an unrelated value in a later one (`$t0`: the outer index, then
  the best slot; `$a3`: the shift, then the best difference) is one variable used for both
  (`computeGridPow2__12TiledSurface`).
- `-O3` TUs need no static pair: a vtable (or literals after it) in the middle of `.rodata`, a reversed tail of small
  methods, and bodies that exist as a method and inlined elsewhere are the signs. Write the source in natural order
  (constructor first, the tail reversed), without `#pragma interface` or copied `static inline` bodies
  (`track_obj_manager`: 5 drafts and the vtable at once).
- Under `-O3`, whether a function stays in place or goes to the tail tells its RTL size before optimisation
  (parameter instructions not counted) against 8 * (8 + arguments): `refs[i]--; if (refs[i] == 0)` has 3 more than
  `if (--refs[i] == 0)`, an early `return` 1 more than a block, accessors 2 to 4 each, with the same final code
  (`releaseTextures` in place, `releaseMaterials__15TrackObjManagerPCcP14N64MaterialSet` in the tail).
- A local's address used in two calls is recomputed for each (`addiu $a0, $sp, N`, `addiu $a1, $sp, N`) when one of the calls
  is in an inlined helper taking the address; written in place it is kept in a saved register
  (`trackName`, `enterTrackDir__15TrackObjManager`; the game states' `vfunc3` above is the same shape).
- A pointer in `$v1` and its vtable in `$v0` at a virtual call after a call whose result seems unused: the call is in both
  arms of a test of that result and was merged (`beginScene__15TrackObjManager`).
- `lw $s4` for `this` and the next saved register for a global read later, swapped: the function's first lines were an
  inlined method (`drawWorld__15TrackObjManager`).
- `const char* name = obj->name; if (name[0] != 0) { char path[N]; f(path, name, ...); }` sets the name argument before the
  path; `obj->name` in both places sets it after (`releaseObb__17GameObjectManagerP14ObjectBehavior`).
- `total = size = X; f(size);` against `size = X; total = size; f(size);`: in the second form local-alloc
  (`optimize_reg_copy_1`) replaces the argument's `size` by `total`. In a variable set several times, that copy
  to `$a1` was the only thing that made global-alloc prefer `$a1`: without it every later value of `size` lands in
  `$v1`. `cc1pln64 -dg` prints each pseudo's `preferences:`; look there when a whole run of instructions has the
  same wrong register (`Game_InitHeaps`).
- A pointer the ROM keeps in a saved register from its first use, though nothing needs it after the call (`addu $s1, $v0; lw
  $v0, 0x30($s1)`, then the register reused for the next object), had a loop note in between: an assert macro compiled out
  to `do { } while (0)` (`DEBUG_ASSERT`, `include/macros.h`) ends the cse block there, and cse no longer replaces the
  variable by the call's result. At the start of a function it changes the prologue's order instead
  (`UiCmd_ShowSdlm`, `UiCmd_OpenSoundMenu`, `UiCmd_FillAngleSliders`).
- `while (a || i >= last) { i++; if (i >= last) i = 0; }` copies its test above the loop; the ROM's single test that branches out of
  the middle is `while (1) { if (!a && i < last) break; i++; ... }` (`UiCmd_RefreshB`, `UiCmd_NextLevelB`).
- `i = x + 1` in one step loads `x` into another register; `i = x; i++;` keeps one (`UiCmd_NextLevelB`).
- Globals the ROM loads in source order before the first call, with one load per register, are locals for each (`names`, `sub`,
  `table`) rather than one expression (`UiCmd_FillLevelNameB`).
- Two sums of the same address the ROM computes in both operand orders (`addu $v0, $s5, $v1; lw 0x34($v0)`, then
  `addu $v0, $v1, $s5; addiu 0x38`): the second is a local pointer to the array member (`char* name = rec->entries[i].name;`)
  (`UiCmd_FillHighScoresO`).
- `addu $s5, $fp, $zero` at the top of each turn of a loop (an induction pointer copied): `rec = &records[level]` with `rec` declared
  at the top of the function; declared in the loop it is the induction pointer (`UiCmd_FillHighScoresO`).
- A pointer that stays in `$s0` in two loops, though the second never needs it after a call, is one variable declared at the top and
  set in both (`props`, `UiCmd_FillHighScoresB`).
- `return` before a loop inlined under `-O3` (`i = 0;` inside the `if`, not before it) gives a `bnel` straight back to the caller's
  loop; out of line both are the same (`HighScore_AddName`).
- A `switch` on a local copy of a parameter the function also stores changes which of the two gets `$s0`
  (`UiCmd_ShowControls`, `s32 mode = layout;`).
- An index cast in one of two uses (`names[variant]` with an `s32`, then `names[(u8)variant]`) is computed twice until after
  register allocation: the variable stays in its own register and the second shift becomes a copy (`addu $v0, $v1, $zero`,
  `makeObject__17GameObjectManagerP12ObjectRecordl`).
- Constant aggregates (`Vec3f up = { 1.0f, 0.0f, 0.0f };`, a colour) are pooled per TU: equal ones share one label, placed where the first is
  parsed. A vector several functions copy from one label needs no shared variable (`route_map`).
- A variable's loop depth weighs its references in the allocator (`cc1pln64 -dl -dg`: "used N times across M insns", priority
  `floor(log2 N) * N / M`). When the ROM keeps a value used twice in a register and spills one used more, compute the
  references it needs: each extra one per use is one more loop around the uses, a macro's `do { } while (0)` (`drawMarkers__8RouteMapl`, two).
- A flag that is always 0, tested through `$t3` loaded just before (`addu $t3, $zero, $zero; beqz $t3`): one variable set once outside the
  loop, spilled and replaced by its constant (`drawMarkers__8RouteMapl`, `debug`).
- A variable first set to a constant and later reused for a call's result is allocated after the block's temporaries, so it
  takes `$v1` (`s32 r = -1; nearest = r; ... r = getVar(); if ((s8)r != 0)`, `findNearestShown__8RouteMapP5Vec3f`).
- An element's address the ROM puts in a register before reading its three floats (`addu $v0, $s2, $s3; addiu $v0, 0x160; lwc1 0($v0)`)
  comes from an inline helper taking the address (`vec3_distSq(pos, &houses[i])`, `updateNearest__8RouteMapP5Vec3f`, `checkNearHouse__8RouteMapl`); written in
  place the floats are read off the base (`lwc1 0x160($s0)`).
- A struct's float member stored through a cast to `f32*` invalidates every loaded global for cse; through a cast to a struct
  (`((Vec2f*)&p->field)->x`) it does not (`applyLevelPlacement__8RouteMap`: one load of the global for three stores).
- `if (a) f(x, "A"); else f(x, "B");` with `x` read through an inline getter into a local loads it once into `$v1` and copies it in the branch's delay
  slot (`drawPlayerIcon__8RouteMapP10LevelTableP9N64Camera`).
- `n64_render_context` was built `-O3` without a static pair. The signs: a vtable ahead of a later function's literal, with the
  literals of the large functions before it, then a tail of small functions; the same few instructions in several
  functions (a ring allocator, a matrix setter) that also exist as a method of their own.
- A value read through an inline getter and used both in the fall-through path and past a branch lives in two registers
  (`lw $s5; ...; addu $s0, $s5`): cse replaces the uses in the extended block by the getter's result and leaves the copy
  for the others (`entity->overrideAnim[i]`, `drawModelScrolled__16N64RenderContextP14GolModelEntityff`).
- `this->count + s->getCount() > 640` with an inline getter loads `getCount()`'s field first: call operands are evaluated
  before plain ones (`emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl`).
- `type() == 2 || type() == 3` through an inline getter keeps the two compares; on a local or a field they fold into a
  range test (`drawSortedModel__16N64RenderContextP17GolBspModelEntity`).
- `MIN(lrs, 0x7FF)` in gbi's load-block macro stays a branch with the constant folded into its arm when the width and height are
  inline getters returning `u32`; a `(u32)` cast on the field makes it a `MIN_EXPR` (`sltiu 0x800`)
  (`emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface`).
- Two halves packed into a word, the low one in a far register (`$t6`) in every copy: `a = ...; lo = ...; a = (a << 16) | lo;` with
  one `lo` for the whole function (`drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMateriall`).
- Spill slots follow the order of declaration: variables the ROM spills at 0x30, 0x34, 0x38, 0x3C are declared in that order
  at the top, even when set later (`emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl`).
- Two functions with the same body, one in place and one in the `-O3` tail: both call a third that is inlined, and the
  one with fewer arguments is over its limit (`enableZBuffer__16N64RenderContext`, `disableZBuffer__16N64RenderContextl`).
- `if (p == NULL) f(a, x, c); else f(a, p->m, c);` is cross-jumped into one call and loads `p` straight into the argument
  register (`lw $a1; bnez $a1`); a local or `?:` for the argument tests another register (`pose__11N64SkeletonP5Mat4f`).
- The `-O3` limit counts the RTL before optimisation, so it dates the getters: a function the ROM has in place that counts
  a few too few reads fields through inline getters (each adds one or two) (`buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx`,
  `setZBufferEnabled__16N64RenderContextl`). The same code either way; the place in the TU tells.
- `p[i].field` at each use gives offset + base (`addu $v0, $s2, $v0`); a local `T* e = &p[i]` gives base + offset and so
  do `&p[i]` as an argument and `&p[i].field0` (`loadResources__8N64Scene`).
- Arguments loaded into registers before the call's own setup (`lwc1 $f0; lwc1 $f2; ...; mfc1 $a3, $f0; swc1 $f2, 0x10($sp)`) come
  from an inline wrapper around the call, whose parameters are evaluated first (`Billboard_setAnimEntry`,
  `loadResources__8N64Scene`).
- A loop counter in a lower saved register than the loop's induction variables is one variable shared by all the
  function's loops (`loadResources__8N64Scene`, nine loops).
- A TU whose functions stand in reverse declaration order, the constructor and destructor last, was built `-O3`, whatever its
  size: check it before anything else, even when `-O2` with the source reversed matches (`n64_platform`, `gol_name_table`,
  `n64_tiled_surface_set`).
- In 240 of the 265 TUs with both, the atlas has a class's constructor after its destructor: the reverse order of `-O3`'s
  tail. The whole game was probably built `-O3`; where `-O2` matches a TU with reversed or `inline` definitions, that source order
  is an artefact.
- The seg3 movie TUs, `movie_set`, `material_anim`, `level_sign` and `ui_level_intro` were built `-O3`. The implicit destructor of a
  leaf parser (`_._21GolMovieSetTextParser`) stands in the tail between the accessors and the constructor when the parser's
  header is included between their definitions.
- A function just over or under the `-O3` limit tells how its source was worded: `if (isLoaded()) release();` adds the RTL that
  keeps `load__12MaterialAnimP15GolRenderDevicePCcl` in place, where `if (tracks != NULL)` gives the same code in the tail
  (likewise `findNextLocked__9LevelSign`, with `setNextLevelName` and an explicit `break`).
- A pointer copied in the first block, the copy used only in a later arm (`lw $s1, g; ...; addu $s0, $s1`): `T* a = g; T* b = a;` on
  consecutive lines, one for each arm. cse only exchanges a copy with the load right before it; with a statement between
  them the copy disappears. The scheduler moves it down, past calls too (`drawHousesToHit__12UiLevelIntroP9LevelInfo`,
  `drawInfoPanel__9LevelSignP9UiElementl`).
- A loop's guard and first instructions in both arms of an `if` (`bnez $a1; ...; beqz n, end; j loop`) is an outer test of
  both: `if (p != NULL || n != 0) { if (p != NULL) f(p); for (...) ... }` (`draw__5MovieP15GolRenderDeviceUl`).
- One use of a constant too few for its saved register: uses inside a loop count more, and a `do ... while (0)` is one
  (`render__12UiLevelIntro`).
- `s4`/`s0` for `(u8)index` computed once against computed at each use: `u8 l = index;` for some of the uses and `(u8)index` for
  the others; cse does not join the two (`pressDown__9LevelSign`, `select__9LevelSign`, `drawInfoPanel__9LevelSignP9UiElementl`).
- A value tested and then dead, but in a saved register (`addu $s1, $v0; beqz $s1`): the variable is used again later for
  something else (`next = getLink(...)`, then `next = element("TBOX")`) (`drawArrows__9LevelSign`, `pressRight__9LevelSign`,
  `pressLeft__9LevelSign`, `render__9LevelSign`).
- `table[(u8)(i - 1)]` with the index computed before the table is loaded is an inline getter taking a `u8`
  (`drawArrows__9LevelSign`).
- A switch on 0..3 that tests `slti 2` before `beqz` has a signed operand; an unsigned one goes straight to `beqz`
  (`drawMedal__9LevelSign`).
- A literal the ROM hoists out of a loop one call earlier than a local set at the same place is the literal itself in the loop
  (`read__17MovieAmbientEventP13GolFileParser`).
- `if (a && f()) {} else { body }` around calls, or `if (!a || !f()) { body }` inside a loop, builds a flag
  register; `if (!a) { body } else if (!f()) { body }` with the body written twice is cross-jumped into the
  ROM's plain branches, and the doubled references also move the body's variables to lower saved registers
  (`readNotes__17ControllerPakMenuP13PakFileSystem`).
- A constant stored in one arm of a loop's `if` that the ROM keeps in a saved register (`li $s5, 5` before
  the loop, frame 8 bytes larger) is a local set before the loop (`render__17ControllerPakMenu`).
- Two globals read at the top through `static inline` getters, used in a first arm through the loaded
  registers and afterwards through saved copies (`addu $s4, $a0` / `addu $s5, $s0` around the branch):
  locals set from the getters, in the ROM's load order (`deleteNote__17ControllerPakMenu`).
- `-O3` again (`ui_element`): the function written first is in place when it is too large to inline. Besides
  the instruction limit there is one on the number of insns ever created (`cc1pln64 -O3 -dr`, highest uid):
  3 * 8 * (8 + arguments), 240 for a method with one argument. Accessor inlines raise it without changing the
  code, so a function the ROM has in place although it is small read its fields through accessors
  (`getLink__9UiElementl`).
- `-O3` is not ruled out by tiny functions between larger ones: everything from the first of them on may be the
  deferred tail (`controller_pak_menu`: `focusIn` to the destructor, with `select`, `pressUp`, `pressDown` before the
  constructor). A large function that repeats a small later one (`deleteNote`, `hideDeleteButtons`) inlined it. A tiny
  function before large ones that cannot be deferred was large before its dead code went (`touchPak`, see the end).
- `x->kind == 8` as `xori; beqz` before a constant result is an inlined `return kind == 8;`
  (`isListItem__9UiElement`); written in place it is `li; beq`.
- `e->f(); while ((e = e->next()) != NULL) e->f();` merges the two calls and keeps the argument's copy in the
  loop branch's delay slot; a `do`/`while` sets it in the call's (`showAll__9UiElement`).
- `if (a) { if (b()) return f(); } ...`-style checks inlined into several callers: one early return per test
  (`if (!dev) return FALSE; if (!dev->pakInit()) return FALSE; return x == 0;`) with the tested pointer read
  through a `static inline` getter gave all of pak_save_menu's callers at once.
- A loop inlined from another method that is also emitted on its own, with no guard where the argument is a
  local array (`if (str != NULL)` folded), is an `-O3` sign (`draw` in `drawFormatted`, `text_renderer`).
- A value rebuilt from memory at each use in a register nothing else needs (`lui $a3; addiu $a3; lbu $a2,
  0($a3)`), and block copies that start at `$a3` instead of `$t0`: a variable initialised from a constant that
  got no register, reloaded from its constant in `.rodata` (`char suffix[1] = { 'A' };` as the first local,
  `init__12TextRendererll`). A 1-byte constant between string literals is such an initialiser.
- A statement before the declarations (`text->factory = g;` then `const char* names[64] = { ... };`) runs
  before the tables are copied; locals keep their place in the frame (`init__12TextRendererll`).
- A load whose value nothing uses is `s32 c = o->x; o->x = c;`: cse drops the store, the load stays
  (`drawFormatted__12TextRendererPCcPvfffl`).
- An element address computed again after a call that stands in one arm of an `if` (`andi; sll; addu`
  repeated): the arms are an `if`/`else` (or two `return`s of an inline helper); `x = NULL; if (a) x = f();`
  lets cse carry the address over the skipped block (`findFontMaterial` in `init__12TextRendererll`).
- `if (a) { long } else { short }` in a loop puts the short arm after the long one with no label before the
  long one, so reload keeps a spilled value in its register into it; `if (!a) { short; continue; }` reloads it.
- `line[n] = ' '; line[n + 1] = '\0'; n++;` is `addiu $v0, $s2, 1; addu $s2, $v0`; `line[n++] = ' ';
  line[n] = '\0';` adds to `$s2` itself.
- `w /= 10.0f; return w * scale;` keeps the quotient in `w`'s register (`div.s $f4, $f4`); one expression does
  not (`getAdvance__12TextRendererc`).
- A fourth saved register order: `s16 i; const char* s = p; s16 len = strlen(s);`, walking the copy instead of
  the parameter, moves `this` behind the other parameters (`drawClipped`, `drawAtObject`).
- A `switch` whose cases share tails the ROM keeps in the last copy, with `j end; addu $v0, $zero, $zero` after
  most: every case ends in `break` and the function in one `return 0;` (the delay slot takes it from there).
  `return 0;` in each case keeps the first copies (`handleResult__11PakSaveMenul`).
- `u32 pages = 123;` after a call in the source moves past the call's argument setup but still before the call
  (`hasRoomForSave__11PakSaveMenuP13PakFileSystem`, `isPakFull__11PakSaveMenu`).
- A local object's destructor call repeated with `addu $a0, $s1` in some arms and `addiu $a0, $sp, N` in others: those
  arms `return` (`overwriteSave__11PakSaveMenu`).
- `memcpy(&local, bytes, sizeof(local))` from a byte array tests the alignment at run time and has both copy loops;
  a struct assignment through a cast has one (`readSave__11PakSaveMenuPl`).
- An array element's address built as `(index + frame) + offset`, sharing the frame's base register with another local,
  is an argument of an inline call (arguments expand as sums): `setEntryName(rec, k, names[n])`
  (`applySaveImage__11PakSaveMenu`). Through an accessor (`scoreAt(&image, i, k)`) the base is also computed in place
  instead of hoisted (`buildSaveImage__11PakSaveMenu`).
- The order in which a loop's induction variables are stepped is the order of the pointers' declarations in its body
  (`row = image.scores[i]; rec = &records[i];` in `applySaveImage`).
- `nm_rank.py` prints `j sym` for every jump, so a jump to the wrong label inside a function does not show; the full
  build does (`applySaveImage`: `gRoute->dirty` is set after both arms).
- `addu $v0, $s0, $s1; lw 0x14($v0)` computed again for each read of one field of an array element (`offset + this`, the
  offset kept): the reads are inline methods of the element (`ports[port].hasPak()`, `.isRumbling()`); direct accesses
  share one `this + offset` (`pauseRumble__11InputRouterl`). An update through such a method is
  `addiu $v1, 0x14; lw 0($v1); sw 0($v1)`. `a && b` of two of them in one condition with other tests builds a flag;
  nested `if`s branch (`stopRumble__11InputRouterl`).
- An inline setter with a constant argument (`setHasPak(TRUE)`: `if (on) flags |= 1; else flags &= ~1;`) costs several
  RTL instructions in the `-O3` size count and none in the code (`init__11InputRouter`, kept in place by it).
- Two fields of one array element written through two registers (`addu $v0, $a1, $a0; addu $a1, $v0`), and in a loop two
  offsets `0x1C + 8i` and `0x20 + 8i` added to `this`: pointers to a flat array's elements, set before the stores
  (`u16** a = &list[i * 2]; u16** b = &list[i * 2 + 1]; *a = x; *b = y;`), the same source inlined in the loop
  (`setMap__12InputHandlerlPUsT2`, `setMaps__12InputHandlerP17InputHandler_Maps`, `bind__11InputRouterll`).
- `map + offset` in `addu` for `getMap()[i]`: the element comes from an inlined method that returns its address
  (`*getButtonMapSlot(e)`, `readButtonMap__12InputHandlerP10InputEvent`).
- Two saved registers swapped between a parameter used all over the function and a local of one loop: compare their priorities
  in the `-dl` dump (`floor(log2 N) * N / M`); a tie goes to the lower pseudo, and one reference a loop level deeper decides it
  (`processEvents__11InputRouter`).
- A search loop whose found block stands after the loop and computes the element's address again from the index
  (`sll; addu; sll; ...` where the loop has a running offset) ends in `break`; `return` there keeps the block inside the loop
  with the loop's address (`stopAt__9SfxPlayerP5Vec3f`, `for (...) { if (pos(&v[i]) == p) { v[i].release(); break; } }`).
- `if (a && f())` with `a` an inlined two-test helper: nested `if`s give the ROM's one flag tested once
  (`li $v1, 0; ...; sltiu $v1; beql $v1`); `&&` of the two calls adds a second flag (`setSoundVolume__9SfxPlayer...`).
- `Vec3f v = { 0.0f, 0.0f, 1.0f };` after the call that comes before it in the ROM (`memset(&pos, ...)` first) is a declaration in the
  middle of the block (`updateListener__9SfxPlayer`).
- Two registers swapped between a pointer that walks a command list and a counter: the pointer is stepped in each `case`
  (`n += 1; p++; break;`, `default: p++; break;`), cross-jumped into one `addiu` later. The doubled references raise its
  priority, and they also decide which case constants are hoisted (`computeDlSize__8N64ModellUl`,
  `drawTransformed__8N64ModelP16N64RenderContextP12GolModelBase`, all of `n64_model`'s list walkers).
- `cmd & 0xFFFF` in the same register in every case (`$a3`), computed first in each: one `index` variable for all the cases
  (`buildDisplayList__8N64Model...`).
- `addu $s1, $s0` after `&gfx` was passed to a call, then `lw $v0, 0($s1)` in the loop: the code in the loop uses the local
  `gfx` itself (`gfx++`) and loop.c hoists its address; a `Gfx**` variable or an inline helper gives other registers.
- The order in which a gbi macro's operands and its `gfx++` come out follows which of them are locals: slot, count and vertex
  pointer as locals before `gSPVertex(gfx++, ...)` (`buildDisplayList__8N64Model...`).
- `andi $v0; addu $t2, $v0` for a value that is used and then counted up: a second variable (`n = slot;`) for the loop.
- A `-O3` size limit on the uid (3 * 8 * (8 + arguments)) is reached with few instructions to spare: `for (u32 i = 0; ...)` creates one
  insn less than `u32 i; ... for (i = 0; ...)` and moved `computeMaxDlSize__8N64ModelP7BspTree` (240) to the tail.
- A single pointer local set from a `static inline` getter of a global explains two registers for it (`lw $a1; ...; addu
  $s3, $a0`): cse uses the getter's result in the first block and the local after it. Writing two locals gives the same
  code, the getter also its RTL size (`beginRoundSummary__10LevelTable`, `showsTargetArrow__10LevelTable`,
  `load__10LevelTablePCc`).
- `-O3` TU boundaries without a pad: large functions standing after a tail's end (a constructor) start a new object; a
  small function called with `jal` by functions written after it is in another object; objects start on 16
  (`house`/`route`/`byte_set`, `level_table`/`level_info`).
- A loop that does not turn `slots[i]` into a moving pointer (`sll; addu; lw 0(v0)`) though the address is set in it: the
  pointer is a local of the function that a later loop sets too, unused there (the ROM keeps that loop empty)
  (`restoreSaved__5RouteUcP14LevelSlotFlags`).
- `i = 0; slot = save->slots` set up after the loop's hoisted constants is an inline getter of the array
  (`slotsOf(save)[i]`, `saveSubscriptions__5RouteP14LevelSlotFlags`); set before them, a pointer local.
- A load of a global that stays behind a store through a pointer: that store goes through an `s32*` (an inline setter), not a struct
  field; the scheduler lets a fixed-address load pass struct stores (`storeResults__10LevelTable`).
- `mov.s $f6, $f2; c.lt.s $f6, $f8` for a distance made positive: an inline `if (x < 0.0f) return -x; return x;`; with
  `x = -x` the copy is merged (`project__4PathPUcG5Vec3fP5Vec3fT3Pf`).
- `addiu $v0, $sp, N` once for the first of two local vectors added by an inline helper, the second read off `$sp`: the
  first is passed through a `Vec3f*` local (`getNodeDirection__4PathUcP5Vec3f`).
- `u32 i = index;` beside a `u8 index`: the masked copy is reused across the call, the narrow one is masked again at each
  use; which of the two a test or a sum takes decides the saved registers (`climbToNearestNode__4PathUcP5Vec3f`).
- `(a & 0x10) || (a & 0x20)` kept as two tests: an inline helper returning `flags & bits`, called for each
  (`testPowerslide__8Tutorial`, `testAnySpin__8Tutorial`; closes the open entry above).
- `if (x == N) { short } else { long }` against `if (x != N) { long } else { short }`: the same instructions, but the second
  drops a later `addu $a0, $s0` that the label of the first keeps (`runTimedStep__8Tutorialll`).
- An argument passed without its mask or sign extension (`lw $a2, 8($a1)`) where the callee extends it: the parameter is
  an `s32` the callee casts (`findObject__12ObjectDescDbPCcl`).
- The literals of a global pointer array open the TU's `.rodata`, after any "NULL" of a header
  (`gTutorialTexts`): a piece before them that ends in text belongs to the next TU.
- Block variables and the stack: a fresh slot of a 12-byte struct counts 12 bytes, though it takes 16 of the frame; at the end of
  the block its slots join the free ones, and each request then takes 16 of their sum. So after a block with five
  `Vec3f`s (60 bytes) the next has room for three (48) and a fourth of exactly 12, and its fifth is new: the ROM's gaps
  (0x70 unused, then 0x80) need no unused variable. An inline function's own locals count 16 each
  (`interpret__14ScriptedObjectPUc`: the one `Vec3f` inside `vec3_addScaled` decides where a later case's `Vec2f` goes).
- A value copied to its saved register right after the call (`addu $s0, $v0; addu $a0, $s3; ...`), not in the next call's delay slot:
  the variable is set more than once, e.g. declared at the top and shared by several `switch` cases (the scheduler only
  delays registers set once) (`interpret__14ScriptedObjectPUc`, `x` and `v`).
- `if (x < 0.0f) return -x; return x;` in an inline `absf` keeps the argument in a register of its own (`mov.s $f20, $f4; c.lt.s $f20`)
  and leaves a dot product's `mul.s` in the order of its terms; `?:` and `x = -x` change both
  (`interpret__14ScriptedObjectPUc`, OBB_CENTRALIZE).
- A byte read through `u8** p = &code; u8 b = *(*p)++;` is masked again where it is used (`andi 0xFF`); the same expression
  returned by an inline function is not, and `*out = *(*p)++` in one stores the byte and reads it back (`lbu`, `sb`, `sw`,
  `lbu`) (`interpret__14ScriptedObjectPUc`).
- `lui $v0; addiu $v0` both before the epilogue's loads: a result variable set in each arm (`point = &sPoint;` twice, then `return
  point;`); `return &sPoint;` puts the `addiu` after them (`nearestPathPoint__14ScriptedObjectUl`).
- Vector code after a join that takes the addresses from saved registers is written in place (`vec3_cross(&side, &c, &d);
  vec3_normalize(&c, &c);`); through an inline helper taking `&c` the addresses are built anew (`interpret__14ScriptedObjectPUc`,
  OBB_VFACE).
- Accessors of other classes (`e->animSet[0]`, `house->subscriber`, `e->flags |= ...`) count for the `-O3` limit too: functions the
  ROM has in place that count ten or twenty too few read everything through them (`nextAnim__14ScriptedObject`).
- A constructor of 45 assignments is over `-O3`'s limit on insns ever created (each statement's line note counts); the same fields as
  member initialisers are not (`__12ObjectRecord`: 241 against 198, limit 216).
- A loop test `base + count < index` whose sum the body computes again from memory: another field is stored first (`descIndex++;
  base += count;`); with `base += count` first cse reuses the sum (`getAt__15ObjectGroupIterUl`).
- A search loop entered with its first element already fetched, whose fetch at the bottom jumps back to the one before the loop: `x =
  get(); n = x->n; while (1) { if (n != 0) break; ...; x = get(); n = x->n; }`, and `p = NULL; return r;` at each of the two ends
  keeps two copies of the store (`next__15ObjectGroupIter`).
- Two `-O3` tails in one file (large functions again after small ones) are two TUs (`object_group`, `object_record`).
- A constructor before the destructor does not rule `-O3` out: the constructor is too large to defer and stays in place, the
  destructor is in the tail (`player`, `chase_camera`), or the destructor is implicit and comes out with the vtable (`obb_loader`).
  Check the calls: a deferred function is called (`jal`) by those in front of it in
  the source and inlined into those behind it, so the calls and the inlined copies place every function.
- The `-O3` limit again: more than 8 * (8 + parameters, `this` included) RTL instructions, or uids over three times that, keeps it in
  place. Which wording does it: a getter per global (`playSound__6Playerl`), `gTable[g].field` for every field instead of a row
  pointer (`applyZoomPreset__11ChaseCameral`), a vector helper instead of the sum written out (`pushOutOf__11ChaseCameraP10GameObject`).
- Two pseudos with the same short life whose order is off by one reference: a variable declared once at the top of the function and
  used by each of its loops (`i`, `desc`) adds up the references of all of them (`build__5World`); a variable reused for a later,
  unrelated pointer counts those references too, even where combine folds them away (`props`, `finishEntry__13MenuNameEntry`).
- `do { x; } while (0)` around a statement counts its references twice and can leave the code as it is (`removeItem__12UiScrollListSc`, `shoot`).
- `s32 sound = a == 0 || b == 0;` materialises the flag with two references to `sound` fewer than the `if`s (`render__15SoundMenuSlider`).
- `m = e->over[i]; if (m != NULL) t->start(m, ...); else t->start(e->anim[i], ...);` is cross-jumped into one call, and `m`, set once, is
  scheduled early (a pseudo set twice is not): the instructions of an unrelated chain before it move (`bindEntityTracks`).
- `T* s = getter(o); s->f(...)` with an inlined `f` that uses `this` after a call: the load goes to `$a0` and is copied to the saved
  register in the delay slot (`setUpCamera__5WorldUlP13GolCameraBase`).
- `&parser` passed to a chain of calls: one saved register for the later ones but `addiu $a0, $sp, N` for the first of each block: the
  first call is a statement macro (`do { parser.expectToken(x); } while (0)`), whose loop notes end the cse block (`Obb_Load`).
- A 1 (or an address) hoisted out of an inner loop but not out of the outer one is the parameter of an inlined setter (`setGlobal(p, 1)`): a
  user variable only leaves a loop that uses it in one block (`Obb_Load`, `Path::global`).
- Strings a function refers to inside another object's string table: the table is this TU's C++, with its names as literals
  (`"VAR_ATTITUDE"` in `gObbKeywords`). Splat's "object start before the first label" rows can cut such a table in two.
- `table[i].field` in a search loop, with one body local, keeps the address in one register and the loop top-tested; a pointer stepped
  beside `i` is strength-reduced to another base (`award__12TrickCounter`).
- A local vector read through a register (`addiu $v0, $sp, 0x50; lwc1 4($v0)`) beside one read off `$sp`: the first is the local of an
  inlined function that passes it to another inlined one (`out = a * s + b * t` built on `out = a + b * s`;
  `updateView__11ChaseCameral`). Slots behind a freed block that stay unused are such a local, too.
- `dir = (Vec3f){ 0.0f, 0.0f, 1.0f };` gives the pooled constant's block copy into a variable used before (`updateView`).
- `x = a; x = x * k1 * k2;` keeps the result in `x`'s register; one expression gives it to the first free one (`shoot__6PlayerP5Vec3fT1PCc`).
- `ab = a * b; ab *= k; r = c * c - a * a - b * b; r /= ab;` (`Math_TriangleAngle`): which of the steps are statements decides the schedule,
  out of line and inlined; when one form matches only the function itself, try the others on both.
- `o->copyPosition(&p)` (an accessor) against `p = o->pos`: the assignment leaves `&p` in a pseudo of its own that later uses share and
  loop.c hoists (`render__6Player`).
- A `u8` local kept in memory (`sb` to the stack, `lbu` after a call) has its address taken by an inlined helper (`advance__6Playerl`).
- A field read again at each use (`a = this->x; b = this->x; c = this->x; if (this->x == 0)`) leaves one load and a register copy
  for each (`addu $v1, $v0; addu $a0, $v0; addu $a1, $v0`); a local for the value leaves none (`draw__14ParticleSystemP15GolRenderDevice`).
- `addu $a0, $zero, $zero` in the delay slot of the first of two flag tests, then `bnez $a0`, with the flags word in `$v1`: an inline
  `return !isReady() || !isRunning();` over one-bit accessors. The same ladder written with a local has the two registers
  swapped, and `!(flags & 1) || !(flags & 2)` in one expression folds into `andi 3` (`update__14ParticleSysteml`).
- `lw $v0, head; beqz $v0; addu $v1, $v0`: the getter is called twice (`if (getFree() != NULL) { p = getFree(); ...`)
  (`takeParticle__14ParticleSystem`).
- `while (1) { s32 left = n--; if (left == 0) break; ... }` gives `addu $v0, $s4; beqz $v0; addiu $s4, -1`; `while (n-- != 0)` compares
  with -1 after the decrement (`emit__14ParticleEffectP10GameObjectP5Vec3fl`).
- `s32 ch = *str` in a `while (*str != '\0')` loop keeps the test's `$v0` and copies it (`addu $s0, $v0`); a `char` or `u8` local is the
  tested register itself (`emitText__14ParticleEffectPCcP10GameObject`).
- A constant passed twice (`li $a3, 20; addu $v0, $a3; sw $v0, 0x10($sp)`), set ahead of the loads of the other arguments: object and
  arguments all come from inline getters (`systemOf(handle)->init(platform(), device(), 20, 20)`, `loadParticle__14EffectDatabaseP20ParticleEffectRecord`).
- `*handle->unk3C = x` through an `s32*` against a struct field (`((Trail*)handle->unk3C)->platform = x`): only past the field store is the
  next call's global loaded first (`loadTrail__14EffectDatabaseP17TrailEffectRecord`).
- `if (a < n) return f(n - 1)->x; else return f(0)->x;` is cross-jumped into one call and loads `a` before `n`; an index local set
  in the arms loads `n` first (`claimAny__18EffectResourceListP6Effect`).
- `lw $v1, 0($v0); ...; lw $v1, 0($a0)`, the first load dead: a `|=` of 0 in an inline command writer (`writeTriangleCmd(i, 0, ...)`).
- Two products over the same fields, the fields loaded again for the second: the second in the ROM can be the first in the source. With
  `indexCount = s * t * w * 2;` before `n = (s * t + 1) * w;` the store makes cse reload, and the scheduler moves the block
  behind the other. The other order gives the same instructions with one register off (`$v1` for `$a0`), which no wording of
  the expressions changes: try the order of the statements first (`build__5TrailP11TrailParams`).
- Two variables in each other's register, one reference apart (`-dg` order, `-dl` counts): the calls in both arms of the `if` are a statement
  macro (`do { f(a, b); } while (0)`), which counts the references in it twice (`writeBatch__5Trail`).
- A namespace-scope `static const` struct comes out after the functions and the vtable; with an `extern` declaration of it in a
  header it comes out where it is defined, ahead of them (`trail_effect`'s colours).
- A small function inlined into one large caller but called (`jal`) by a later one: the later caller calls a wrapper written
  before it (`setAnim(a)` -> `setAnimAt(a, 0)`), inlined with the call in its code (`update__17GolAnimatedEntityl`).
- `addu $v0, $zero, $zero; sll $v0, $v0, 2; addu $v0, $a0, $v0`, an index that is always 0 but not folded: a search loop over
  `N - 1` slots with `N` 1 and a signed counter, removed after cse (`attachSkeleton__17GolAnimatedEntity...`).
- A float compared with itself loaded (`c.lt.s $f8`, then `mov.s $f0, $f8` before the loop): the loop's condition reads the
  field (`while (animRadius[0] < d)`), hoisted by loop.c; a local gives one register (`testFrustum__17GolAnimatedEntity...`).
- `p = t->getAnim(i)` (an inline accessor) leaves a copy of the address (`addu $v1, $a0`) used in the arm with no call; `&t->parts[i]`
  does not (`poseSkeleton__17GolAnimatedEntityl`).
- Variables set in a loop's body but spilled below the loop's hoisted addresses are declared at the top (`hasRot`,
  `poseSkeleton__17GolAnimatedEntityl`).
- A stack argument loaded where it is used, then copied (`sw $v0, 0xA8($s0); addu $v1, $v0`) and tested: the test reads the field
  just stored (`unkA8 = a4; ... if (unkA8 == 0)`, `playAnim__17GolAnimatedEntityllflll`).
- An implicit destructor copy (`_._7GolFile`) between a class's accessors and its constructor, and its vtable ahead of the
  class's own: the header of the copied class is included after the accessors' definitions (`mus_audio_driver`).
- Constant stores to consecutive fields: the ones sharing `$v0` keep their source order, stores of registers and zeros are
  free and sink below them in source order. A constant in its own register (`li $s5, 1`) stays next to the `li` it
  followed in the source, and loads of the same group stop right after it (`init__14MusAudioDriverl`).
- An argument copied after its `NULL` test and the next load (`beqz $a1; lw $v1, 0x6C($a0); ...; addu $a2, $a1`): a second local set
  after the tests (a cast to a derived class) (`destroySoundBank__14MusAudioDriverP12MusSoundBank`).
- A second `mtc1 $zero` for a 0.0 the function already has in a register: the arms of the `if` before it compute a value each (`pan =
  x * -0.7f; else pan = x * 0.7f;`, merged by cross-jumping later); with a constant chosen in the arms cse carries the first zero
  over (`computeWithoutListener__11SoundSource`).
- An inlined dot product in steps (`d = a->x * b->x; d += ...; d += ...; return d;`) schedules and allocates differently from one
  expression, with the same instructions (`computeForListener__11SoundSourceP13SoundListener`).
- Which of two accumulators gets the lower saved register can hang on the order of their final uses: the stores after the loop set
  their live lengths (`update__11SoundSourceP13SoundListener`).
- A copy in the delay slot of a `beqz $s0` whose source is `$s0` (`addu $v1, $s0`): the copy is set before the test (`e = chain; if (e !=
  NULL)`; cse tests the original); set inside the block, reorg takes another instruction (`getStats__15StringHashTable...`).
- A call's result copied to its saved register before the next call's arguments, and masked later (`addu $s1, $v0; ...; andi $a1, $s1,
  0xFFFF`): the `u16` loop counter itself holds the count (`i = readInt(); ... allocate(i); while (--i != 0xFFFF)`, `SfxBank_ReadSrb`).
- `li $v0, N` instead of the other case constants' `$a3` in a `switch` inside a loop: loop.c hoisted all constants but the last. It
  stops when 61 - 3 * (already moved) is below the loop's instruction count (`cc1pln64 -dL`), so the count before flow is
  readable from the ROM (`SfxRegistry_ReadSpb`: at least 50, the draft has 42).
- A struct passed by value whose last word is loaded late, after the call's other arguments: it is a smaller struct and a
  separate stack parameter (`beginFrame__18N64OffscreenDevice...`: three words and the flags).
- Two loads before a call the scheduler would swap (`lw $a0, effect; lw $v0, priority; sw $v0, 0x10($sp)`): the notes of a compiled-out
  assertion between them (`DEBUG_ASSERT`) keep what is before it before it (`start__13MusSoundVoicel`).
- A parameter that arrives in `$a2` though the function uses no other: it has the two before it as well, unused, like its sibling readers
  (`Ldb_SkipRecords(db, section, parser)`); they also raise its `-O3` limit by 16 instructions.
- Six `switch` cases with the same body, in place although the code is 25 instructions: each case reads its object through an inline
  getter (and a typed local of its own); nothing of it is left after cross-jumping (`Ldb_ReadPropsHidden`).
- `addu $s3, $s0` in the delay slot of a test, the copy used only in the `else` arm: `T* block = rec->props; T* props = block;`, the first arm
  written with one and the `else` with the other. It also keeps the `else` arms of a `switch`'s cases from being merged (`Ldb_ReadProps`).
- `f(1)` ... `f(2)` written in each arm of an `if` chain is merged into one `jal` with the argument's setup in every arm; a
  variable set by the chain needs no `addu $a0` in the arms (`Ldb_ReadProps`, `makeProps`).
- Offset + `this` computed again for each field of `entries[i]` (`addu $v0; addu $v1, $v0; addu $a0, $v0` before three stores): inline
  methods of the element, setters too (`resetCheats__10CheatCodes`, `isEntered__10CheatCodesPCc`).
- A 1 loaded into a far scratch register right before its store in a loop (`addiu $a2, $zero, 1; sb $a2`): the constant was hoisted,
  got no register and was rebuilt at its use; hoisted because it is an inline setter's argument (`showCodes__10CheatCodes`).
- A float in `$f2` with its constant in `$f0` (`lwc1 $f2, y; lwc1 $f0, K; sub.s $f2, $f2, $f0`): the variable is shared by two arms, so it is
  allocated after the constant; set in steps (`offset = y; offset -= 2.0f;`) (`draw__8RoundHud`).
- Two saved registers at equal priority (12/110 against 10/92): the order of the last assignments in a `switch`'s cases decides, the
  later use of one makes its life an instruction longer (`drawScore__8RoundHudP12TextRendererP15ObjectNameTable`, `target` last).
- `while (head != NULL && head->time <= clock) { T* e = head; ... }` gives the `lw $a0; ...; addu $a1, $a0` of a list's head; `while ((e =
  head) != NULL)` loads it into the variable's register (`fireDueEvents__10RoundClockUl`, `freeAll__11ScriptCache`).
- `u16* map = gTable; if (map == NULL) return; for (i = 0; ...) map[i]` puts the loop's hoisted constant before the moving pointer;
  a pointer stepped in the source comes before it (`PlayerInput_IsHeld`).
- Data definitions between functions: a pointer array's strings land between the literals of the functions around it, so the place of a
  table among the functions shows in `.rodata` (`gCrashQuips`).
- A branch on a real bitfield (`return bits->onGround;` in an inline accessor) with two equal arms: after the arms are merged the branch and
  the `andi` go, the `lw` and the `srl` stay. With `(flags >> 6) & 1` all four go. Equal arms also keep a value alive past the block
  (`handleContact__13CollisionGrid...`: `GameObject`'s flag accessors).
- `a || b` before a call with `return` in between flags and labels: `if (a) return; if (b) return;` leaves no label, so the arguments
  still in `$a0`..`$a2` are not set again for the first call (`Collision_Separate`).
- Two copies of the same statements at the ends of both arms (`next(prev)->x = obj; ...`), cross-jumped into the second, share the link
  pointer with their arm; written once after the `if` they build it again (`resortObject__13CollisionBand...`).
- `lw $v0; j top; addu $s1, $s0` before a top-tested loop's label and again at its bottom: the fetch is written before the loop and as the
  body's last statement (`n = next(cur); while (1) { if (n == NULL) break; ...; cur = n; n = next(cur); }`, `findTouching__13CollisionBand...`).
- `(i * 24 + this) + 8` for `&bands[i]` in one call and `this + (i * 24 + 8)` in the next: the first call is an inlined wrapper method
  (`resort`, `updateObject__13CollisionGrid...`).
- A parameter pair swapped between two saved registers of a long function by one reference: `do { f(...); } while (0)` around the last call
  (`handleContact__13CollisionGrid...`).
- A cleared temporary copied out, its address kept for both `memset` and a later argument in the same slot (`addiu $s0, $sp, N; addu $a0, $s0`),
  and a sum computed after the `memset`: a block of its own for each vector (`Vec3f a; { Vec3f v; memset(&v, 0, 12); v.x = ...; a = v; } Vec3f b;
  {...}`), probably a macro. A constructor taking the values computes them before the `memset` (`SET_VEC3` in world_collision; closes
  the open entry on `liftToGround`, `followGround`).
- `$f4`/`$f6` swapped between the first two products of a dot product, the sum in a third register: the result is a variable of the whole function
  (`dist`, also set elsewhere), so the last `add.s` is not tied to the first product; and the loop depth weighs in (`floor(log2 N) * N / M`
  with N counted once per loop level), so the same code one level deeper takes the other order: an outer loop that only restarts an
  inner one is a single loop with the restart's statement written twice (`cullToPoint__7BspTree...`, `cullFrustum__7BspTree...`).
- Two variables with the same priority in the `-dl` dump take registers in the order of their declaration (`cullFrustumVis__7BspTree...`).
- `if (f(a) < x) { if (f(b) < x) { continue; } }` with inline calls branches; `&&` of them builds a flag (`cullFrustum__7BspTree...`).
- A saved register set and never read again, stack slots nothing uses and a reload register further on than needed: the original had a branch
  whose two arms were equal. The arms are merged after register allocation, and the jump goes with the whole chain that computed its
  condition (`Collision_PushApart`: `if (v->z < 0.0f) { X } else { X }` reproduces the saved register).
  Not every test goes whole: those with squared lengths or distances left code behind in all trials. A far reload register (`$f18`) counts the
  float temporaries of the test.
- The address-taken scalars get their slots after every aggregate of the function, so an aggregate above them means they are an array or a
  struct (`Collision_PushApart`, the two speeds).
- `addiu $v0, $sp, N`; `lwc1 4($v0)`, `lwc1 8($v0)` beside values still in registers, for the first of two vectors just computed and summed: a
  `Vec3f*` local set to it in that block (`Vec3f* part = &a; vec3_scaleTo(&a, ...); vec3_scaleTo(&b, ...); vec3_sum(&out, part, &b);`); set at
  the top of the function it is not the same (`update__16StrictPathMotionl`, `update__11ChaseMotionl`, three blends).
- A literal loaded after a call and before a branch, into a saved register though no call follows while it is in use: a local set before the call. The
  scheduler may move a register's load past a call if the register already crosses one (`f32 gravity = -16.0f;` at the top,
  `update__12HomingMotionl`).
- `mul.s $f6, $f6, $f26` with the literal first: cse puts a constant second, so it was not one at that point: a local set in an earlier block, which got no
  register and was rebuilt from its literal at its use (`f32 gravity = -16.0f; ... vel.z += gravity * t;`, `update__11ChaseMotionl`).
- `mov.s $f20, $f22` with `$f22` = 0.0 near the top, `$f22` later holding something else: the zero belongs to a variable initialised to 0.0 (`reach`), the
  literal zeros after it use its register, and a second variable set to 0.0 is the copy (`update__11ChaseMotionl`).
- `1.0 - w * w * w` with the 1.0 loaded again though `w` was set to 1.0 before, and `w` in one saved register throughout: one variable for every step
  (the weight, then the distance ratio, then the weight again) (`update__11ChaseMotionl`).
- `addiu $a1, $sp, N` built again at each of two `vec3_normalize(v, &n)` calls of one block: they are inside an inline helper that takes `&n`
  (`vec3_project(&part, v, normal, &n)`, `update__15AnimationMotionl`); written in place the address is kept in a saved register. The same
  for `&dir` in `update__12WanderMotionl`.
- A stack store that sinks below the load of a flags word (`lw $v0, 0x94($v0); ...; beqz $v0; swc1 $f2`): the flag is read through the
  bitfield accessor (`obj->keepsSoundVolume()`), not `(flags >> 9) & 1` (`update__13FallingMotionl`).
- Vector code written with helpers (`vec3_cross`, `vec3_scaleTo`, `vec3_add`, `vec3_sum`, `vec3_dot`) in the order of the ROM's loads gives the schedule
  at once; `if (probe.ground.z > pos.z)` loads the ground first (the nine motion classes).
- `$f0`/`$f2` swapped between a value used through a whole block and the short-lived loads beside it: their priorities are close, and
  the order of the statements (both diagonal terms of a matrix first, then the off-diagonal ones) sets the long one's life
  (`updateProjection__9N64Camera`).
- `neg.s $f0, $f4` into a fresh register, where `neg.s $f4, $f4` was possible: the negated value is used again after it in the
  source (`left = -hw; top = -h; right = hw; bottom = h;`), whatever the order of the stores in the ROM (`setup__9CameraRig`).
- A local object reached four ways in one loop nest: `addu $a0, $s6` for calls through a pointer local set once (`p->expectToken`), `addiu
  $a0, $sp, N` for calls on the object itself, `addiu $s1, $sp, N` set before an inner loop for an inline helper taking `&parser` there
  (its parameter is hoisted out of that loop only). Match each group before any register work (`Edb_Read`).
- A variable set from an inline helper's result prefers the register the helper's local got (`preferences:` in `-dg`), and the others
  then avoid it: `n = p->readInt();` in place instead of `n = readCount(&parser);` moved four saved registers (`Edb_Read`).
- The same saved register for a loop counter in all sections of a function, the other locals' registers varying: one counter declared at the
  top, the others in their blocks (`Edb_Read`).
- A 0.0 passed in an integer register from a reloaded member (`mfc1 $a2, $f4`), a later 0.0 stored as `sw $zero`: the argument is a local set to
  0.0 in the block before the `if` (`speed = 0.0f;`), where cse replaced it; the literal at both places shares a saved float (`reset__13DrivingMotion`).
- Stack slots of vectors tell inline functions from blocks: all locals of an inline function, nested ones included, are one slot of 16 bytes
  a vector; a block's own vectors are 12 each and split a freed run 16 at a time, so a run of n of them has room for fewer. Work the
  ROM's offsets through with both sizes before guessing at unused variables (`update__13DrivingMotionl`: `vec3_addScaled`'s product
  and `vec3_project`'s unit vector are inline locals, the route clamp's five are a macro's).
- A literal in a saved register that already holds a spilled variable (`lwc1 $f30, 0.99`): a local set to the constant, spilled and rebuilt at its use.
  Where it is set shows elsewhere: its insn exists during the first scheduling and is deleted later, so moving the
  declaration moved an unrelated reload 13 instructions (`f32 drag = 0.99f;` after `yaw *= steer;`, `update__13DrivingMotionl`).
- A member loaded again right after it was stored (`swc1 $f4, 0x1C($s3); lwc1 $f0, 0x1C($s3)`): the store is at the end of both arms of an `if`, with the
  whole sum written in each (`lean = target * k + lean * (1.0f - k);` twice), cross-jumped later; a `DEBUG_ASSERT` between does not
  do it (`update__13DrivingMotionl`).
- A spilled float computed in the spill register (`lwc1 $f30, a; mul.s $f30, $f30, $f0; swc1 $f30`) is set in two steps (`steer = x; steer *= y;`); in one
  step the sum is made in a scratch register (`update__13DrivingMotionl`).
- `$f0`-based sums moved into the variable at the end (`add.s $f0; mov.s $f4, $f0`): the value goes through an inline `absf`/`minf` (`top = absf(vec3_dot(a, b))`).
- `neg; add` with both operands read off `$sp` for `a + b * -1.0f`: written per component on the locals themselves (a macro); an inline helper reads
  `y` and `z` through a pointer (`VEC3_OFFSET`, `update__13DrivingMotionl`).
- `x = full; x = -(a) * full + full;` with a copy of the old value gives `add.s $x, $tmp, $x`; `x = -(a) * x + x` swaps the operands
  (`update__13DrivingMotionl`, `top`).
- A flag's zero set before three calls that come earlier in the source than the test (`addu $s1, $zero, $zero` ... `jal; jal; jal; jal isFast`): `r = !a() && !b;` after
  them; the scheduler moves the set of a register that crosses calls anyway (`update__13DrivingMotionl`, `crashes`).
- The `lui` of a global stays in a loop or leaves it by its life (`cc1pln64 -dL`: hoisted when (61 - 3 * already moved) * savings * life reaches the
  loop's insn count, equal ones added up). `gMusicPlayer->setVolume(g->x)` evaluates the argument between the global's `lui` and `lw` (life 4);
  through an inline getter (`music()->`) the life is 1 and it stays. A hoisted `lui` that gets no register comes back as `lui $a3` in front of each
  use: the draft's sign of a missing getter (`runFrame__11GameSession`).
- `a` read through an inline getter, one copy used by the call right after it and another later (`addiu $a1, $v0, 4; jal; addu $s0, $v0`): the branch behind
  it is `if (x) { A } else if (a->kind == 7) { B } else { A }` with A written twice (an inline helper), not `if (!x && a->kind == 7) { B } else { A }`: the
  label of the second form has two uses, so cse does not follow it. A's own registers move with it (`startLevel__11GameSession`).
- `sub->f = 1; g(); flag = 1;` against `flag = 1; ...; sub->f = 1;`: the first stores a copy of the flag's register (`li $s7, 1; addu $v0, $s7; sw $v0`), the second the
  register itself (`update__11GameSession`).
- A `Vec3f` copied twice before its use (`lw`/`sw` to one slot, then from it to the next): passed by value, as the first parameter, through two nested inlined
  functions (`transformPoint` calls `rotate`). With two words before it the block is 24 bytes and there is one copy, 8 bytes in (`showDebugBoxes__10GameObject`,
  `collideParts__11WorldObject...`).
- `Vec3f v = t; f(v, m, &t.x);` gives the copy of a struct argument that `f(t, ...)` does not make (`Obb_Intersect`).
- A copy kept between two float registers (`mov.s $f0, $f8`) right before a compare: the source is a local of its block, the copy a variable of the whole function
  that is used again later (`overlap = gap;`). cse keeps the copy only when the destination outlives the block and the source does not
  (`Obb_Intersect`, its six face tests).
- `if (a == p) return 0; if (b == q) return 0; if (p == q) return 0;` with `p`, `q` read through getters: the first tests use the getters' results, the last
  one the variables' copies; with `||` all use the first (`testCollision__10GameObject...`).
- The state classes' `enter`: the level's name goes through an inline helper (`getLevelName(level, out)`), which closes the open entry on the `char[8]` kept or
  recomputed (`enter__12PreGameState`, `enter__10PaperState`).
- Two saved registers swapped between `this` and a parameter in a function of plain calls: the parameter goes to one more call, a
  virtual one whose overrider ignores it. The copy to `$a1` is a no-op after allocation and disappears, its reference counts
  (`update__13SoundFrontEndl`, `gGameMusic->update(dt)`).
- Two values in each other's scratch registers (`$a0`/`$a1`) in a function that saves a parameter first (`addu $s2, $a1; andi $a1, $s2,
  0xFFFF`): the masked value is the parameter itself (`s32 full = code; code &= 0xFFFF;`), which prefers its own register
  (`onInput__16ControllerDevicelll`).
- A result built in `$a0` and copied to `$v0` in the delay slot of the jump to the epilogue (`sw $a0; j; addu $v0, $a0`) where the other arms build
  it in `$v0`: that arm leaves through a variable and a common `return value;` (local-alloc only prefers `$v0` for a direct copy), with a
  loop note between the store and the assignment (`readInt__13GolFileParser`).
- A local array's address kept in a saved register though it is a plain `$sp` offset (`addiu $s6, $sp, 0x768` ahead of the loop, after the one
  of an inlined helper's result): `strcpy(buf, readString(&file))` with the helper returning the parser's string. An inlined call among the
  arguments makes the others pseudos of their own, which cse shares and loop.c hoists; a helper that takes `buf` and copies inside
  substitutes the address (`Headline_LoadPage`).
- `x->colour = a == b ? 5 : 1;` loads the 1 before the branch or keeps the value in a register of its own, and moves every later register;
  `if (a == b) x->colour = 5; else x->colour = 1;` gives the ROM's `j` over `li 1` and one merged store (`render` of `UiOptionItem`,
  `UiCommandItem`, `UiCaption`).
- `text->font = 0;` at the end of both arms against once after the `if`: the same code (reorg copies it into the jump's delay slot), one reference
  less (`render__11UiModelItem`).
- A vtable after the literals of a function small enough for `-O3`'s tail: the function was in place, so it read its globals and fields through
  accessors (`render__13UiCommandItem`: 220 insns created against a limit of 216).
- A dead `lw` of a field between a failed call and the next `case` label: `s32 kind = list->kind; list->kind = kind;` (`pickNext__10HeadlineDbPcPl`).
- A large float function (`N64TiledSurface_DrawRegion`, 747 instructions, 522 off): floats both stored to the stack and kept in registers are the
  elements of rectangles (`f32 box[4]`), written and read there; the spill slots' order gave the variables declared at the top (`start`, `scaleX`,
  `scaleY`, `tileX1`). The last 224 were one thing: the same far register (`$f14`) for every x difference, `$f0` for every y one, is one `dx` and one
  `dy` for the whole function.
- A recursive function can be inlined one level into another, its inner call left as a `jal`: the same loop over a list in five
  functions, each calling the function that has it as its body, is `walk(first)` inlined (`hideScreenElements__9UiManager` is
  `hideChain(screen)`, `reshowScreen__9UiManager` `showChain(screen)`). Written out in each, `-O3` inlines the inner calls too.
- A vtable at the head of a TU's `.rodata`, before its first literal, belongs to the TU before it: the class declares an override that
  stands there ahead of the destructor (`_vt.11GameSession`, `runFrame`). The "NULL" after it is then the next TU's first literal; in one
  version a pad between them shows the cut.
- `return a || b;` that stays two branches with `li $v0, 1` in both delay slots and `addu $v0, $zero` behind (no `sltu`): early returns of
  1 in an inline helper whose return type is narrower than a word (`u8`); jump.c makes no store-flag of a `QImode` value
  (`GameSession_IsAOrStartHeld`).
- `addiu $a1, A; addiu $a2, B; j` / `addiu $a1, A; addiu $a2, C; jal` with the object still in `$a0` from its constructor: the whole call is in both
  arms (`if (x) f("UI", "A.LDB"); else f("UI", "A.LDF");`); `f("UI", x ? ... : ...)` reloads the object (the game states' `enter`, `create__11GameSessionPCcl`).
- Literals in one order and `switch` bodies in another, two labels on one body: each label has its own copy, the ROM keeps the place of the last and the
  literal of the first (`enter__13FrontEndState`, cases 3 and 2).
- Pseudo-registers of several variables shifted together: one variable for all the uses of a thing (`index`, `info`), even where the value dies at
  once and combine folds it away, and the common end of two arms written out in both. Compute from the `-dl` dump which variable needs how many more
  references before trying wordings (`showLevelSelect__9UiManager`: 59 wrong registers, three changes).
- `f();` at the end of both arms of an `if`, or once after it: the same code, but the copy in the `else` arm lengthens the life of what is used after the `if`
  (`buildElements__9UiManagerP12ObjectRecordl`).
- A string table's names (`"LV1"`, `"SBTY"`) ahead of all of a TU's literals, and functions that use them: the `.data` tables are defined at the top in C.
  Once they are, the functions take plain literals (`ui_manager`).
- The same registers for the loop variables of two different loop nests (`$a0`, `$a1`: bytes of the 4-bit loop, pixels of the other;
  `$t3`: the row) are variables of the whole function (`blitRaw__10GolSurface...`).
- Products that fall one register short of the ROM's (`$a2`, `$a1`, `$t0` for `$a3`, `$a2`, `$a1`): all prefer `LO`, the first allocated gets it
  and is moved by reload to the next free register. Two with the same references and life are taken in the order of their pseudos: the one
  that gets `LO` is a local declared before the others are computed (`dstRow`, `blitRaw__10GolSurface...`).
- A row counter allocated before the row's end pointer (`$a0` against `$a2`) although the end lives only 7 instructions: the loops carry no
  loop notes, as `goto` loops (`fill__10GolSurfaceUl`; `-dl` without loop weight: 16 references over 81 against 3 over 7).
- `u8 mid = fill >> 8;` against `u32`: the narrow set is scheduled before the counter's zero (`fill__10GolSurfaceUl`).
- `srlv $v0, $v1, $t0` with `$t0` = 1: a constant shift whose 1 cse took from a variable set to 1 just before (`s32 n = 1; src = buf + (width >> 1)
  - 1;`); no variable shift in the source (`scaleRow__10GolImgFilePUclll`).
- Pointers one step behind at a loop's top (`addiu $a1, -1` before it; `addiu $a1, 2; lbu -1($a1); lbu 0($a1)`, the counter stepped there too): the
  steps stand first in the body and the uses read backwards (`src += 2; a = src[-2]; b = src[-1]; ...; dst[-1] = x;`,
  `downsampleRows8__10GolImgFilePUcN21`).
- Case bodies whose `return 1` and `return 0` the ROM reaches through the shared ones at the end (`beq $a0, $v1, end; addiu $v0, $zero, 1; j end; addu $v0,
  $zero, $zero`): nested `if`s with one `return 1;` and a single `return 0;` after them; an `else`, or `return 0;` first, folds into a set
  (`testCondition__12HeadlineListUc`, cases 2 and 11).
- `difficultyOf(s) == 1 || difficultyOf(s) == 2` (an inline getter called twice) is the ROM's chain of two compares building a flag in a far
  register; with a local, a helper for the whole test, or the field itself other registers or a range test (same function, case 10).
- A 1 kept in a saved register for one store in a loop's `if` while the same store outside the loop loads it anew: an inline setter's argument
  (`entries[i].setUsed(1)`, `pick__12HeadlineListl`). A test of a parameter set before the loop after the counter's zero (`addu $s0, $zero; addiu; sltiu
  $s5`) stands in the loop in the source (`if (kind == 0x105 || kind == 0x106)`).
- An outer loop counting 2, 1, 0, -1 beside a pointer that goes up (`addiu $a1, $zero, 2; addiu $a3, $zero, -1; ...; bne $a1, $a3`)
  is the compiler's construction of a member array: the element has a constructor of its own (its body the inner loop), the stores
  before it are member initialisers (`__10ObjectDesc`, `ObjectDesc_Names`).
- `names[i].isEmpty()` through an inline method keeps the loop top-tested, the element's address summed for the test and stepped
  apart for the body (`setName__10ObjectDescPCc`).
- `j <own function>` at the end, with no frame: a loop whose body calls an inline function, tested at the top, whose label is the function's
  first instruction (`while (*src != '\0') { *dst++ = to_lower(*src++); }`, `Str_CopyLower`; not a tail call, and closes the open entry).
  The compiler does turn `return f(...)` into a jump in a function with a result, but `$v0` is then live at the end.
- An empty function with a frame (`addiu $sp, -0x18; jr; addiu $sp, 0x18`): calls in an `if (0)`, deleted after their argument area was
  counted; the epilogue's slot is filled only when the deleted code used a parameter (`func_800F4D48`).
- A jump table's address loaded at its `switch` (`lui $v0; addiu $v0; sll $v1; addu $v1, $v1, $v0`) where the draft has it rebuilt in a
  far register: loop.c did not hoist it in the ROM, because the loop had more instructions then (dump `-dL`: hoisted while (61 - 3 * already moved) *
  savings * life reaches the loop's count). The missing ones were cases written out with the same body, merged later
  (`load__19GolMaterialDatabase...`, five `Opacity` cases; 328 insns against the 349 needed).
- The equal arms again: a loop that had more instructions at loop.c's time than anything in the ROM explains (a constant left in place that the draft
  hoists) holds an `if` whose arms were merged: `if (str[0] != '\0') f(str); else f(str);` (`SfxRegistry_ReadSpb`, 51 for the 50 to 52 needed).
- A pointer to a local parser in a saved register, set anew for each run of calls (`addiu $s0, $sp, 0x10` after a loop, then `addu $a0, $s0` for every call), while
  the calls in the token loops build `addiu $a0, $sp, 0x10`: `GolFileParser* p = &parser;` in a block of its own around each run, the object itself
  in the loops (`Udb_Read`, `Ocb_Read`).
- Small constants rebuilt in a far register at each store (`addiu $a3, $zero, 3; sw $a3`), or kept in saved ones (8, 9, 10): an inline setter's
  argument, hoisted out of the loop (`setKey(entry, 3)`, `Headline_LoadLists`; `setMode(route, 1)`, `Udb_Read`).
- Duplicate labels with the same body (`case A: case B: f(); break;`) written out twice raise the loop's count past the limit at which loop.c
  hoists the exit test's constant (`Ocb_Read`: 547 against 549).
- `sw $v0, 0($s0)` ahead of the `switch` arithmetic on the same value: a loop note stands between them, the store is inside a statement macro (`Headline_LoadLists`).
- `if (c) t = 0.0f; else { t = 1.0f; ... }` puts the zero in front of the branch (jump.c takes a lone assignment opening the `else` for a conditional
  one); the ROM's `j` over the `else` had another statement first (`f32 term = k; t = 1.0f; t += term;`, `followTarget__12CameraDriverl`).
- A sum of three float products whose registers fit no wording at once: `vx = a * r;` as one expression and every later step a statement of its own
  (`vx += fx; vx += sx; vx *= fdt;`); steps for the first product too swap two components (`updateCamera__10FreeCamerall`).
- The same float literal twice in the pool needs no inlined helper: `atanf` and `followTarget__12CameraDriverl` repeat 1.0 and 1/3 written twice in one
  function. What fitted the registers of `atanf` was one `p` for both series, every other term a local of its block, the sum in steps.
- `bc1f end; li $v0, 1; j end; li $v0, 0` in one arm against `bc1t`/`bc1fl` in its mirror: the first is `if (!a && !b && !c) return 1; return 0;`,
  the second `if (a || b || c) return 0; return 1;` (`tri_contains_point`).
- A pointer spilled before a loop, its physical address computed and spilled again in front of it after the loop's hoisted constants (`lw $t7,
  0x64($sp); lui 0x8000; addu; sw 0x70($sp)`): the conversion stands in the loop (`gSPVertex(gfx++, OS_K0_TO_PHYSICAL(verts), 32, 0); verts += 32;`) and
  loop.c steps the converted address (`drawQuad__12N64Billboard...`).
- Two zeros (`v`, `s`) declared after a call's statement and not before it free the order of that call's `this` against the macro before it
  (`drawQuad__12N64Billboard...`): registers right and two pairs of instructions swapped, move the neighbouring initialisers first.
- Degrees to radians as a double: the game's constant is `0.017453292519944444` (3.14159265359 / 180), two bits off `0.017453292519943295`
  (`update__11ModelEffectl`); only the `.rodata` shows it.
- All of a long function's saved registers one off (`this` in `$s1`, not `$s0`): a short-lived address (`&up`, stored to through it and passed on)
  comes first in the allocator, because an inline helper takes it (`vec3_set(&up, 0.0f, 0.0f, 1.0f)`); the parameter last in priority then takes
  `$s0` as well (`load__8TrackObjP10ObjectDesclll`).
- `bnez $v0; addiu $a0, $sp, N` (the fall-through's instruction in the delay slot, not the target's): the test is an inline
  function (`isEmptyName(name)`), or reads through a pointer local (`load__8TrackObjP10ObjectDesclll`).
- `model->getScale()` from the class's header against `model->scale`: the same load, other float registers in a `scale * scale` product
  (`getExtents__8TrackObjP5Vec3f`). Look in the class's header for an inline getter before inventing one.
- `birthing_insn_p` (first scheduling): an instruction that sets a register with one set and kills none is placed as late as possible. Sets that
  combine removes don't count. To move such an instruction up: a second surviving set, or a loop note (`DEBUG_ASSERT`) that ends the stretch the
  scheduler sees (`findNearestMarker` in `updateMarkerKeys__8RouteMap`: the note stands right before the store).
- `#pragma interface` that only kept a vtable out can go once the class has its names: 9 of 17 TUs matched whole at once, the other 8 were `-O3`
  files in ROM order (`tools/tu_check.py -O3` gives the ROM's size with the small functions misplaced: the sign).
- One large function of an `-O3` TU has a place of its own among the tail's functions in the source: a string literal of a tail function before or after its
  strings, a callee it calls (`jal`: defined after it) or inlines (defined before it) decide it (`read__21GolModelMaterialTable...`, 1 place of 10).
- Two vtables in one `.rodata`, the second class's strings between them at a 16-aligned address: two objects (`cinema_image`).
- A long run of strings no code refers to is an unused inline function's literals, not padding (padding is under 16 bytes): `object_desc`.
- The whole game's C++ is `-O3` (pass 19): all 337 files match. Nothing in the ROM needs `-O2`; 27 files give the same code at
  both. A file that seems to need `-O2` has one of these:
  - helper copies: a `static inline` twin of a method is the method itself, inlined where it is defined first and called where it is defined later
    (`object_name_table`, `cinema_scene`, `nnsched`);
  - two objects without a pad between them: at a 16-aligned address, large functions again behind a tail, or calls to a small function that stands
    earlier in the source (`sfx_bank`, `frustum`, `object_behavior`, `boot_ctors`);
  - a function a few instructions on the wrong side of the limit (below).
- The size limit, exactly (`integrate.c`; L = 8 * (8 + parameters), `this` included): in place when the highest uid is over 3 * L, or when it is over L and
  there are L or more instructions behind the parameters'. 87 of 88 is deferred, 88 is not (`addName__13LongNameTablePCcPv`).
- What moves the count without moving the code. Up: a getter 1 to 3, a setter about 4 uids and often no instruction, `else` after a `return` 1.
  Down: `while (c)` against `while (1) { if (!c) break; ...` 3, a block's own variable instead of one at the top 1, a result through a local
  (`slot = value % n; return slot;`) against `return value % n;` 1, `delete[] p` without `if (p != NULL)` 2 to 6 (it tests by itself).
- Dead code counts: the size is taken before jump.c. A few instructions in place among large functions, with an unused local on the stack or a
  literal nobody reads, had an early `return` in front of the old body (`touchPak__11PakSaveMenu`).
- Accessors at the end of an object that no code calls are the header's inline ones: write the callers with them. `for (n = list; n != NULL; n = n->getNext())`
  is rotated, the same as a `while` with `n = n->getNext();` last in the body is not (`restore__15GolRenderDevice`).
- `pak->getState() == 0x13 || pak->getState() == 1` gives the two compares and the flag by itself; on the field it took a `changed` local
  (`rereadPakStatus__11PakSaveMenu`).
- A large function in the middle of the tail is declared `inline` (`resolveHit__17GolBoundingVolume`).
- Saved registers swapped and nothing else: work out the priorities from `cc1pln64 -dl` (`floor(log2 refs) * refs / life`; a reference counts once per
  loop level, `do { } while (0)` included; the life of a register with a constant or a parameter's value counts double) and look for a
  nesting that gives the ROM's order. One more level around the loop's body and the same around the block before it fits `showCodes__10CheatCodes`.
- A constant set before a block copy and stored after the next load: an inline helper takes it as an argument ahead of the pointer
  (`findNearestMarker(map, -1, &pos)`); as a local of the helper it is set after the pointer (`updateMarkerKeys__8RouteMap`).
