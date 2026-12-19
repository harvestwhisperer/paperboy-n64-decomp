# src/seg2/ocb_reader — the object description reader (`.OCB`)

## Summary
- Purpose: `Ocb_Read(name, flags)` reads an `.OCB` file of object descriptions (`0x35 [n] {`)
  into `gObjectDescDb` (object_desc_db's loaders call it; game_session loads "CHARDEFS.OCB",
  the level's and the UI's), each new description flagged with `flags`. Per description, tokens
  until `}`: name (0x4B), resource names (0x58/0x59, 0x68/0x69, 0x63/0x64: `names[variant].name[part]`),
  kind (0x3E: 1..9 by keyword, else a parse error), spawn name (0x6C), sound bank (0x5C), 0x5B, class (0x78:
  `unk60` 1..10, else a parse error), type (0x2B: `unk64` 1..0x20), byte and word options, and
  yes/no options (0x76 yes, 0x43 no) setting flag bits 0x1, 0x2, 0x400, 0x800, 0x1000, 0x2000,
  0x8000 and fields `unk80`, `unk84`, `unk88`, `unk8C`; points (0x60).
- Data owned: `.rodata` the jump tables; linker junk follows (`pad/seg2_800B4504`).
- Types: `ObjectDesc` (`include/types/track_obj.h`).
- Versions: identical.
- The one function compiles to the same code at `-O2` and `-O3`; built `-O2`. The skipped tokens (0x38, 0x4E; 0x3D, 0x44) have a case body
  each: with shared ones the token loop is 547 insns at loop.c's time and the 6 of its exit test is hoisted (limit 549).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Ocb_Read` | the descriptions file | object_desc_db | matching | |
