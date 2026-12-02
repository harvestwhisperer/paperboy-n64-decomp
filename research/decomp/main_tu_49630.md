# src/main/tu_49630 — RomFile, a GolStream reading cartridge ROM by PI DMA

## Summary
- Purpose: `RomFile` (paperboy-n64's behaviour name): a stream over a ROM range (`unk2C` = ROM
  offset, `fileSize`). Reads invalidate the D-cache and DMA through `osPiStartDma` on the
  queue `D_800768D0` (blocking, or async plus `rawReadWait`). `func_80048A40` opens a ROM range
  with a buffer; `func_80048D60` gives the ROM address of a stream (recursing through archive
  streams); `func_80048DD4` creates the DMA queue.
- Data owned: `.rodata` `_vt.7RomFile`, junk (`pad/main_80005018`); `.data` `D_800768B0`
  (hang-on-read flag), `D_800768B4` (`OSIoMesg`), `D_800768CC`/`D_800768D0` (message and
  queue), padding (`pad/main_800768E8`). The TU is all C, so these are defined in the C.
- Types: `RomFile` in `include/types/gol_stream.h`.
- Versions: pal has 0x10 more bytes before the TU (handled by the configs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80048A30` | sets `D_800768B0` (static) | | matching | |
| `func_80048A40` | opens a ROM range with a buffer | | matching | |
| `rawReadWait__7RomFile`, `rawReadAsync__7RomFilePvlPl`, `rawRead__7RomFilePvlPl` | DMA reads | vtable | matching | |
| `seek__7RomFileUl`, `rawClose__7RomFile`, `rawOpen__7RomFilePCc` | | vtable | matching | |
| `func_80048D58` | static, returns 8 (file lookup unsupported) | `GolStream::findFile` | matching | |
| `func_80048D60` | ROM address of a stream | | matching (index scaled by hand, as in paperboy-n64) | |
| `func_80048DD4` | creates the DMA message queue | | matching | |
| `_._7RomFile`, `__7RomFile` | destructor, constructor | | matching | |
