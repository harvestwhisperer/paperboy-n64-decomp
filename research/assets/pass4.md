# Assets pass 4: songs from MIDI, tracks and collision from a .glb, Blender

Goal: the four gaps pass 3 left. Rules for editing: `docs/assets.md`; formats: `docs/resources.md`.

## Blender

`tools/assets/blender_check.py` opens and exports every model set and collision mesh in Blender (5.3,
default options, custom properties on) and reads the result back. At first 1 of 40 files read as
unchanged. What Blender does, found this way:

| Blender | Effect | Answer |
|---|---|---|
| keeps vertex colours as 8-bit sRGB | levels off by 1 or 2 | triangles matched with that rounding allowed, old numbers kept (`match_triangles`, `settle`) |
| makes a bone of every skin joint | the model root, scaled 1/500, became a bone and spoilt the others' precision | the root is a joint only when a vertex needs it (none does) |
| rebuilds bones from head, tail, roll | offsets off by up to 0.3% for bones along -y | bones within 0.5% are unmoved; vertices go to bone space with the original bind pose |
| puts the model's scale into skinned vertices | another mesh space | recovered from the joints (`_same_space`) |
| samples animations at 24 fps | no key survives | curves compared, not keys (`_same_curve`); changed ones put on whole frames and thinned |
| merges keys under 0.01 frame apart | jumps (two keys on one frame, written 1/1000 apart) lost a side | written 1/50 frame apart |
| drops a face that uses another's three vertices | one side of two-sided faces gone | such faces get vertices of their own |
| exports white for some materials' colours in a mesh with opaque and blended ones; no alpha for opaque ones | colours lost | taken from the original triangles |
| may turn half-turn rotations the other way | another motion | the key is written 0.003 off; the game turns the second key round when the dot product is 0 as well (the .glb had that wrong before) |
| names second objects `.001`, untextured faces `DefaultMaterial` | unknown names | read as the plain name, and as no material |

Now all 668 read back as unchanged. `--edits` moves a vertex, adds a cube and deletes 20 faces on four
tracks and two collision meshes, and moves a vertex on four models: each changes the triangles it should and
only the GDB (and BDB); every leaf stands alone, lies inside its box and on its side of the planes.

## Tracks

The BDB can follow a mesh because its leaves share nothing: each selects its materials and loads its
vertices, and its triangles lie inside its planes. So the planes stay and only the leaves an edit touches
are written again (`_bsp.world_model`). Rebuilding all leaves of all 17 tracks draws the same triangles
leaf by leaf (`make assets-check`).

The visible lists: pairs up to 140..185 units apart (per track) are listed, pairs missing below 80 are
few; asymmetric (up to 77 entries per track), no leaf lists itself, and the order fits neither distance
nor the tree. That looks like sampled views with a draw distance. They are not recomputed, only extended:
a leaf with new geometry from everywhere within the track's longest listed distance, and pairs with
removed geometry between them. The game tests each entry's box against the frustum, so an entry too many costs a
box test. A moved vertex adds up to about 200 entries, a deletion about 300, to lists of 700 to 1,500.

## Collision

Cutting the faces down the original trees gives their leaves back exactly on the small files and all but a few on
the tracks (tolerance 1e-5 to 1e-4), which proves the model. The splitting face has the fewest cuts of
all candidates in 80 to 100% of the nodes (17 files measured) and the balance varies: a minimum over a sample, in a
face order the files do not keep. So the original trees cannot be made again.

`collision_tree` takes the cheapest of 64 candidates (6 x cuts + imbalance; more weight on balance
gives shallower but larger trees). On 12,800 segments through the 32 volumes, 5,667 of which hit, against a
search of all faces:

| | original trees | new trees |
|---|---|---|
| segments that find another face | 12 | 14 |
| nodes, 17 tracks | 35,280 | 35,651 |
| deepest path, mean and most of the 17 | 36, 44 | 35, 48 |

(The game tests whole faces at each node, so now and then a farther face of a cut pair answers first.)
The unedited files keep their trees.

## Songs

- The files have no gaps and one shape (`docs/resources.md`, BIN), so `_song.py` reads and writes all
  57 exactly. The streams' run rule was the only surprise: two equal ticks are two bytes.
- From MIDI the commands are not the original converter's (state changes before the first note that
  needs them, `Flength` for 4 or more equal lengths, default velocities), but the 57 songs take 443,319
  bytes for 446,777.
- Test (`songs._differences`): the original and the rebuilt song are interpreted over three passes of the loop;
  the same notes (tick, sample, pitch, velocity, release, envelope, pan, reverb, portamento, vibrato, sweep,
  tuning), and volume and bend at every tick. 57 of 57.
- Two things the loop needed: a note that sounds over the loop's end keeps its length (the channel's loop
  starts after it), and a pan never set before the loop stays, from the second pass on, where the loop
  left it.
- Files saved again at 480 ticks a beat (with mido) read as unchanged.

## Open

- As listed in `docs/roadmap.md` (11). No edited file was run in the game: the checks replay its
  readers, its ray test and its player.
