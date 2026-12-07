# src/seg3/tu_F5C80 — Unk_801299F0, the scene (".ceb" loader, effects)

## Summary
- Purpose: `Unk_801299F0` (vtable `_vt.12Unk_801299F0`, 0x228 bytes), a scene read from a binary
  `<name>.ceb` (`GolBinParser`) or a text file (`Unk_80001910`, extension from the parser) by
  `func_8012DC50`. Its tokens: 0x27 `.emb` sets (tu_FD0A0's `Unk_80129ED0`, each with a
  tu_10FA40 `Unk_8012D0D0`), 0x28 string tables (`GolStringTable`, `<name>.srf`), 0x29 fonts
  (`Unk_800029A8`, made by the platform's slot 14), 0x2A image sets (`Unk_80002AC8`, slot 13),
  0x5C sound banks (`Unk_80004100`, from the sound player's slot 7), seven kinds of tu_F5430
  scene elements kept in name tables (0x2B tu_FBD10, 0x2F tu_FA860, 0x36 tu_FAC90, 0x3C
  tu_FA220, 0x60 tu_FB9B0 with one tu_FC500 object, 0x3F tu_FB4B0, 0x4D tu_F9800), and twelve
  kinds of effects (0x50..0x5B; tu_F5430's `Unk_8012D934`): `token { name { kind on|off element } }`,
  effects of one name chained from the first, each switching an element found by name
  (": Unable to find effect" otherwise). After parsing it loads the files: `.emb` sets, string
  tables ("Unable to open: "), sound banks, fonts, image sets, then two element passes.
- The twelve virtuals (`vfunc1`..`vfunc12`, the interface `Unk_801299F0_Base`) run every effect
  of a name of one kind through tu_F5430's dispatchers; tu_108B60's events (`Unk_8012C960`
  family) call slots 9 and 10 with the event as the last argument.
- `func_8013038C` advances the elements (`dt` in ms, `* 0.001f` for the float ones),
  `func_801308E8`/`func_801309D4`/`func_80130A4C` draw (the cinema's `vfunc5`), `func_80130564`
  puts the scene's `Unk_8003C700` listener at the camera's node (position, up, negated
  forward, their cross product normalised). The sound player gets the listener on load
  (slot 11) and loses it on release (slot 12).
- Strings: `""` (assert), `.ceb`, `.srf`, `Unable to open: `, `: Unable to find effect`; float
  0.001f. All are literals.
- Data owned: `.rodata` the literals, two jump tables, the compiler's local copy of
  `_vt.12Unk_80001910` (`D_80129940`, static), `_vt.12Unk_801299F0` (`_vt.12Unk_801299F0`); `.data`
  `D_801481A0` (heap id, -1; then linker junk, `pad/seg3_801481A4`). The object carries every
  section now.
- Types: `include/types/unk_801299F0.h` (`Unk_801299F0`, `Unk_801299F0_Base`). Stand-ins for
  worker B's classes (only what this TU needs): `unk_801296E8.h` (tu_F5430 base),
  `unk_8012D934.h` (effect), `unk_80129AF0.h`/`unk_80129B60.h` (tu_F9800), `unk_80129BC8.h`,
  `unk_80129C10.h`, `unk_80129C98.h`, `unk_80129D10.h`, `unk_80129D60.h`, `unk_80129DA0.h`,
  `unk_80129ED0.h` (tu_FD0A0), `unk_801346BC.h` (tu_FC500).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `__12Unk_801299F0` | constructor (listener, 19 name tables, `func_8012DB5C`) | tu_88A80 | matching (alias of `__12Unk_801299F0`) | `__12Unk_801299F0` |
| `_._12Unk_801299F0` | destructor (`func_8012E22C`, name tables) | vtable | matching (alias) | `_._12Unk_801299F0` |
| `func_8012DB5C` | clears every count and pointer | ctor, `func_8012E22C` | matching | |
| `func_8012DC50` | loads a scene (platform, device, sound player, movie set, name, binary) | tu_88A80 | matching | |
| `func_8012E22C` | frees everything | dtor, `func_8012DC50` | matching | |
| `func_8012E984`..`func_8012FE28` | token readers (see Summary) | `func_8012DC50` | matching | |
| `func_8012ED88` | loads the string tables | `func_8012DC50` | matching | |
| `func_8012FFFC` | reads one effect kind | `func_8012DC50` | matching | |
| `func_8013038C` | advances the elements | tu_88A80 | matching | |
| `func_80130564` | listener from the camera | `func_80130A4C` | matching | |
| `func_801306DC` | elements' `vfunc7` (reset) | — | matching | |
| `func_8013084C` | sets the heap id | tu_885D0 | matching | |
| `func_80130858` | string table `i` (table 0 replaceable) | tu_FB4B0 | matching | |
| `func_80130888`, `func_801308A8`, `func_801308C8` | name lookups in the movie set (tu_10A650) | tu_F5430 | matching | |
| `func_801308E8`, `func_801309D4`, `func_80130A4C` | draw passes | tu_88A80 | matching | |
| `func_80130ACC`..`func_80130EE0` | `vfunc12`..`vfunc1`: run the effects of a name | vtable | matching | |
| `func_80130F34`, `func_80130F98` | tu_F9800 / tu_FB4B0 element passes after loading | `func_8012DC50` | matching | |
| `func_80131000`, `func_801310D8`, `func_801311B0`, `func_80131254` | load image sets, fonts, sound banks, `.emb` sets | `func_8012DC50` | matching | |
| `func_80131354` | whether `name`+`ext` is a file (inlined twice in `func_8012DC50`) | — | matching | |
| `func_80131400` | the compiler's local `_._12Unk_80001910` | local vtable | matching (static) | |
| `func_8013141C`..`func_801314BC` | inline accessors (emitted after the vtable) | — | matching | |

## Open questions
- `Unk_801299F0_Base`'s first argument (`void* a1`, unused here) and the effects' event type
  (`Unk_8012C960`, tu_108960's base) come from tu_108B60's two callers only.
- `GolApp::unk78` is the `GolRenderDevice*` (stored as the scene's device, `->unk8` is its
  camera): tu_88A80 casts it.

## Reported to the coordinator
- Renames: `__12Unk_801299F0 __12Unk_801299F0`, `_._12Unk_801299F0 _._12Unk_801299F0`,
  `_vt.12Unk_801299F0 _vt.12Unk_801299F0` (auto); then delete the `.set` aliases in tu_F5C80.cpp.
- Class name: tu_88A80's `Unk_8012D950` (forward declaration and `Unk_800B1C40::player`) is
  this class, `Unk_801299F0` (vtable rule).
