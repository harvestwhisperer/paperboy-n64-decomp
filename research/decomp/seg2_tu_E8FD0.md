# src/seg2/tu_E8FD0 — Unk_800BCE78, the image database (.idb)

## Summary
- Purpose: `Unk_800BCE78`, a `GolNameTable` of tiled images kept in the render device's fourth
  resource list (`GolRenderDevice::unk40`: `func_8002675C` adds, `func_80026700` removes).
  `vfunc8` reads a database from a text or binary (`.idb`) file: token 0x27 and an array count,
  then per image a name and a brace block of flags (0x28 → 4, 0x29 → 8, 0x2A → 0x10, 0x2B → colour
  key 0x20 + three ints, 0x2C → a colour (`unk46`) from three ints); the image gets the name,
  the flags (+0x40 when the device's `vfunc68` says so, +0x80 for a colour key on a device with
  flag 0x200), the colours and the device. Then `func_8012110C` loads every image (`vfunc5` of
  `TiledSurface`) not loaded yet. `vfunc7` makes `count` empty images instead.
  The subclass owns the images (`vfunc4` allocates, `vfunc9` returns one): `tu_2EBF0`'s
  `Unk_80002AC8`, whose images are `Unk_80002A78`.
- Strings: `""` (assert after a failed `new`), `".idb"`.
- Data owned: `.rodata` the strings, `vfunc8`'s jump table, the compiler's local copy of
  `_vt.12Unk_80001910` (`D_800BCDC8`, the text parser, as in `tu_E7550`), `_vt.12Unk_800BCE78`
  (atlas `_vt.12Unk_800BCE78`), then junk (`pad/seg2_800BCEC8`).
- Types: `Unk_800BCE78` in `include/types/unk_800BCE78.h` (derived from `GolNameTable`, with the
  device, the list link and the count). Its fields and slots 3–9 are what `Unk_80024F30`
  (`types/render/gol_render_device.h`) models with `unkC`/`next` and pure `vfunc4`…`vfunc8`.
- Versions: identical.
- Emission: the accessors after the constructor are `inline` (deferred after the vtable, defined
  in reverse ROM order); the compiler's `_._12Unk_80001910` comes first among them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80120BF0` | `vfunc8`: read the database from a file | vtable, `Unk_80002AC8` | matching | |
| `func_80120FFC`, `func_80121004` | `vfunc6`, `vfunc5`: empty | vtable | matching | |
| `func_8012100C` | `vfunc3`: count 0, leave the device's list, empty the table | vtable, destructor, `Unk_80002AC8::vfunc3` | matching | |
| `func_80121058` | `vfunc7`: `count` empty images on a device | vtable | matching | |
| `func_8012110C` | loads every image not loaded yet | `vfunc8`, `Unk_80002AC8::vfunc6` | matching | |
| `_._12Unk_800BCE78` | destructor | vtable, `Unk_80002AC8`'s | matching | `_._12Unk_800BCE78` |
| `__12Unk_800BCE78` | constructor | `Unk_80002AC8`'s | matching | `__12Unk_800BCE78` |
| `func_80121214` | local copy of `Unk_80001910`'s implicit destructor | local vtable | matching | (static) |
| `func_80121230`…`func_80121358` | accessors: any images, find by name, count, set an image's colour key / flags / name, get/set `next` | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BCE78 -> _vt.12Unk_800BCE78`, `_._12Unk_800BCE78 -> _._12Unk_800BCE78`,
  `__12Unk_800BCE78 -> __12Unk_800BCE78`; `func_80121214` scope `static` (the compiler's local
  `_._12Unk_80001910`, like `tu_E7550`'s `func_80120B94`).
- Until the destructor is renamed, the TU defines `_._12Unk_800BCE78` as an assembler alias of
  `_._12Unk_800BCE78`, because `tu_2EBF0`'s asm destructor calls it: delete the alias with the
  rename.
- `Unk_80002AC8` (`include/types/unk_80002AC8.h`, `tu_2EBF0`) should derive from
  `Unk_800BCE78` (not `Unk_80024F30`): its `count`, slots 3/7/8 and `func_8012100C`/
  `func_8012110C` are this class's; `tu_E8FD0.h`'s two `extern "C"` declarations exist only for
  it. This is the fourth resource list's class for M2's split of `Unk_80024F30`.
