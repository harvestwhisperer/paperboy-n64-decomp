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
decompressor `func_80046AE0`, `HeapPool::alloc`/`free` at 0x8004ABD0/0x8004AD70) and five
written from the asm here (float leaves in main, seg2 and seg3; seg2's seg3 loader). Re-run with:

```
tools/compare_func.py -t <tc> [--opt="-O2"] [--as asn64|modern] research/compiler/probes.cpp \
    func_800220D0 func_80022168 func_80046AE0 alloc__13ProbeHeapPoollUl:alloc__8HeapPoollUl \
    free__13ProbeHeapPooll:free__8HeapPooll func_800D3138 func_800C0444 func_80134BC0
```

| Toolchain | probes (8) |
|---|---|
| SN 2.8.1 Build 4.0.0010 `cc1pln64` + modern-asn64 | **8** |
| SN 2.8.1 Build 4.0.0010 `cc1pln64` + real ASN64 2.78 | 8 |
| SN 2.7.2 Build 0001 `cc1pln64` + modern-asn64 | 1 (`func_80134BC0`, nine float copies) |
| KMC GCC 2.7.2 `cc1plus` + KMC as | 1 |

2.7.2 leaves the `jr $ra` slot empty and schedules differently. Flags with 2.8.1: `-O2`, `-O3`,
`-O2 -g` and `-O2 -fno-builtin` all give 8/8, `-O1` 1/8. The build uses `-O2`; `-O3` would only
differ by inlining (watch for small `static` functions missing from the ROM). `pal`: the same
probes at their `pal` addresses match (6 directly; `func_80046AE0` and `HeapPool::alloc` differ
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
  `{delta, index; function}` entry per virtual in declaration order (`tu_D260`: twelve empty
  virtuals, laid out in reverse ROM order). It is emitted with the class's first non-inline
  virtual. A class whose virtuals are all inline or defined elsewhere gets a local copy of its
  vtable, plus local copies of its inline virtuals (an implicit destructor), in each TU that
  constructs one (confirmed in `tu_D2C0`: `D_80000AE0` and `func_8000CB14` are the compiler's
  `_vt.12Unk_80000AE0` and `_._12Unk_80000AE0`; the "inline tail" copies in many TUs).
- `#pragma interface` / `#pragma implementation "foo.h"` decide which TU owns a header's vtables
  and inline bodies (paperboy-n64 uses them for three headers). They are scoped by the line
  markers, so C++ is preprocessed without `-P` (with it, the pragma covers every class after it).
- Emission order ([paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64)'s probes, its `.claude/skills/n64-cpp-emission`):
  ordinary definitions first, in source order; `inline` and in-class bodies are deferred and
  emitted after the vtables in reverse order; vtables in reverse class-declaration order; a
  polymorphic class's inline members are all emitted where its vtable is.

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
  `spring = -(...)`, `damper = -(...)`, added afterwards (`func_800D3138`).
- A float literal (`0.001f`) is loaded `lui $at; lwc1 %lo($at)` from a pooled `.rodata` word
  (`func_800D3138`: `D_800B5228` is that literal, not a variable).
- A `void` function whose last store is `= 1` keeps the 1 in `$v0`; giving it a return value of
  1 adds a copy (`func_800C0444`).
