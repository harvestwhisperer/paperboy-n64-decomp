# src/main/tu_2F750 — Unk_80002C58 (a vertex-array model) and textured-quad drawing

## Summary
- Purpose: `Unk_80002C58`, a `GolModelBase` drawn from one vertex array (`vertices`, also
  stored in `GolModelBase::unkC`): slots 4/5/6 read an `Unk_80003460` / `Unk_80002B30` /
  `Unk_80003840` from the model file (parse error 0x12 if one exists), slot 9 creates one of
  type 1/2/3 (`Unk_80003460`, `Unk_80003840`, `Unk_800038F0`) with materials and a command
  list, slot 10 frees it. `dlSize`/`maxDlSize` count the display-list commands the command
  list needs (words with bits 28-30: 0 triangles, 1 strip of n, 4 material (35), 5, 6 end).
  The first six functions turn the command list into a display list (`N64RenderContext` calls
  them): a modelview matrix, then per command `gSPVertex` (0: start, slot, count), triangles
  (1: one `G_TRI1` for an odd count, then index pairs already laid out as `G_TRI2` words shifted
  right one bit, written as one 64-bit shift), a material (4, `N64RenderContext::func_80034F64`),
  a bone matrix (5), end (6). Variants: plain (`func_8002EB50`), texture-scrolled
  (`func_8002EE10`: `gSPModifyVertex` ST per loaded vertex, offset by the scroll scaled 127 x 32
  and shifted to the texture's size), skinned (`func_8002F21C`; `func_8002F530` also loads a
  projection matrix per bone), skinned and scrolled (`func_8002F868`), one BSP node's run
  (`func_8002FCB4`, `Unk_8011DC28_Node::first/count`). `func_8002FF7C` runs the command list on
  the render context instead (software path: `func_800341F0` etc.).
- Data owned: `.rodata` `""` (`D_80002C40`, kept as a stub: the ROM has it before the float
  literals 127/32 of `func_8002EE10`/`func_8002F868`, which C cannot reproduce while those are
  earlier functions), the literals, `_vt.12Unk_80002C58` (17 slots; the 18th-looking word in us
  is junk, pal has the same layout: `pad/main_80002CE8`).
- Types: `Unk_80002C58` (`vertices` is an `Unk_80003978`, the base of all four vertex arrays), `Unk_800300CC` in
  `include/types/unk_80002C58.h`; `Unk_8011DC28_Node::first/count`, `Unk_80033FD8_Batch::material`
  (`include/types/render/gol_render_device.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8002EB50` | display list of the command list, with matrix `m` | NON_MATCHING tier 2 (registers, schedule) |
| `func_8002EE10` | the same with the texture scrolled by (s, t) | NON_MATCHING tier 3 (registers, frame) |
| `func_8002F21C` | skinned: bone commands load bone matrices | NON_MATCHING tier 2 |
| `func_8002F530` | skinned, a second (projection) matrix per bone | NON_MATCHING tier 2 |
| `func_8002F868` | skinned and scrolled | NON_MATCHING tier 3 |
| `func_8002FCB4` | one BSP node's run of the command list | NON_MATCHING tier 2 |
| `func_8002FF7C` | runs the command list on the render context | NON_MATCHING tier 2 (a case constant hoisted) |
| `func_800300CC` | largest display-list size over a set's used entries | NON_MATCHING tier 1 |
| `func_800301C4` | display-list size of the command list | NON_MATCHING tier 1 |
| `func_80030280`/`func_80030334`/`func_800303E8` | slots 6/5/4: read a vertex array | matching |
| `func_8003049C` | slot 10: free the vertex array, then the base's | matching |
| `func_80030510` | slot 9: set up an empty model (materials, vertex array of `type`, faces, commands) | matching |
| `func_80030690` | slot 8: load, then bounds and `dlSize` | matching |
| `_._12Unk_80002C58` | destructor | NON_MATCHING tier 1 (matches; rename pending) |
| `__12Unk_80002C58` | constructor | matching (asm label) |
| `func_800307C8`/`func_800307D4`/`func_800307E0` | accessors | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_80002C58 -> _vt.12Unk_80002C58`, `_._12Unk_80002C58 -> _._12Unk_80002C58`,
  `__12Unk_80002C58 -> __12Unk_80002C58`; then drop the aliases and the dtor's `#ifdef`.
- `GolModelBase::vfunc9` takes `(GolRenderDevice*, u16 type, s32 vertexCount, s32 faceCount,
  u32 commandCount, u32 materialCount)` (`func_80030510`, written as a free function).
