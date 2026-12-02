# libc: the developer's C runtime

One object at the start of main `.text` (0x6BD0–0x7654, both versions): `qsort`, `strtok`,
`memcmp`, `memset`, `strcmp`, `strcpy`, `rand`, `srand`, `atoi`, `atof`, `strcat`, `stricmp`,
`strncat`, `strncmp`, `strncpy`, `strnicmp`, `strrchr`, `strstr`, `strupr`, `tolower`, `toupper`,
then `qsort.c`'s helpers `shortsort` and `swap`, and an unreferenced `jr $ra` stub.

It is C compiled by the game's compiler (`cc1n64 -O2`: paperboy-n64's drafts of 12 of them match
exactly), and its shape is Microsoft's C runtime: `rand` is MSVC's LCG (`* 0x343FD + 0x269EC3`,
`>> 16 & 0x7FFF`), `qsort` uses `shortsort`/`swap`, and `stricmp`/`strnicmp`/`strupr` are MSVC
names. Names are from paperboy-n64 and the functions' behaviour: status `tentative`.

Built from source, `src/libc.c` (C, `cc1n64 -O2`), every section from the object
(`tools/lib_syms.py`): all 24 functions match. paperboy-n64 had 12 of them; `qsort`, `strtok`,
`stricmp` and `strstr` are Microsoft's CRT source almost verbatim; `strcmp`, `strncat`,
`strncpy`, `strnicmp`, `strrchr`, `atoi` and `atof` were written from the asm (`strncpy` writes
one terminator, not MSVC's padding; `atof` handles only `-`, digits and one `.`). `func_80006A4C`
is an empty function.

Data: `D_80064360` (.data, the 256-entry character class table, also read by `GolStream`),
`D_80064460` (.data, `rand`'s state, 1), `D_80078EE0` (.bss, `strtok`'s position), and
`D_80000460` (.rodata, 16 unreferenced bytes kept as `INCLUDE_RODATA`) before `atof`'s double
literals. `libc.h` declares the SDK prototypes plus `shortsort`, `swap` and the three globals.
