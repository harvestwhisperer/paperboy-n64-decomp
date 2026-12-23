# Changes to the game (branch `dev-qol`)

Every change here makes the game differ from retail. Fixes that keep the ROM matching belong on
`master`.

| Change | Where | Effect |
|---|---|---|
| Expansion Pak | `mainproc` (`src/main/boot.cpp`): the heap ends at `osMemSize`, not at 4 MiB | With the Pak the game heap is 4 MiB larger; every other heap keeps its size. Without it nothing changes |
| Thread stacks | `MusAudioDriver::init` (`mus_audio_driver.cpp`), `N64RenderContext` (`n64_render_context.cpp`) | The audio and pre-NMI threads were given the start of their stack as its top, so they wrote over the variables before it (their own `OSThread` and message buffers). They get the end |
| Modern GCC build | Makefile, `tools/`, and the code listed below | `make MODERN_GCC=1`; see below |

## Modern GCC build

`make MODERN_GCC=1` builds everything with a current GCC, into `build/<ver>-modern/shift/`. The
Makefile's comments give the reason for each flag, `tools/setup/setup_ultralib.sh modern` builds the
libultra archive, and `tools/shift_ld.py --build` links the constructor lists from the objects'
`.init_array`. Tested with GCC 14.2 in mupen64plus with the boot script, not on a console.

`shift-check` takes the variable too. `boot-test` plays its script to the end but reports
differences: it compares screenshots taken at fixed moments, and this build's frame timing is not
the SN compiler's. Compare the rows of `build/<ver>-modern/emu/sheet.png` by eye.

**Class layout differs.** The SN compiler puts a class's vtable pointer after the data of the class
that introduces it; a current one puts it at offset 0. The offsets in the headers' comments are the SN
ones. So code must not take the address of an object with virtuals for that of its first member, or
clear or copy its first bytes. Corrected for both compilers:

- `GolModelEntity::overrideModels` held `GolModelMaterialTable`s typed as the `GolModelBase` that
  starts with one; it is typed as what it holds, as are the draw functions' `override` arguments.
- `InputRouter::processEvents` took a device's handler (an `InputHandler`'s `queue`) for the
  `InputHandler`; it compares the queue's address.
- `InputDevice::init` cleared its first 16 bytes; it clears `listeners`.
- `SfxVoice` read the player's position, and `RomFile::getRomAddress` an archive's stream, from the
  start of the object; they name the member.

Also corrected: the player's control maps were read as three pairs from the address of
`gButtonLayout`, of which only the first (with `gStickLayout` after it) exists; the other two are now
`NULL`. Functions that other files call are no longer `inline` (`pak_file_system`, the vertex
arrays' constructors). `CXX_LABEL` (`macros.h`) gives an asm label in each compiler's mangling, and
`ALIGNED(n)` marks buffers the RSP uses and byte-array thread stacks.

## RAM budget

Without the Pak the limit of `docs/shiftable.md` still holds: once code and data have grown by more
than about 36 KB, the game may run out of memory. A change that needs more must say so here, because it makes
the Pak a requirement.

Tested in `us` with code and data 96 KB larger (`make SHIFTABLE=pad SHIFT_PAD=0x2000`): with the Pak the
boot test plays through; without it the game stops after the logos.
