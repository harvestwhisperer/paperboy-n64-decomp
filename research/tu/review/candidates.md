# Candidate TUs after the review pass: decisions

The 12 `candidate` TUs left by the review pass (`batch_*.md`), plus three hidden boundaries that
`tools/sect_junk.py` found once labels running into junk were split (`tu_B00E0`, `tu_B1680`,
`tu_EDB10`) and one that moving a vtable to its methods' TU exposed (`tu_3D640`). Rule: a cut
needs section evidence (junk or zero padding that only a boundary explains, or `open+`) plus a
semantic reason with nothing against it; a cut that only semantics support is not made, and the
TU's notes keep it.

Tool changes behind these decisions:

- `tools/sect_junk.py` also finds junk that ends inside a splat label (13 labels split with
  `--apply`: vtables such as `_vt.12Unk_800B57B8`, `_vt.12Unk_800B7B50`, `_vt.12Unk_800BD560` that ran on into the next
  object), and skips real version differences (`D_80127B30`…`D_80127BCC`, 110 → 112;
  `D_800026E0`, a small-integer table).
- `tools/tu_owner.py`: a table of function pointers goes with the TU of the functions only it holds
  (a vtable is emitted with its class's methods; a constructor elsewhere only refers to it), and a
  TU change right after junk is preferred. This moved `_vt.12Unk_8012C920` to `tu_108580`, `_vt.12Unk_800B57B8` to
  `tu_9E2B0`, and the `.data` tables `D_80127950`…`D_80127974` to `tu_9FDA0`.
- `tools/tu_scan.py`: a vtable counts as used by the functions only it holds, so a cut through a
  class's vtable is infeasible.

## Cut

| TU | New TU starts at | Evidence |
|---|---|---|
| `tu_43DD0` | `readLine__13GolFileSourcelPUcUlUlPUl` | `open+` once `D_80004870` ("Error reading JAM file.") and `D_80076620` (its pointer) are labels. Left: the stream/file base class (vtable `_vt.9GolStream`, used by ~30 derived classes) ending in uncalled 0xC inline copies; right: the JAM reader, opened by its vtable `_vt.13GolFileSource`. |
| `tu_3DE40` | `func_8003DCE0` | `.data`: each object has a heap-id word set to -1 with a one-line setter called from `tu_7FE0` (`D_80074114` / `func_8003D76C` for the music player T, `D_80074120` / `func_8003DE3C` alone in its 0x10 slot for the `.mbk` bank U). Left ends in T's inline tail (inline-virtual copy `func_8003DCA4`, `func_8003DCC0`…`DCD8`). T's one read of `D_80074120` sits by its calls into U. |
| `tu_4C060` | `func_8004B770` | `.rodata` junk at 0x80005434 ("General"/"ui"/"game" of `func_8004B460` before it, "GAMEDATA" after); `.data`: the left name table ends at 0x80076D14, zeros, then the right singleton pointer `D_80076D20` alone at 0x10. Left ends with singleton S1's dtor/ctor (`_._12Unk_8004B74C`/`__12Unk_8004B74C`, `D_80076B50`); right ends with S2's (`_._12Unk_8004BA10`/`__12Unk_8004BA10`, `D_80076D20`); `func_8004B770`/`func_8004B848` work on S2's flag byte at +8. |
| `tu_BD9A0` | `func_800F5F10` | `.rodata` junk at 0x800B8B5C (us: a pointer into `tu_BFF50` code; pal: 70.0f, read by nothing): the trick/score text of `func_800F5858`/`func_800F59C4` ends an object. `func_800F5E20` is their helper; nothing in `func_800F55C0`…`func_800F5E98` calls later code. |
| `tu_3D640` | `func_8003D200` | `.rodata` junk at 0x80003D38 ("[ (looku" in pal); vtable `_vt.12Unk_80003D40` after it holds exactly `func_8003D200`…`func_8003D238` (eight 8-byte stubs). The inline copies before them end class S's object. |
| `tu_B1680` | `func_800E98E0` | junk (a stale vtable slot) after the 76-slot vtable `_vt.12Unk_800B7B50`, then "NULL" and the second 76-slot vtable `_vt.12Unk_800B7DD8`; the only start that fits. |
| `tu_EDB10` | `func_80125850` | junk after vtable `_vt.12Unk_800BD560`; vtable `_vt.12Unk_800BD7A0` after it holds exactly `func_80125850`…`func_80125870`; the only start that fits. |
| `tu_B00E0` | `func_800E9000` | junk after "-OFF" (us " Duplicate", pal "-ON", unreferenced); the right `.rodata` starts with "NULL". Left (cheat/data class, vtable `D_801284B0`) ends with uncalled inline copies (`_._12Unk_800E8FE4`, identical in 29 TUs); right: a screen class (vtable `_vt.12Unk_800B78B0`, "Paperboy"/"Papergirl"). |
| `tu_10B520` | `func_801476B0` | junk on both sides of `D_8012D000` (-1.0f), whose only user is `__12Unk_801476D4`, a constructor (base ctor, then fields, -1.0f); `func_801476B0` is the class's other method. The `.wdb` world class before them ends in its run of 0xC inline copies. |
| `tu_108960` | `func_80140830` | junk after vtable `_vt.12Unk_8012C960` (class B, `func_801406A0`…`_._12Unk_8012C960`); the next `.rodata` (0x8012C9A0, a float of `func_80140830`) starts the next object. `func_801407D4`…`func_80140824` are B's inline tail. (The junk after `_vt.12Unk_8012C920` ended `tu_108580`'s `.rodata`: that vtable holds `tu_108580`'s methods.) |
| `tu_D730` | `func_8000D150` | `open+`: the display class (vtables `_vt.12Unk_80000B78`, `_vt.12Unk_80000BF8`, ending exactly at 0x80000CE0) vs the string/8.3-name utilities ("." and "" at 0x80000CE0, then junk) and the random seed; no calls across; the utilities are called from ~40 TUs. |
| `tu_8DA0` | `_._12Unk_80000680` | `open+`: "GAMEDATA" of the free function `func_800081A0` vs the vtable `_vt.12Unk_80000680` of a small class (ctor `__12Unk_80000680`, dtor `_._12Unk_80000680`); no calls across, different callers. (The zeros after "GAMEDATA" are vtable alignment: vtables are 8-aligned.) |

## Kept whole (no section evidence)

| TU | Possible cut | Why not |
|---|---|---|
| `tu_7FE0` | `func_80007660` | the two Controller Pak character converters (used only by `tu_4A000`) have no `.rodata`/`.data`; nothing but the call graph separates them from the application object |
| `tu_8F360` | `func_800C7180` | two chunk loaders for different consumers; neither has section data |
| `tu_B38C0` | `func_800EB860` | object-list class vs scene data holder; the second part has no section data |
| `tu_E4630` | `_._12Unk_8011C2DC` | two E3380-derived dtor/ctor pairs (every other class of that family has its own padded TU); no section data |
| `tu_BD9A0` (now `tu_BE2F0`) | `_._12Unk_800F7A64` | a byte-set class shaped like `tu_B3770` (a padded object of its own, three identical functions), called only from `tu_B38C0`/`tu_8D9F0`; no section data |
