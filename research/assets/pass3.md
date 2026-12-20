# Assets pass 3: the model formats, cinema worlds and audio banks rebuilt

Goal: what pass 2 left. Every converted form of a token file or bank now builds the file back,
byte-identical when unedited (`make assets-check`).

## The token compiler

Rules: `docs/resources.md` ("The original compiler"); code: `gol_bin.compile_tokens`, `STRUCTS`. How
they were found:
- Struct definitions are the same in every file of a format; only their order varies.
- Matching is a stream over all structs, not per field. FTROOF.GDB gave the failure rule: its
  vertices do not fit (s or t beyond 8), and the colour after them is `38 (34 5 255)` when s
  failed, `(38 34 5) 255` when t did. Flushing the failing token with the rest explains both,
  and all 615 GDBs.
- The definition's place is before the run of equal units before the first use, not one unit
  before it (BDB: `D1 repeat D0 S1 S1 S0`); MDB/TDB could not tell the two apart.
- SORCAR.ADB is the one file that bounds `n8` at -1: `0.25 -1 -0.65625 -0.01` is not a rotation
  struct. The offset may have been just under -1 before `q5` cut it; no file has an `n8` of
  -127, so an open bound fits everything.

## Models

- JSON exact for GDB, SDB, ADB, ODB (`_model.write_*`). The ADB's arrays follow from the keys per
  bone but for 17 files whose sharing was decided before rounding (`rotAt`/`posAt`).
- The game's reading differs from the files' numbers in two places, so the JSON has the files' and
  the .glb the game's: rotations lose a unit to truncation, and `n8` offsets are read unsigned (9
  files; the writer repeats that only under `animationData.negativeBytes`, and an imported edit
  writes the numbers the game plays now).
- `write_adb` negates a rotation with a component of -1: that byte does not exist, and the key
  would fall into the offsets' 1/32 steps.
- The exporter's vertex batching is not recovered: 610 of 615 GDBs load each vertex once, in
  order, but the order inside a batch is not the faces' first use. `_import_glb.build_mesh` is
  greedy. Forced over all the models it gives 171,946 vertices for 168,878, 24,420 commands for
  27,214, 3.01 MB for 3.03.

Checks: `rebuild.py models --check` reads every .glb back: nothing may count as edited; the mesh
built anew must draw the same triangles (s16 positions, s10.5 st, colours, bones, materials); the
keys built anew must give the same values at every frame (2/127 for rotations, 1/32 for offsets).
Edits tried on copies: a moved vertex, a moved bone, a changed key, an added triangle, a moved ODB
record (each changed only its file, and only that element); f32 noise on every vector, extras removed, an
armature node put in and materials renamed `.001` (nothing counted as edited); a track model
(refused).

## Banks

- PTR/WBK layout: `_vadpcm.build_bank`; BFX: `sfx.write_bfx` (the byte before an odd-sized bank's
  wave table is the effect count's low byte, in all 13).
- The encoder (`_vadpcm.encode_many`) tries every predictor and scale per frame with the decoder's
  arithmetic. With the original codebook it gives back the decoded sound exactly except near
  peaks the decoder clips; not the original bytes (several encodings give the same samples).
- `_vadpcm.design`: codebooks for new sounds; 27 to 50 dB on ten of the game's sounds.

## Open

- As listed in `docs/roadmap.md` (11).
- No edited file was run in the game: the checks are the round trips, the readers' replay and the
  archive's packing.
