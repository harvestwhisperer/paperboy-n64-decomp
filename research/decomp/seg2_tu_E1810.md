# src/seg2/tu_E1810 — Unk_801198C8, the effect master (Master.EDB)

## Summary
- Purpose: the one instance `D_80129570` (made in tu_86D20). `func_80119818__12Unk_801198C8` makes the record
  database (`Unk_8011C070`) and the six resource lists (`Unk_8011CB30`), enters directory
  "OBF" (`func_800CB804` on `D_801272F0`) and reads "Master.EDB" (`func_800C2BB0`, the EDB
  reader in tu_8AF90); `func_801197B8__12Unk_801198C8` loads what the used records need (directory "FX");
  `func_80119430` makes an effect for the record of a name (switch on `type & 0xFFFF0000`),
  `func_801195E8` destroys one.
- Strings: "OBF", "Master.EDB", "FX" (`D_800BC7B0`/`D_800BC7B4`/`D_800BC7C0`).
- Data: `D_80129570` (its `.data`, 4 bytes + pad).
- Emission: the ROM's literal order ("OBF", "Master.EDB" before "FX", though `func_801197B8__12Unk_801198C8`
  comes first) means constructor, destructor, `func_80119818__12Unk_801198C8`, `func_801197B8__12Unk_801198C8` are out-of-class
  inline definitions in that order, emitted last and reversed (checked with a probe: in-class
  and out-of-class inline bodies are emitted under `#pragma implementation`, literals where
  parsed). That needs mangled names, so these stay asm, with matching drafts.
- Versions: identical code; splat places the strings differently per version (stubs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80119430` | make an effect from the record of a name | tu_C2F00 `func_800FAEB0` | matching (record lookup through a static inline helper) |  |
| `func_801195D8`, `func_801195E0` | empty: effect stopped / started | tu_E1460 | matching |  |
| `func_801195E8` | slot 2, then delete | tu_BFF50 | matching |  |
| `func_80119638`..`func_80119710` | `new` of each effect class (unused) |  | matching |  |
| `func_80119734` | passes an argument to the lists' empty `func_8011C9D0` | tu_85BC0 | matching |  |
| `func_80119754` | deletes lists and records | tu_86D20 | NON_MATCHING tier 1: calls the destructors (rename pending) |  |
| `func_801197B8__12Unk_801198C8` | load ("FX") | tu_86D20, tu_8A720 | NON_MATCHING tier 1 (inline tail) |  |
| `func_80119818__12Unk_801198C8` | init, reads Master.EDB | tu_86D20 | NON_MATCHING tier 1 (inline tail) |  |
| `_._12Unk_801198C8` | destructor | tu_86D20 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_801198C8` |
| `__12Unk_801198C8` | constructor (asm label) | tu_86D20 | matching | `__12Unk_801198C8` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
