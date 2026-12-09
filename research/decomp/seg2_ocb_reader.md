# src/seg2/ocb_reader — the object description reader (`.OCB`)

## Summary
- Purpose: `Ocb_Read(name, flags)` reads an `.OCB` file of object descriptions (`0x35 [n] {`)
  into `gObjectDescDb` (object_desc_db's loaders call it; game_session loads "CHARDEFS.OCB",
  the level's and the UI's), each new description flagged with `flags`. Per description, tokens
  until `}`: name (0x4B), resource names (0x58/0x59, 0x68/0x69, 0x63/0x64: `names[variant][part]`),
  kind (0x3E: 1..9 by keyword), spawn name (0x6C), sound bank (0x5C), 0x5B, class (0x78:
  `unk60` 1..10, else a parse error), type (0x2B: `unk64` 1..0x20), byte and word options, and
  yes/no options (0x76 yes, 0x43 no) setting flag bits 0x1, 0x2, 0x400, 0x800, 0x1000, 0x2000,
  0x8000 and fields `unk80`, `unk84`, `unk88`, `unk8C`; points (0x60).
- Data owned: `.rodata` the jump tables (stubs with the asm; us: `D_800B4504` is the tail of one).
- Types: `ObjectDesc` (`include/types/track_obj.h`).
- Versions: the rodata tail label `D_800B4504` exists in us only.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Ocb_Read` | the descriptions file | object_desc_db | NON_MATCHING tier 3: 9 instructions short | |
