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

Phase 6 links the members from the archive (an `ultralib` segment type and the rest of
`tools/ultralib.py`, which still assumes a text-first layout).
