# Changes to the game (branch `dev-qol`)

Every change here makes the game differ from retail. Fixes that keep the ROM matching belong on
`master`.

| Change | Where | Effect |
|---|---|---|
| Expansion Pak | `mainproc` (`src/main/boot.cpp`): the heap ends at `osMemSize`, not at 4 MiB | With the Pak the game heap is 4 MiB larger; every other heap keeps its size. Without it nothing changes |
| Thread stacks | `MusAudioDriver::init` (`mus_audio_driver.cpp`), `N64RenderContext` (`n64_render_context.cpp`) | The audio and pre-NMI threads were given the start of their stack as its top, so they wrote over the variables before it (their own `OSThread` and message buffers). They get the end |

## RAM budget

Without the Pak the limit of `docs/shiftable.md` still holds: once code and data have grown by more
than about 36 KB, the game may run out of memory. A change that needs more must say so here, because it makes
the Pak a requirement.

Tested in `us` with code and data 96 KB larger (`make SHIFTABLE=pad SHIFT_PAD=0x2000`): with the Pak the
boot test plays through; without it the game stops after the logos.
