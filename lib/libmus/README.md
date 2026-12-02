# libmus (Software Creations Music Library), n_audio build

Software Creations' N64 music library. The ROM's seven objects are the 3.14 source
with the three dated changes 98.12.15, 99.01.12 and 99.01.29 reverted, built with **`SUPPORT_NAUDIO`**
(libmus driving the `n_audio` synthesizer instead of libultra's), compiled with this game's
compiler (SN 2.8.1 `cc1n64 -O2 -G0`, `-Iultralib/include/PR`): all 135 functions match the ROM
word for word (`tools/lib_locate.py`), with no `_OLD_AUDIO_LIBRARY` (libultra 2.0J).

Objects, in link order: `player` (0x51160 `us`), `player_fx`, `aud_dma`, `aud_sched`,
`aud_thread`, `aud_samples`, `lib_memory` (ends 0x558D0, where libultra starts). `player.c`
`#include`s `player_commands.c`, `player_api.c` and `player_fifo.c`.

Unmodified 3.14 differs in `__MusIntGetNewNote`, `__MusIntProcessEnvelope`
and `__MusIntDmaSample`, so the game has the older code.

The source is not vendored yet (phase 6): copy the source, build with `-DSUPPORT_NAUDIO`.
