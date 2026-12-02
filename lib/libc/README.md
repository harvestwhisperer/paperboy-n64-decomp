# libc: the developer's C runtime

One object at the start of main `.text` (0x6BD0–0x7654, both versions): `qsort`, `strtok`,
`memcmp`, `memset`, `strcmp`, `strcpy`, `rand`, `srand`, `atoi`, `atof`, `strcat`, `stricmp`,
`strncat`, `strncmp`, `strncpy`, `strnicmp`, `strrchr`, `strstr`, `strupr`, `tolower`, `toupper`,
then `qsort.c`'s helpers `shortsort` and `swap`, and an unreferenced `jr $ra` stub.

It is C compiled by the game's compiler (`cc1n64 -O2`: paperboy-n64's drafts of 12 of them match
exactly), and its shape is Microsoft's C runtime: `rand` is MSVC's LCG (`* 0x343FD + 0x269EC3`,
`>> 16 & 0x7FFF`), `qsort` uses `shortsort`/`swap`, and `stricmp`/`strnicmp`/`strupr` are MSVC
names. Names are from paperboy-n64 and the functions' behaviour: status `tentative`.

Built as `src/libc.c`, a C file of `INCLUDE_ASM` stubs (`tools/gen_c.py`) until the functions are
written as C (phase 7).
