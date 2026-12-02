# libc: the developer's C runtime

One object at the start of main `.text` (0x6BD0–0x7654, both versions): `qsort`, `strtok`,
`memcmp`, `memset`, `strcmp`, `strcpy`, `rand`, `srand`, `atoi`, `atof`, `strcat`, `stricmp`,
`strncat`, `strncmp`, `strncpy`, `strnicmp`, `strrchr`, `strstr`, `strupr`, `tolower`, `toupper`,
then `qsort.c`'s helpers `shortsort` and `swap`, and an unreferenced `jr $ra` stub.

It is C compiled by the game's compiler (`cc1n64 -O2`: paperboy-n64's drafts of 12 of them match
exactly), and its shape is Microsoft's C runtime: `rand` is MSVC's LCG (`* 0x343FD + 0x269EC3`,
`>> 16 & 0x7FFF`), `qsort` uses `shortsort`/`swap`, and `stricmp`/`strnicmp`/`strupr` are MSVC
names. Names are from paperboy-n64 and the functions' behaviour: status `tentative`.

Built as `src/libc.c`: `memcmp`, `memset`, `strcpy`, `rand`, `srand`, `strcat`, `strncmp`,
`strupr`, `tolower`, `toupper`, `shortsort` and `swap` are C (paperboy-n64's, matching); the other
twelve are still `INCLUDE_ASM`. Its data: `D_80064360` (a ctype class table), `D_800643D0`,
`D_80064460` (`rand`'s state); `.rodata` `D_80000460`-`D_80000498` (used by the asm functions).
`libc.h` declares the SDK prototypes plus `shortsort`, `swap` and `D_80064460`.
