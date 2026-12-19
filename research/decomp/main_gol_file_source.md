# src/main/gol_file_source — GolFileSource and GolDirEntry, the "LJAM" archive reader

## Summary
- Purpose: `GolFileSource` (Lego Racers name, tentative) reads a JAM archive (magic "LJAM")
  through a `GolStream`; `GolDirEntry` is a directory node loaded lazily (file entries: 12-byte
  name, offset, size; sub-folders: name, offset). `findFile`/`locate` walk a '\\' path with the
  name buffer `gJamNameBuffer`; `readLine` reads a text line in 0x40-byte chunks.
- Strings: "Error reading JAM file." (`D_80004870`, through `.data` `gJamReadErrorMessage`), ""
  (`D_80004888`, assert), "LJAM".
- Data owned: `.rodata` the two strings above, "LJAM", `_vt.13GolFileSource`; `.data`
  `gJamReadErrorMessage` (pointer to the message), `gGolDirEntryHeapId` (directory heap id); `.bss` `gJamNameBuffer`
  (name buffer), `gJamLineBuffer` (read buffer).
- Types: `GolFileSource`, `GolDirEntry` in `include/types/gol_file_source.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `readLine__13GolFileSourcelPUcUlUlPUl` | read a line | `GolStream::read` | matching | |
| `load__11GolDirEntryP9GolStream` | load a directory node | | matching | |
| `findFile__11GolDirEntryPCcP9GolStream`, `findFolder__…`, `reset__11GolDirEntry`, `__11GolDirEntry` | | | matching | |
| `GolDirEntry_SetHeapId` | set the directory heap id `gGolDirEntryHeapId` | | matching | |
| `resetRoot__13GolFileSource` | resets the root directory | `GolApp` | matching | |
| `read__13GolFileSourcelPvlPl` … `open__13GolFileSourceP9GolStream` | | | matching | |
| `_._13GolFileSource`, `__13GolFileSource`, `getCurFile`, `getIO`, `hasIO` | | | matching | |

## Notes
- The string "Error reading JAM file." was split by the old cut (`gol_stream` up to 0x80004880,
  this TU from mid-string); its user `gJamReadErrorMessage` is the first label of this TU's `.data`, so
  the string is this TU's first `.rodata` (as in paperboy-n64). Atlas: `D_80004870` and
  `gJamReadErrorMessage` moved here, the object-start row `D_80004880` deleted.
- Built `-O3`, whole: `readLine` and `load` in place, the rest is the tail in reverse source order. `GolDirEntry` has a
  constructor (was `init`): `new GolDirEntry[n]` inlines it in `load`, the constructor of `GolFileSource` calls it.
- `gJamLineBuffer` is 0x40 bytes by its place in `.bss`; the code reads at most 0x14 into it.
