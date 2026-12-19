# Models, skeletons, animations, object databases, collision (assets pass 1, worker G)

The format sections are in `docs/resources.md` ("Models, skeletons, animations, object data, collision"); this file keeps the
proposals and open questions of assets pass 1.

## Proposals (not made)

Field names (src/include), from the readers above:
- `GolModelBase` (include/types/gol_model_base.h): `unkC`/`unk10` -> `positions`/`vertexArray`,
  `unk14` -> `faces`, `unk18` -> `facePlanes`, `unk1C` -> `commandCount`, `unk20` -> `commands`,
  `unk24` -> `boundCenter`, `unk30` -> `boundRadius`, `unk34` -> `halfExtent`, `unk40` ->
  `scale`, `unk44` -> `dirtyFlags`.
- `N64VertexArray_Vertex`: `unk0/2/4` -> `x/y/z`, `unk6` -> `flag`, `unk8/A` -> `s/t`,
  `unkC..F` -> `r g b a` (or nx ny nz for lit arrays): the `Vtx` layout.
- `GdbModelIndexArray::Indices`: `unk1..3` -> `a b c` (vertex-buffer slots).
- `CmbModelPartData`: `field20` -> `trackBase`, `field24` -> `frames`, `field26` ->
  `loopFrames`; comment that `speed` is key frames per millisecond.
- `OdbFile::animStates` -> `animStates`; `OdbRecord::pos/unk18/unk24` -> `pos/forward/up`.
- `BbbRecord::min/unkC` -> `min/max`; `BspTree_Leaf::first/unk4` -> `first/count` (as
  `SortedTreeNode` already calls them).
- Comment on `GolTransform::setRotation`: points are rotated by the conjugate of the quaternion
  (row-vector matrices).

Shared files:
- `docs/resources.md`: the sections above can be lifted; `docs/assets.md`: rows for the
  `models` and `volumes` kinds.
- `tools/assets/keywords/OBB.tsv` (context `AS`): could take the UI states 0xB7-0xCC from
  ODB.tsv; note that `gObbKeywords` gives 0x45 to both AS_ENTER and AS_EXPLODE and 0x27 to AS_A0, AS_NONE and
  AS_NONAME (ODB.tsv uses the first).
- `gol_bin.py` (optional): a way for a keyword to switch the context of the tokens inside its
  block (ODB AnimStates), so the generic dump could name the table entries.

## Open questions

- Handedness: taken as right handed (setOrientation's cross product, N64 conventions); not
  checked against a rendered frame.
- The material search order across loaded sets (see GDB); the 0x1000 opacity mapping.
- `N64Skeleton::buildScaledBoneMatrices` (scales only bone translations) has no known caller.
- 133 models have an SDB/ADB but no bone words: their skeleton animates without moving the mesh
  (attachments?); which code uses those poses is not traced.
- `OdbRecord::value` (always 0) and AS value 0xBC.
