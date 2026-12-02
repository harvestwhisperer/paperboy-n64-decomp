# src/main/tu_4D0D0 — Unk_8004C74C, the loaded sound banks

## Summary
- Purpose: `Unk_8004C74C` (0x14 bytes, made by `Unk_8004D350`, tu_4D370), singleton
  `D_80076D40`: up to three `Unk_8004C4B0` sound banks (tu_4CD90, 0x14 bytes each: count,
  bank object, 8-character sound names). Plays a sound by bank and index, finds a sound by
  name (returns `bank << 16 | index`, or -1), updates and stops every bank, loads a bank
  (`new Unk_8004C4B0`, `func_8004C360(name, index)`), unloads all (deleting them).
  `tu_4C630`'s emitters look banks up through `D_80076D40`.
- Strings, data: none here; `D_80076D40` sits in `tu_4C630`'s `.data` piece but belongs here
  (the singleton of this TU's class).
- Types: new `Unk_8004C74C` (`include/types/unk_8004b74c.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004C4D0` | `banks[b]->func_8004C2A0(arg)` | asm (tu_4CD90's class) | |
| `func_8004C4FC` | `banks[b]->func_8004C244(index & 0xFFFF, arg)`: play | asm | |
| `func_8004C530` | `func_8004C20C` on every bank | asm | |
| `func_8004C590` | find a sound by name | asm | |
| `func_8004C618` | load a bank | asm | |
| `func_8004C67C` | unload and delete every bank | asm | |
| `func_8004C714` | activate | matching | |
| `_._12Unk_8004C74C` | destructor | NON_MATCHING tier 1 (matches as `_._12Unk_8004C74C`) | `_._12Unk_8004C74C` |
| `__12Unk_8004C74C` | constructor (asm label) | matching | `__12Unk_8004C74C` |

## Reported to the coordinator
- Renames: `_._12Unk_8004C74C _._12Unk_8004C74C`, `__12Unk_8004C74C __12Unk_8004C74C` (auto).
- `.data` owner: `D_80076D40` is this TU's (now `tu_4C630`'s).
- The rest needs W6's `Unk_8004C4B0` (tu_4CD90; constructor `__12Unk_8004C4B0`, destructor
  `_._12Unk_8004C4B0`, methods `func_8004C190` find, `func_8004C20C`, `func_8004C244` play,
  `func_8004C2A0`, `func_8004C2E0` unload, `func_8004C360` load).
