# src/seg2/material_key — MaterialKey, a named material and a value

## Summary
- Purpose: `MaterialKey`, an 8-byte pair: a `GolMaterial*` looked up by name in the render
  device's material list (`GolRenderDevice::findMaterial__15GolRenderDevicePCc`) and a number. seg3's
  `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser` (`material_anim`) reads an array of them from a file: `new[]` with this
  constructor, then `setByName__11MaterialKeyP15GolRenderDevicePCcl(device, name, readInt())` per entry.
- Strings: `"Unable to find named material: "` (copied into a local buffer, the name appended,
  then `__assert("")`: the message is built but never passed), `""`.
- Data owned: `.rodata` the two strings (`D_800BCF40`, `D_800BCF60`), the rest of the word after
  `""` (`RODATA_JUNK`, differs in pal), then junk (`pad/seg2_800BCF64`).
- Types: `MaterialKey` in `include/types/material_key.h` (no vtable: named after its
  constructor).
- Versions: identical code; the junk after `""` differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `clear__11MaterialKey` | clears both fields | | matching | |
| `setByName__11MaterialKeyP15GolRenderDevicePCcl` | looks the material up by name (asserts when missing), stores the value | seg3 `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser` | matching | |
| `__11MaterialKey` | constructor | seg3 `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser` (`new[]`) | matching | `__11MaterialKey` |

## Reported to the coordinator
- Rename: `__11MaterialKey -> __11MaterialKey` (auto; constructor: returns `this`, run by
  `__builtin_vec_new`'s loop in `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser`). The C++ keeps the atlas name through an asm
  label until then.
