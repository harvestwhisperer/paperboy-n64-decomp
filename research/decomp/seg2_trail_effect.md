# src/seg2/trail_effect — TrailEffect, the effect of Master.EDB type 0x70000

## Summary
- Purpose: a list-5 resource (`TrailEffectRecord` record) driven through trail
  (`build__5TrailP11TrailParams`, `setColors__5TrailPC9ColorRGBAN21` with three colours `sTrailColor0`..`sTrailColor2`); keeps a
  ring of random offsets from name_utils's table (`randomSigned`; `nextJitter` is inlined into `refillJitter`).
- Data owned: literals, the vtable, the three colours (`static const`, after every function's literals), then a pad.
- Types: `TrailEffect` 0x20..0x28 typed (`unk20` = 50, `unk24`, `step`). Proposed (not made, other owners): `TrailEffectRecord_Item` is a pair of floats (y/z offsets: trail_effect_record stores 1.0f/0 into it) and `TrailParams::offsets`/`unk4C..unk50` the same pair type: `setup` copies both with integer `lw`/`sw` struct copies, written here through casts.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setup__11TrailEffectlP10GameObjectP12EffectRecord` | slot 6: the trail's parameters from the record (material 0 of its set, sections, width, steps, scale, the six offsets across and the pair at 0x68), `step` = 1/sections, jitter count/scale, an array of 12 bytes per section | vtable | matching | |
| `draw__11TrailEffect` | slot 4: a lightning-like arc from the owner (plus the record's offset 0x70) to its target object (`ScriptedObject::getTargetObject`): `sections` points along the line, each pushed off it at random (bytes of the shared table, scaled by sin of the phase so the middle moves most) | vtable | matching (pass 8) | |
| `refillJitter__11TrailEffect`, `nextJitter__11TrailEffect` | refill all / one random offset |  | matching |  |
| `releaseResource__11TrailEffect`..`release__11TrailEffect` | slots 12, 11, 10, 9, an empty function, slots 3, 2 | vtable | matching |  |
| destructor, constructor |  | factory | matching | `_._11TrailEffect`, `__11TrailEffect` |
| `disable__11TrailEffect`, `enable__11TrailEffect` | slots 8/7: empty | vtable | matching |  |

## Structure
Built `-O3`, the whole TU matches. Source order: `enable`, `disable`, constructor, destructor, `release` .. `releaseResource`,
`nextJitter`, `refillJitter` (the tail, reversed), then `setup` and `draw`. `setup` is in place (over the limit of 96)
because it reads the app, the record and its material set through accessors.

## Reported to the coordinator
- `sTrailColor0`..`sTrailColor2` are file-local now: `sTrailColor0`.. by the naming rule (not renamed).
