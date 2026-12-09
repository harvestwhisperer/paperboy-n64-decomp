# src/seg2/trail_effect — TrailEffect, the effect of Master.EDB type 0x70000

## Summary
- Purpose: a list-5 resource (`TrailEffectRecord` record) driven through trail
  (`build__5TrailP11TrailParams`, `setColors__5TrailPC9ColorRGBAN21` with three colours `gTrailColor0`..`gTrailColor2`); keeps a
  ring of random offsets from name_utils's table (`randomSigned`, inlined twice with its own
  literals).
- Data owned: literals (`draw`'s compiled, `setup`'s in its asm), the vtable (stub after an `.align 3`), the three colours (still stubs; the last carries junk).
- Types: `TrailEffect` 0x20..0x28 typed (`unk20` = 50, `unk24`, `step`). Proposed (not made, other owners): `TrailEffectRecord_Item` is a pair of floats (y/z offsets: trail_effect_record stores 1.0f/0 into it) and `TrailParams::offsets`/`unk4C..unk50` the same pair type: `setup` copies both with integer `lw`/`sw` struct copies, written here through casts.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setup__11TrailEffectlP10GameObjectP12EffectRecord` | slot 6: the trail's parameters from the record (material 0 of its set, sections, width, steps, scale, the six offsets across and the pair at 0x68), `step` = 1/sections, jitter count/scale, an array of 12 bytes per section | vtable | NON_MATCHING tier 2 (pass 8): a register copy of the record and the literal order | |
| `draw__11TrailEffect` | slot 4: a lightning-like arc from the owner (plus the record's offset 0x70) to its target object (`ScriptedObject::getTargetObject`): `sections` points along the line, each pushed off it at random (bytes of the shared table, scaled by sin of the phase so the middle moves most) | vtable | matching (pass 8) | |
| `refillJitter__11TrailEffect`, `nextJitter__11TrailEffect` | refill all / one random offset |  | matching |  |
| `releaseResource__11TrailEffect`..`release__11TrailEffect` | slots 12, 11, 10, 9, an empty function, slots 3, 2 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._11TrailEffect`, `__11TrailEffect` |
| `disable__11TrailEffect`, `enable__11TrailEffect` | slots 8/7: empty | vtable | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
