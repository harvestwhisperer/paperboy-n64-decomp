# src/seg2/tu_967F0 — the game settings (Unk_800CE964)

## Summary
- Purpose: `Unk_800CE964` (0xC0 bytes, no vtable; paperboy-n64 `ObjA8`, and the `ObjF` at
  `D_801274A0`, which pass 3 had as `Unk_801274A0`: one class). `GameSubContext::func_800085B8`
  makes it (`unkA8`), its constructor sets `D_801274A0 = this`. It holds the sound and music
  volumes (setters pass them on to the sound player `D_80076D50` and the music player
  `D_80076D20`), the difficulty (0..2; `func_800CE81C` loads `LEVELS\EASY.UDB`/`MEDIUM.UDB`/
  `HARD.UDB` with `func_800C73F0` unless `GameSubContext::unk0` is 5), the player's name
  ("PLAYER"), `unk18` (0/1: which animations `func_800CE410`/`func_800CE538` give the "BY" and
  "BYWV" UI models), a per-level byte with overrides in `D_801274A4[0x1C]` (-1: none), and
  `unk1D` (overridden by `D_80128620`'s flags 0x268..0x274 in `func_800CE7A8`).
- Strings: "NULL" (head of `.rodata`, used by no function: a header's inline literal, kept as a
  stub), "PLAYER" (a `static inline` helper defined before every function, so it comes ahead of
  "BY"), "BY", "BYWV", the three `.UDB` paths.
- Data owned: `.rodata` above; `.data` `D_80127490`, `D_80127494`, `D_80127498` (words the
  `.UDB` reader `func_800C73F0` sets), `D_801274A0` (the instance), `D_801274A4` (s8[0x1C], the
  per-level overrides). `extern` while stubs remain.
- Types: `Unk_800CE964`, `Unk_800CE920` (its 0x14-byte member at 0x90), `Unk_800CE8FC` (only an
  empty destructor) in `include/types/unk_800CE964.h`, included by `game.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CE410` | in game mode 1: sets the animation 0xBD (`unk18` 0) or 0xBF (1) on the "BY" and "BYWV" UI objects' models | tu_8EB0, tu_AC440 | asm: needs the UI object class (value of `D_80127310`, built by `__12Unk_800B7B50`; `unk5C` an `Unk_800BC418*` at 0x5C of a base from tu_BFF50/tu_AFA30) | |
| `func_800CE538` | the same with 0xC0/0xBD (0xBE/0xBF), also setting the blend animation and flags of the model | tu_B13E0 | asm: same | |
| `func_800CE758` | sets the sound effects' volume | tu_9FDA0, tu_AC440 | matching | |
| `func_800CE780` | sets the music's volume | tu_9FDA0, tu_AC440 | matching | |
| `func_800CE7A8` | `unk1D` or the value a `D_80128620` flag forces | tu_9FDA0, tu_AC440, tu_CA860, tu_E1CC0 | matching | |
| `func_800CE81C` | sets the difficulty, loads its `.UDB` | tu_85BC0, tu_86D20, tu_8EB0, ... | matching | |
| `func_800CE8AC` | sets `unk18` | tu_86D20, tu_88A80, tu_8EB0, ... | matching | |
| `_._12Unk_800CE964` | destructor (clears `D_801274A0`) | tu_8EB0 | matching | |
| `func_800CE8E0` | copies the player's name | tu_8EB0, tu_AC440, tu_FE880 | matching | |
| `_._12Unk_800CE8FC` | an empty destructor of a class nothing else shows | none | matching (alias of `_._12Unk_800CE8FC`) | `_._12Unk_800CE8FC` |
| `__12Unk_800CE920` | `Unk_800CE920`'s constructor | the constructor | matching | `__12Unk_800CE920` |
| `func_800CE944` | clears an `Unk_800CE920` | constructor, tu_8EB0 | matching | |
| `__12Unk_800CE964` | constructor | tu_8EB0 | matching | |
| `func_800CEA3C` | sets the per-level byte (level `index`'s override, else the default) | tu_8EB0, tu_98F50, tu_AC440 | matching | |
| `func_800CEA74` | gets it | tu_98F50, tu_A2C70, tu_AC440 | matching | |

## Open questions
- `_._12Unk_800CE8FC` can't be `Unk_800CE920`'s destructor: the constructor builds that member, and
  `~Unk_800CE964` would then call it.
- `D_80128620` is an `Unk_800E84B4` (its constructor in tu_B00E0 stores `this` there), so
  `Unk_80128620` (game.h) is that class.

## Reported to the coordinator
- Renames: `_._12Unk_800CE8FC -> _._12Unk_800CE8FC`, `__12Unk_800CE920 -> __12Unk_800CE920` (auto).
- `Unk_80128620` (game.h, unowned) gained `unk268`..`unk274` after its last field; it is
  `Unk_800E84B4` (U2's tu_B00E0).
