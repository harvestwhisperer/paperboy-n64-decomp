# src/main/tu_476E0 — LZSS decompressor

## Summary
- Purpose: one function, `lzss_decompress(src, dest)`: LZSS with 8-flag control bytes (bit 7
  first), 12-bit back offsets and 4-bit lengths (0 = an extra length byte, +0x12); a zero
  pair ends the stream. Returns the decompressed size. paperboy-n64 calls the file `lzss.c`.
- Data owned: none.
- Versions: identical (pal is shifted).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `lzss_decompress` | LZSS decompress | | matching (compiler probe) | `lzss_decompress` (tentative, paperboy-n64; behaviour) |
