# The BMP LZSS encoder, recovered from the archive

Goal: rebuild `.BMP` files from PNG byte-identically. The game has only the decoder
(`lzss_decompress`, `src/main/lzss.cpp`); the encoder was inferred from the 473 BMPs (1,058
blocks: 948 LZSS, 110 raw). Implementation: `tools/assets/_lzss.py`; check: `make assets-check`.

## Block level

- Every block but the last holds 1000 bytes of the row stream (585 of 585); the last holds the
  rest. Blocks split rows freely.
- A block is stored raw exactly when its LZSS form is not shorter (all 110 raw blocks compress to
  >= their size with the encoder below; `stored == size` for all of them).
- No bytes follow the end marker. The end marker's control bit is the next free one; when it
  falls on a new control byte, that byte is 0xFF (82 blocks), otherwise the unused bits are 0
  (866 blocks).

## Match choice

Parsing every LZSS block into items and comparing with an exhaustive search:
- Never a literal where a match of 3+ exists: greedy, no lazy matching.
- Matches are the longest available except lengths 18-20, which never occur: a longest match of
  18, 19 or 20 is emitted as 17 (174 cases), since the 3-byte form saves nothing over 17 + a
  literal or two. 21+ use the 3-byte form up to 273.
- Ties between equal-length sources are neither nearest nor farthest (farthest 1,908, middle
  1,694, nearest 316). Runs gave it away: in `SMALLFNT.BMP` block 0 (18 bytes of 0xFF at 0..17),
  every later query for a shorter run picks source 7, and a 12-byte query picks 3. Positions
  0..17 compare in descending order (longer run = greater), and 18 descending inserts into a
  red-black tree leave 7 at the root with 3 at the root of its larger side. A plain binary tree
  (Okumura's `lzss.c`, root per first byte) matched 159/948 blocks; the red-black tree with a
  first-strictly-longer walk matched 79/120 sampled blocks at once.
- Keys compare 273 bytes; a node whose 273 bytes equal the key's is replaced by the new
  position (long runs then refer to distance 1, as the archive does).
- The best length is taken over the full comparison and clipped to the block's end only after
  the walk (`LTPLNK1.BMP` block 0 at 995 picks the source whose bytes continue like the zeros
  past the end).

## Bytes past the block's end

The comparison reads past the block into the tool's buffer:
- Mid blocks (1000 bytes) see zeros after them (545/545; the next block's bytes fail 146).
- Short last blocks see what earlier, longer blocks left in a 1000-byte buffer that is never
  cleared: images were encoded in archive (tree) order, copies included. Many short blocks pin
  the first leftover byte to one value, and the replay gives it (`STCONS/LBCL-GR` needs 0xBD,
  `LBCL-SD` 0x8E, `LTSTRT2` 0x11).
- Four places disagree with the replay; `config/jam/bmp_buffer.tsv` patches the buffer there:
  `UI/NINTENDO` (byte 512 must be <= 0x10; the replay has SMALLFNT's 0xFF),
  `FONTS/MAINFONT/FUA` (byte 512 != 0; FUC inherits it), `FONTS/PAPER/FNUA` (zeros: a fresh
  buffer) and `FX/FXBEES` (byte 512 >= 0x45). Resetting the buffer per directory fixes NINTENDO
  and FNUA but breaks FUB/FUD/FUE, so the tool's run order there is unknown; perhaps it also
  converted images that were not packed.

With the replay and the four patches, all 1,058 blocks are reproduced.
