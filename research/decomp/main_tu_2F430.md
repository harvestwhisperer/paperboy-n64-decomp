# src/main/tu_2F430 — Unk_80002BC8, a material set on the device's resource list

## Summary
- Purpose: `Unk_80002BC8`, a render-device resource (seg2 base `Unk_800BD150`, vtable
  `_vt.12Unk_800BD150` in `tu_E9AE0`, a node of `GolRenderDevice`'s list 0 like `Unk_80024F30`) holding
  `count` materials (`Unk_80002C28`: a `GolMaterial` with a loaded flag, methods in
  `tu_2F700`). Slot 3 releases them, 4 unloads all, 6 allocates, 7 loads material i, 11 returns
  material i; slot 5 calls the base's `func_80121E50`.
- Data owned: `.rodata` `""` (`D_80002BC0`, literal), `_vt.12Unk_80002BC8` (`_vt.12Unk_80002BC8`, 11
  slots), the local copy of `_vt.12Unk_80002C28` (`D_80002C28`, static: 1 slot, the implicit
  destructor), then junk (`pad/main_80002C38`; us junk reads as a slot `open__9GolStreamPCcll`,
  pal junk is `\r\n` text). `.data` `D_80072C00` (`-1`): the heap the array comes from, set by
  `func_8002E874` (called from `tu_7FE0`).
- Types: `Unk_80002C28`, `Unk_800BD150` (seg2 base, modelled here: device 0xC, next 0x10,
  unk14, count 0x18; ctor `__12Unk_800BD150`) and `Unk_80002BC8` in
  `include/types/unk_80002BC8.h`.
- Versions: identical code; the junk after the element vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002E830` | slot 7: loads material i | vtable | matching | |
| `func_8002E85C` | slot 11: material i | vtable | matching | |
| `func_8002E874` | sets the heap id `D_80072C00` | `tu_7FE0` | matching | static `SetHeap` |
| `func_8002E880` | slot 3: `delete[]` the materials, then the base's slot 3 | vtable, dtor | matching | |
| `func_8002E90C` | slot 5: the base's `func_80121E50` | vtable | matching | |
| `func_8002E928` | slot 4: unloads every material | vtable | matching | |
| `func_8002E988` | slot 6: `new Unk_80002C28[count]` on heap `D_80072C00` | vtable | matching | |
| `_._12Unk_80002BC8` | destructor | vtable | NON_MATCHING tier 1 (matches; needs its rename) | `_._12Unk_80002BC8` |
| `__12Unk_80002BC8` | constructor | | matching (asm label) | `__12Unk_80002BC8` |
| `func_8002EAD8` | local copy of `Unk_80002C28`'s implicit destructor | element vtable | matching (static) | |

## Reported to the coordinator
- Renames: `_vt.12Unk_80002BC8 -> _vt.12Unk_80002BC8`, `_._12Unk_80002BC8 -> _._12Unk_80002BC8`,
  `__12Unk_80002BC8 -> __12Unk_80002BC8` (auto). Then drop the `asm(".set ...")` and the dtor's
  `#ifdef`, and the ctor's asm label.
- seg2 classes modelled here (no owner this pass): `Unk_800BD150` (tu_E9AE0). It and
  `_vt.12Unk_800BCE78`'s class (tu_E8FD0, base of `Unk_80002AC8`) are both `Unk_80024F30` nodes; once
  seg2 is decompiled they should share that base.
