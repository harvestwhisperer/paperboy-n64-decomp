# src/seg2/tu_E1460 — Effect, the base of the Master.EDB effects

## Summary
- Purpose: the base class of the seven effect classes `EffectMaster::create__12EffectMasterPCcP10GameObject` makes from
  Master.EDB records (types 0x10000..0x70000). Derives from tu_DBDA0's `Visual` (one
  word, then the vptr; S3's TU: defined here in `include/types/visual.h` so the family
  builds). The base's `unk0` holds the effect's current resource handle (`Unk_800CAA20*`,
  set by slot 11, cleared by slot 12, which also tells the master).
- Fields: `next` (effects of one owner form a list; slots 3/4 pass on down it), `owner`
  (`Effect_Owner`, the world entity that made it), `record`, `type`, `priority` (s8,
  orders the slots of a `EffectResourceList` list), `unk1C` (on/off: slots 9/10).
- Data owned: `.rodata` vtable `_vt.6Effect` (12 slots; the word after it is junk).
- Types: `include/types/effect.h`, `visual.h`, `unk_800BC6D0_owner.h`.
- Emission: the ROM has the overridden slots first (12, 11, 10, 9, 4, 3, 2, 6), the vtable,
  then destructor, constructor, accessors, slots 8 and 7: the inline tail of a class whose
  vtable is emitted here. Until the renames, `#pragma interface` keeps the vtable asm and
  every body is ordinary, in ROM order.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `releaseResource__6Effect` | slot 12: tells the master (`onResourceReleased__12EffectMasterP6Effect`), clears the handle | slot 3/11 | matching |  |
| `takeResource__6EffectP12Unk_800CAA20` | slot 11: sets the handle; runs slot 12 when off | subclasses | matching |  |
| `deactivate__6Effect`, `activate__6Effect` | slots 10/9: clear/set `unk1C` |  | matching |  |
| `draw__6Effect` | slot 4: passes on to `next` |  | matching |  |
| `update__6Effectl` | slot 3 (dt): passes on, then starts/stops against the master |  | matching |  |
| `release__6Effect` | slot 2: the base's |  | matching |  |
| `setup__6EffectlP10GameObjectP12EffectRecord` | slot 6 (type, owner, record): stores them, base slot 1 | factory | matching |  |
| `_._6Effect`, `__6Effect` | destructor, constructor | subclasses | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._6Effect`, `__6Effect` |
| `getPriority__6Effect`..`getRecord__6Effect` | accessors (priority, on-and-active, active, on, next, record) | none (inline tail) | matching |  |
| `disable__6Effect`, `enable__6Effect` | slots 8/7: empty |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
