# src/main/tu_38440 — Unk_80003140, a hierarchy of GolTransform nodes

## Summary
- Purpose: `Unk_80003140` (vtable `_vt.12Unk_80003140`), a subclass of the seg2 resource class
  `Unk_800BD420` (`tu_ECC20`: a `GolNameTable` with three words; `unk10` is the node count). It
  owns an array of `unk10` `GolTransform`s (`nodes`, allocated with `new[]` under the TU's heap
  id `D_80072C70`), computes their world matrices from a root matrix (`func_8000DAC4`, the
  affine 4×4 product in `tu_E2C0`, child world = local × parent world), and writes one RSP `Mtx`
  per node (libultra `guMtxF2L`, inlined). A skeleton for drawing a model's parts: the render
  context (`tu_318E0`) calls `func_80037840`/`func_800379A0`, the platform factory
  `Unk_80003278::vfunc6` (`tu_39890`) creates it, `vfunc19` destroys it.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""`, two `65536.0f`, the vtable, two `1.0f`. `.data` `D_80072C70`
  (heap id, `-1`; stays asm).
- Types: `Unk_800BD420` and `Unk_80003140` in `include/types/scene/unk_80003140.h`;
  `func_8000DAC4` declared in `src/main/tu_E2C0.h`.
- Versions: identical.
- Emission: everything is ordinary in source order; the destructor is declared first, so it is
  the key function and the compiler emits no vtable here while the destructor stays asm. The
  vtable stub sits between `vfunc10` and `vfunc9` (whose `1.0f` literals follow it).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80037840` | world matrices from `root`, one `Mtx` per node | `tu_318E0` | NON_MATCHING tier 2 | |
| `func_800379A0` | same, root applied after scaling each node's translation | `tu_318E0` | NON_MATCHING tier 2 | |
| `func_80037C08` | set the heap id | `tu_7FE0` | matching | |
| `func_80037C14` | `vfunc8`: index of a node | vtable | matching | |
| `func_80037C4C` | `vfunc12`: empty | vtable | matching | |
| `func_80037C54` | `vfunc11`: a node's world matrix as 4×3 | vtable | matching | |
| `func_80037CCC` | `vfunc10`: world matrices from a 4×4 root | vtable | NON_MATCHING tier 2 | |
| `func_80037D54` | `vfunc9`: 4×3 root (identity if NULL) → `vfunc10` | vtable | matching | |
| `func_80037E3C` | `vfunc7`: node by index | vtable | matching | |
| `func_80037E54` | `vfunc4`: allocate the nodes | vtable | NON_MATCHING tier 1 (literal order) | |
| `func_80037F04` | `vfunc3`: free the nodes, then the base's `vfunc3` | vtable | matching | |
| `_._12Unk_80003140` | destructor | vtable | NON_MATCHING tier 1 (rename pending) | `_._12Unk_80003140` |
| `__12Unk_80003140` | constructor | `tu_39890`, `tu_3C030` | NON_MATCHING tier 1 (vtable rename pending) | `__12Unk_80003140` |
| `func_80037FC4` | the node array | | matching | |

## Open questions
- Pass 3: `GolTransform`'s matrices are `Mat4f local` (0x10) and `Mat4f world` (0x50); the
  inner loops of `func_80037840` now index `node + i*16 + j*8 + 0x50` as the ROM does. What is
  left: the ROM keeps `&node->local`/`&node->world` as induction pointers and loads the parent
  straight into the argument register (`bnez` to the `+0x50` arm, the root arm behind a `j`).
- Is `Unk_800BD420` the same class as `Unk_80024F30` (`gol_render_device.h`, the entries of
  `GolRenderDevice`'s resource lists)? Both are a `GolNameTable` with words at 0xC/0x10.

## Reported to the coordinator
- Renames: `_vt.12Unk_80003140 _vt.12Unk_80003140`, `_._12Unk_80003140 _._12Unk_80003140`,
  `__12Unk_80003140 __12Unk_80003140` (auto: the class's vtable, destructor, constructor).
- `GolTransform`: `unk10..unk4C` → `f32 local[4][4]`, `unk50..unk8C` → `f32 world[4][4]`.
