# src/seg2/tu_C2F00 — Unk_800B9300, the script-driven round object

## Summary
- Purpose: the class `Unk_800B9300` (`include/types/unk_800B9300.h`, 0x14C bytes), derived from
  tu_BFF50's round object `Unk_800B8BC8`. Each object has a script (`Unk_800EC440`, tu_B38C0)
  that maps message keys to command lists per state; `func_800FB8D0(key)` finds the handler
  (its group must hold the message's other object, its variant must be the last sphere
  touched) and runs its code through `func_800FBA94`, the command interpreter (a 190-case
  switch, 0x3568 bytes). Messages seen here: 0x30 start, 0x31 stop, 0x33 near/touching an
  object of a watched group, 0x34/0x35 animation ended, 0x38/0x39 sphere entered/left,
  0x4A/0x4B state entered/left, 0x51 launched, 0x2D (variable: the near distance), 0x4C
  (register in the slot). Also: variables (`vars`, initial values from the script or the
  description), timers (`Unk_800CFC7C`, run by the round clock `D_801274D0`), slow motion
  (`vfunc41`/`vfunc42`: `slowRate` for `slowFrames`), a target to follow, groups of
  objects (`Unk_800F0CF8`, iterated with tu_B8300's `Unk_800F0B74`), one action per state
  (`Unk_800BB200`, made by `D_80129020`), point sets and spheres for the script's positions
  (results in the static `D_80129610`), launching child objects (`vfunc35`), the hit score
  ("FXfont", "%d" of the description's `points`), "CHECKPOINT" (vfunc59 kind 10).
- Free functions: `func_800FAB20`, `func_800FAC64`, `func_80101C90`, `func_80101D58` (vector
  tests and a bisected intercept direction used by the interpreter; Vec3f by value).
- Strings: "FXfont" (compiled, `literal`), "%d" (`D_800B8FA0`) and "CHECKPOINT" (`D_800B92EC`)
  stay `INCLUDE_RODATA` and are named from C until `func_800FBA94` is C (it shares "%d").
- Data owned: `.rodata` the literals, `jtbl_800B8FA8` (the interpreter's), the vtable
  `_vt.12Unk_800B9300`; `.bss` `D_80129600`, `D_80129610`.
- Types: new `Unk_800B9300`; first definitions (owners' names, for the merge) of
  `Unk_800B8BC8` (tu_BFF50), `Unk_800EC440` (tu_B38C0), `Unk_800F0B74` (tu_B8300),
  `Unk_800B49A4`/`Unk_800CFC7C` (tu_97030), `Unk_80113180` (tu_D9920), `Unk_800BB200`
  (tu_D5370); `Unk_800F79A8_Entry` gets `unk0/4/8`, `objs[2]`, `objCount`; `Unk_800F79A8`
  `func_800F7508`, `func_800F75D8`; `Unk_800EB3C8` `func_800EB424`.
- Versions: none seen.

## Functions (ROM order)
Status: 62 matching, 29 `NON_MATCHING` (tiers in `research/nonmatching/tiers.csv`), 1 asm
(`func_800FBA94`, the interpreter, not attempted).

| Function | What | Status |
|---|---|---|
| `func_800FAB20` | direction test (0..3) | tier 1 |
| `func_800FAC64` | intercept direction | tier 2 |
| `func_800FAEB0` | vfunc28: start (effects, 0x51, 0x4A, slot) | matching |
| `func_800FAFEC` | make timers and variables | tier 2 |
| `func_800FB21C` | vfunc24: release | tier 2 (needs `_._12Unk_800CFC7C`) |
| `func_800FB360` | vfunc26: frame update | tier 2 |
| `func_800FB564` | sphere enter/leave messages | matching |
| `func_800FB67C` | 0x33 to near objects | tier 3 (needs `_._12Unk_800F0B74`) |
| `func_800FB8D0` | run the handler of a key | tier 2 |
| `func_800FBA94` | the command interpreter | asm |
| `func_800FEFFC` | enter a state | tier 2 |
| `func_800FF28C`/`F434`/`F5D4` | nearest/nearest/farthest object of a group | tier 2 (iterator destructor name) |
| `func_800FF76C` | farthest point of a set | tier 2 |
| `func_800FF8C8`/`FFA20`/`FFB78` | sphere surface near/far/random point | matching |
| `func_800FFCF4` | vfunc58: push | tier 2 |
| `func_800FFF64` | vfunc35: launch a child object | tier 3 |
| `func_80100348`/`0410` | vfunc36/37: next/previous animation | tier 1 |
| `func_801004D8` | bounce off an object | tier 2 |
| `func_801006EC` | house materials by slot | tier 2 |
| `func_801007E0`..`func_80101F4C` | accessors, groups, points, arguments, messages | matching but those listed in tiers.csv |
| `func_80101C1C` | delete the script | tier 1 (needs `_._12Unk_800EC440`) |
| `_._12Unk_800B9300` | destructor | tier 1 (needs `_._12Unk_800B9300`, `_._12Unk_800B8BC8`) |
| `func_80101E00` | constructor | tier 1 (needs `_vt.12Unk_800B9300`) |

## Open questions
- `func_800FBA94`: the interpreter; its opcodes are the vocabulary of the `.ODB`/script data.
- `unk10C`/`unk10D` (getters only here).

## Reported to the coordinator
- Renames: `_._12Unk_800B9300 -> _._12Unk_800B9300`, `_vt.12Unk_800B9300 -> _vt.12Unk_800B9300` (auto);
  owners' destructors this TU needs: `_._12Unk_800B8BC8 -> _._12Unk_800B8BC8`,
  `_._12Unk_800F0B74 -> _._12Unk_800F0B74`, `_._12Unk_800CFC7C -> _._12Unk_800CFC7C`,
  `_._12Unk_800EC440 -> _._12Unk_800EC440`.
- `Unk_800F252C` (tu_96EA0's placeholder for what `func_800F252C` returns) is `Unk_800B9300`;
  `func_80100878` is its method and tu_96EA0's call follows (cast).
- `D_801286E0` is an `Unk_800B8730*`, `D_80128710` an `Unk_800F537C*`, `D_801274D0` an
  `Unk_800B49A4*` (casts meanwhile); `GolApp::unk78` a `GolRenderDevice*`.
- `Unk_800EADD0` (tu_B2220) has a word at 0x14 set to 1 by vfunc59 (written through `pad0`).
- `Unk_8011AFC4` (record) has its name at 0x14 (`unk14` is a `u8`; cast).
