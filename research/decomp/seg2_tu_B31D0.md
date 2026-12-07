# src/seg2/tu_B31D0 — the `.OBB` script cache and its compiled scripts

## Summary
- Purpose: `Unk_800EB370` (one instance, `D_80128690`, made by the game session's vfunc16 in
  tu_86D20 and cleared by `func_800BF568`) keeps a list of named nodes, each with two arrays of
  compiled scripts (`Unk_800EAE7C`, 16 bytes: a token, two bytes, a byte-code buffer and its
  size). `.OBB` holders (`Unk_800EC440`, tu_B38C0) of the same name share them:
  `func_800EBDEC`/`func_800EC1B8` ask for the arrays with the holder's name.
- Strings: none.
- Data owned: `.data` `D_80128690` (the cache pointer; 16-byte piece, the rest zero).
- Types: `include/types/unk_800EAE7C.h` (extended), `include/types/unk_800EB370.h` (new: the
  cache and its node).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800EADF0` | walks the byte code's entries to the one holding `index`; returns it and its size | tu_C2F00 | matching | |
| `func_800EAE40` | the code and its second byte | tu_C2F00 | matching | |
| `_._12Unk_800EAE7C` | `Unk_800EAE7C` destructor (empty) | delete[] in `func_800EAF40` | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800EAE7C` |
| `__12Unk_800EAE7C` | `Unk_800EAE7C` constructor (token 0, bytes 0xFF) | `new[]` in `func_800EB098`/`func_800EB19C` | matching | `__12Unk_800EAE7C` |
| `func_800EAE9C` | frees the code, token 0 | `func_800EAF40` | matching | |
| `func_800EAEE4` | allocates `size` bytes of code, token 0x27 | tu_8D9F0 (compiler) | matching | |
| `func_800EAF40` | frees every node and its scripts | tu_86D20 `func_800BF568` | NON_MATCHING tier 1: head loaded into `a0` first; calls the destructor by its mangled name | |
| `func_800EB098` | node's second array, made with `count` scripts if new | tu_B38C0 `func_800EBDEC` | matching | |
| `func_800EB19C` | node's first array, likewise | tu_B38C0 `func_800EC1B8` | matching | |
| `func_800EB2A0` | find or add the node of a name | none | matching | |
| `func_800EB33C` | empty | tu_86D20 vfunc16 | matching | |
| `_._12Unk_800EB370` | `Unk_800EB370` destructor (clears `D_80128690`) | tu_86D20 | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800EB370` |
| `__12Unk_800EB370` | `Unk_800EB370` constructor (sets `D_80128690`) | tu_86D20 vfunc16 | matching | `__12Unk_800EB370` |

## Open questions
- The entries' first and third bytes (`func_800EADF0` returns a pointer to the third).
- 0x27 is also the "none" value of `Unk_800EC514::unk8` and tu_97030's `Unk_800CFC7C::unk10`: a
  keyword token of tu_8D9F0's table.

## Reported to the coordinator
- Renames: `_._12Unk_800EAE7C _._12Unk_800EAE7C auto`, `__12Unk_800EAE7C __12Unk_800EAE7C auto`,
  `_._12Unk_800EB370 _._12Unk_800EB370 auto`, `__12Unk_800EB370 __12Unk_800EB370 auto` (constructor
  stores, `flags & 1` delete).
