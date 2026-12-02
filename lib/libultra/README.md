# libultra 2.0J `libgultra_rom`

The GCC-built release (`_FINALROM`) libultra of SDK 2.0J, from the ultralib submodule
(`decompals/ultralib`, built by `tools/setup/setup_ultralib.sh` into
`ultralib/build/J/libgultra_rom/libgultra_rom.a`).

Evidence (`research/libs/README.md`): of the prebuilt ultralib archives, 2.0J `libgultra_rom` has the
most members whose `.text` occurs in the ROM (119 objects of 0x20 bytes or more; 2.0K/L 110, 2.0I
78-85, IDO builds 6-8). Nine objects match J but not K (`exceptasm`, `initialize`, `settimer`,
`timerintr`, `xprintf`, ...) and five match `libgultra_rom` but not `libgultra` (`exceptasm`,
`initialize`, `pimgr`, `sched`, `timerintr`).

`tools/ultralib.py scan` places 130 objects in `us` and 132 in `pal` (PAL adds `visetyscale`
and `afterprenmi`) in one run of main `.text`, 0x558D0–0x63EA0 (`us`), with one 0x60-byte
zero gap (`pad/main_80062E00`). Function names (status `lib`) come from the members' global
symbols; weak aliases (`sinf`, `fsin`) are left out.

The build links the members from the archive: each is an `ultralib` segment
(`tools/splat_ext/ultralib.py`), extracted by `tools/lib_member.py`; data-only members
(`libm_vals`, `vitbl`, `vimodentsclan1`, `vimodepallan1`, `vimodempallan1`) are zero-length
segments at their place in link order. `tools/lib_syms.py` places every member's `.rodata`,
`.data` and `.bss` from the ROM's relocations, names the atlas rows from the members' symbols
(statics such as `pimgr`'s `piThreadStack`, commons, `__osIntTable`), and checks every member's
`.text` and data bytes.

Commons: the SN linker put each common right after the `.bss` statics of the first linked object
that declares it, in declaration order and alignment; `__osThreadSave`, declared only by the
unlinked `kdebugserver.o`, went with `exceptasm`, which uses it; `__osEepromTimer`, which nothing
linked uses, got no space. Each owner's commons are a `.bss` piece `lib/libultra/commons/<object>`
(asm), whose labels define them at their ROM addresses, so the members' `COMMON` symbols resolve
to them. A pointer in `.data` to a common was relocated to the common's address **plus its
alignment** (an SN linker bug): `pimgr`'s `__osCurrentHandle` holds `&__Dom1SpeedParam + 8`, while
`osInitialize` stores to `__Dom1SpeedParam` itself; `timerintr`'s `__osTimerList` likewise.
`tools/lib_member.py` adds the alignment to those relocations' addends, so GNU ld reproduces it.
