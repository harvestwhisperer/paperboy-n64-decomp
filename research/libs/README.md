# Library identification (phase 3)

## Method

- **libultra**: every prebuilt ultralib archive (2.0I–L × `libgultra`/`libgultra_rom`/`libultra`/
  `libultra_rom`, `ultralib/build`) scanned against the ROM with `tools/ultralib.py`'s
  matcher (member `.text`, relocations masked; members of 0x20 bytes or more):

  | Archive | members found |
  |---|---|
  | **2.0J `libgultra_rom`** | **119** |
  | 2.0J `libgultra` | 114 |
  | 2.0K / 2.0L `libgultra_rom` | 110 |
  | 2.0K / 2.0L `libgultra` | 107 |
  | 2.0I `libgultra` / `libgultra_rom` | 85 / 78 |
  | any IDO build (`libultra*`) | 6–8 |

  J but not K: `exceptasm initialize mtxutil settimer string timerintr xldtob xlitob xprintf`.
  `libgultra_rom` but not `libgultra`: `exceptasm initialize pimgr sched timerintr`. Placements:
  `research/libultra/scan_<ver>.txt`. No libultra object occurs in seg2 or seg3.
- **Compiled libraries**: `tools/lib_locate.py SRC [cpp flags]` compiles a source file with the game
  pipeline and finds each function in the ROM exactly (relocations masked); `--near` shows the best
  partial match of the others.
  - libmus: 3.14 minus three dated changes, 120/135 as is; 135/135 with `-DSUPPORT_NAUDIO` (after a modern-asn64
    fix, below). Unmodified 3.14 is further off.
  - n_audio: the `n_gaudio_sc` source with `-DN_MICRO` (and ultralib's GCC `stdio.h`/
    `math.h`): exact except three changed objects (`lib/n_audio/README.md`). Its
    prebuilt archives (`-O3`) match nothing.
  - libgcc: `lib/gcc/src/libgcc2.c` (GCC 2.8.1); libc: paperboy-n64's drafts (12 functions).
- **RSP**: `rspboot` text, `n_aspMain` text and data: the bytes other games carry;
  the 0x1390 bytes between them and the 0x420-byte data before `n_aspMain`'s data are F3DEX2.NoN
  fifo 2.08 (version string in the data; same sizes as F3DEX2 fifo 2.06, 227/264 data
  words equal). Code references (`rspbootTextStart`, `n_aspMainDataStart`) confirm the starts.

`tools/lib_text.py locate` writes `text_<ver>.tsv` (every library object and junk pad of main
`.text`, with how it was placed); `cut` applied them to the configs, `tus.csv` and the atlas.

## Results: main `.text` (`us`)

| ROM | Contents |
|---|---|
| 0x06BD0–0x07654 | libc (`lib/libc/src/libc`), the developer's MSVC-style C runtime |
| 0x07660–0x0A0B0 | game: `nnsched` (Nintendo's kantan-demo scheduler compiled as C++), ... |
| 0x0A0B0–0x0D254 | n_audio, 29 objects |
| 0x0D260–0x4F0A0 | game |
| 0x4F0A0–0x51160 | RSP text: `rspboot`, `gspF3DEX2.NoN_fifo`, `n_aspMain` |
| 0x51160–0x558D0 | libmus, 7 objects |
| 0x558D0–0x63EA0 | libultra 2.0J, 130 objects (`pal`: 132) |
| 0x63EA0–0x64F60 | libgcc: `__divdi3`, `__udivdi3`, `__umoddi3`, `__builtin_vec_new`, `__builtin_vec_delete` |

Main `.data` holds the RSP data at 0x77990 (F3DEX2) and 0x77DB0 (`n_aspMain`); libmus' `.data`
follows at 0x78060. seg2 and seg3 are game code only.

## Assembler finding

modern-asn64 counted `li $3, 0xB21642C9` (`lui` + `ori`) as one instruction in the `mflo` → `mult`
hazard window and added a `nop` the ROM doesn't have (libmus `__MusIntSamplesInit`); real ASN64
2.78 agrees with the ROM. Fixed: a 32-bit `li` and `la` count as two (`li_la_words`).
