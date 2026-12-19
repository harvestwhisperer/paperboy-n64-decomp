# src/main/gol_stream — GolStream, the buffered file stream

## Summary
- Purpose: `GolStream` (Lego Racers name, tentative), the abstract buffered stream: open by
  name (archives first through `GolFileSource`, then up to four search paths, else the raw
  open of the subclass), random reads (`readAt`, chunked by 0x1000), line reads, buffered
  writes, flush. Static state: the archive list, search paths, the current directory and the
  path buffer that `buildPath` fills (upper-cased, '\\' separators, "X:" or "\\\\" absolute).
- Strings: the 18 I/O error messages ("Not a error" … "Invalid character encoutered", the
  typo is the game's), "" (assert), "\\".
- Data owned: `.rodata` the error strings (0x80004690–0x800047EF: their only users are this TU's
  error table, so the TU's `.rodata` starts there, not at `D_800047F0`), "", "\\",
  `_vt.9GolStream`; `.data` `gGolStreamErrorMessages` (error table, 18 strings and 8 NULLs), archive array
  and count, search path count, `gGolStreamCurrentDir` (current directory, 0x100), `gGolStreamHeapId` (heap
  id, -1), `gGolStreamPath` (path buffer, 0x100), `gGolStreamSearchPaths` (search paths), padding
  (`pad/main_80076618`). The TU is all C, so the C defines them.
- Types: `GolStream`, `RomFile` in `include/types/gol_stream.h`.
- Versions: identical.

## Functions (ROM order)
All 40 match: `findFile`, `open`, `close`, `readAt`, `read` (line), `buildPath`, `writeAt`,
`writeLine`, `flush`, `setBuffer`, `setSectorSize`, `sync`, `rawWrite`, `resetAllBuffers`,
`addSearchPath`, `clearSearchPaths`, `isAbsolutePath`, `toUpperCase`, `errorMessage`, then
the rest of the `-O3` tail (the source has it in the opposite order): `locateInArchives`, `reset`,
`init`, destructor, constructor, `setCurrentDir` … `resetBufferRange`.

## Notes
- The cut between `string_hash_table` and this TU's `.rodata` moved from 0x800047F0 to 0x80004690
  (atlas row `D_80004690`), and the string at 0x80004870 went to `gol_file_source` (see there).
- `D_80076494` (a label inside the current-directory buffer) was absorbed into `gGolStreamCurrentDir`.
