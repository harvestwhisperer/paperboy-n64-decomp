# src/main/tu_455F0 — GolFileSource and GolDirEntry, the "LJAM" archive reader

## Summary
- Purpose: `GolFileSource` (Lego Racers name, tentative) reads a JAM archive (magic "LJAM")
  through a `GolStream`; `GolDirEntry` is a directory node loaded lazily (file entries: 12-byte
  name, offset, size; sub-folders: name, offset). `findFile`/`locate` walk a '\\' path with the
  name buffer `D_800AE770`; `readLine` reads a text line in 0x40-byte chunks.
- Strings: "Error reading JAM file." (`D_80004870`, through `.data` `D_80076620`), ""
  (`D_80004888`, assert), "LJAM".
- Data owned: `.rodata` the two strings above, "LJAM", `_vt.13GolFileSource`; `.data`
  `D_80076620` (pointer to the message), `D_80076624` (directory heap id); `.bss` `D_800AE770`
  (name buffer), `D_800AE780` (read buffer).
- Types: `GolFileSource`, `GolDirEntry` in `include/types/gol_file_source.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `readLine__13GolFileSourcelPUcUlUlPUl` | read a line | `GolStream::read` | matching | |
| `load__11GolDirEntryP9GolStream` | load a directory node | | NON_MATCHING tier 2: `this` in $s2 not $s3, 15 instructions longer | |
| `findFile__11GolDirEntryPCcP9GolStream`, `findFolder__…`, `reset__11GolDirEntry`, `init__11GolDirEntry` | | | matching | |
| `func_8004527C` | set the directory heap id `D_80076624` | | matching | |
| `func_80045288` | resets the root directory | `GolApp` | matching | |
| `read__13GolFileSourcelPvlPl` … `open__13GolFileSourceP9GolStream` | | | matching | |
| `_._13GolFileSource`, `__13GolFileSource`, `getCurFile`, `getIO`, `hasIO` | | | matching | |

## Notes
- The string "Error reading JAM file." was split by the old cut (`tu_43DD0` up to 0x80004880,
  this TU from mid-string); its user `D_80076620` is the first label of this TU's `.data`, so
  the string is this TU's first `.rodata` (as in paperboy-n64). Atlas: `D_80004870` and
  `D_80076620` moved here, the object-start row `D_80004880` deleted.
- While `load` is asm, `.data`/`.bss` stay asm and `D_80004870`/`D_80004888` stay
  `INCLUDE_RODATA`.
