# src/main/rom_file — RomFile, a GolStream reading cartridge ROM by PI DMA

## Summary
- Purpose: `RomFile` (paperboy-n64's behaviour name): a stream over a ROM range (`unk2C` = ROM
  offset, `fileSize`). Reads invalidate the D-cache and DMA through `osPiStartDma` on the
  queue `gRomFileDmaMQ` (blocking, or async plus `rawReadWait`). `openRom__7RomFilellll` opens a ROM range
  with a buffer; `getRomAddress__7RomFile` gives the ROM address of a stream (recursing through archive
  streams); `RomFile_InitDma` creates the DMA queue.
- Data owned: `.rodata` `_vt.7RomFile`, junk (`pad/main_80005018`); `.data` `gRomFileHalted`
  (hang-on-read flag), `gRomFileIoMesg` (`OSIoMesg`), `gRomFileDmaMsgBuf`/`gRomFileDmaMQ` (message and
  queue), padding (`pad/main_800768E8`). The TU is all C, so these are defined in the C.
- Types: `RomFile` in `include/types/gol_stream.h`.
- Versions: pal has 0x10 more bytes before the TU (handled by the configs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `haltReads__7RomFile` | sets `gRomFileHalted` (static) | | matching | |
| `openRom__7RomFilellll` | opens a ROM range with a buffer | | matching | |
| `rawReadWait__7RomFile`, `rawReadAsync__7RomFilePvlPl`, `rawRead__7RomFilePvlPl` | DMA reads | vtable | matching | |
| `seek__7RomFileUl`, `rawClose__7RomFile`, `rawOpen__7RomFilePCc` | | vtable | matching | |
| `rawFindFile__7RomFilePc` | static, returns 8 (file lookup unsupported) | `GolStream::findFile` | matching | |
| `getRomAddress__7RomFile` | ROM address of a stream | | matching (index scaled by hand, as in paperboy-n64) | |
| `RomFile_InitDma` | creates the DMA message queue | | matching | |
| `_._7RomFile`, `__7RomFile` | destructor, constructor | | matching | |
