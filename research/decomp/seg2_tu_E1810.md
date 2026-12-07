# src/seg2/tu_E1810 — EffectMaster, the effect master (Master.EDB)

## Summary
- Purpose: the one instance `gEffectMaster` (made in tu_86D20). `init__12EffectMaster` makes the record
  database (`EffectDatabase`) and the six resource lists (`EffectResources`), enters directory
  "OBF" (`push__14DirectoryStackPCc` on `gDirectoryStack`) and reads "Master.EDB" (`Edb_Read`, the EDB
  reader in tu_8AF90); `loadResources__12EffectMaster` loads what the used records need (directory "FX");
  `create__12EffectMasterPCcP10GameObject` makes an effect for the record of a name (switch on `type & 0xFFFF0000`),
  `destroy__12EffectMasterP6Effect` destroys one.
- Strings: "OBF", "Master.EDB", "FX" (`D_800BC7B0`/`D_800BC7B4`/`D_800BC7C0`).
- Data: `gEffectMaster` (its `.data`, 4 bytes + pad).
- Emission: the ROM's literal order ("OBF", "Master.EDB" before "FX", though `loadResources__12EffectMaster`
  comes first) means constructor, destructor, `init__12EffectMaster`, `loadResources__12EffectMaster` are out-of-class
  inline definitions in that order, emitted last and reversed (checked with a probe: in-class
  and out-of-class inline bodies are emitted under `#pragma implementation`, literals where
  parsed). That needs mangled names, so these stay asm, with matching drafts.
- Versions: identical code; splat places the strings differently per version (stubs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `create__12EffectMasterPCcP10GameObject` | make an effect from the record of a name | tu_C2F00 `startObject__14ScriptedObject` | matching (record lookup through a static inline helper) |  |
| `onResourceReleased__12EffectMasterP6Effect`, `requestResource__12EffectMasterP6Effect` | empty: effect stopped / started | tu_E1460 | matching |  |
| `destroy__12EffectMasterP6Effect` | slot 2, then delete | tu_BFF50 | matching |  |
| `newTrailEffect__12EffectMaster`..`newEffectType1__12EffectMaster` | `new` of each effect class (unused) |  | matching |  |
| `update__12EffectMasterPv` | passes an argument to the lists' empty `update__15EffectResourcesPv` | tu_85BC0 | matching |  |
| `shutdown__12EffectMaster` | deletes lists and records | tu_86D20 | NON_MATCHING tier 1: calls the destructors (rename pending) |  |
| `loadResources__12EffectMaster` | load ("FX") | tu_86D20, tu_8A720 | NON_MATCHING tier 1 (inline tail) |  |
| `init__12EffectMaster` | init, reads Master.EDB | tu_86D20 | NON_MATCHING tier 1 (inline tail) |  |
| `_._12EffectMaster` | destructor | tu_86D20 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12EffectMaster` |
| `__12EffectMaster` | constructor (asm label) | tu_86D20 | matching | `__12EffectMaster` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
