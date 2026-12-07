# src/seg2/tu_8AB10 — the `.BBB` reader

## Summary
- Purpose: `Bbb_Read(name)` reads `<name>.BBB` with a `GolBinParser`: token 0x27, `[count]`,
  `{`, then `count` records of six floats (`BbbRecord`), `}`; returns the `new[]` array, or
  NULL when the file is missing or empty. Called by tu_90C10's `acquireSkeleton__15TrackObjManagerPCcPPv` (track objects).
- Strings: `"BBB"`.
- Data owned: `.rodata` `D_800B1F30` (`"BBB"`, scope `literal`), then junk (`pad/seg2_800B1F34`).
- Types: `include/types/bbb_record.h` (two `Vec3f`; what they hold is unknown).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Bbb_Read` | read `<name>.BBB` | tu_90C10 | matching | |
