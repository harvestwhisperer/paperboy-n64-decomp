# src/seg2/bbb_reader — the `.BBB` reader

## Summary
- Purpose: `Bbb_Read(name)` reads `<name>.BBB` with a `GolBinParser`: token 0x27, `[count]`,
  `{`, then `count` records of six floats (`BbbRecord`), `}`; returns the `new[]` array, or
  NULL when the file is missing or empty. Called by track_obj_manager's `acquireSkeleton__15TrackObjManagerPCcPP9BbbRecord` (track objects).
- Strings: `"BBB"`.
- Data owned: `.rodata` `D_800B1F30` (`"BBB"`, scope `literal`), then junk (`pad/seg2_800B1F34`).
- Types: `include/types/bbb_record.h` (two `Vec3f`; what they hold is unknown).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Bbb_Read` | read `<name>.BBB` | track_obj_manager | matching | |
