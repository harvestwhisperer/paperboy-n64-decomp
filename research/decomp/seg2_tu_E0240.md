# src/seg2/tu_E0240 — a trail (Unk_80119048)

## Summary
- Purpose: `Unk_80119048` (0x134 bytes, no vtable; constructor `__12Unk_80119048`, built by
  tu_90C10's `func_800CA1E0`, deleted by `func_800CA1B4`): a ribbon trail behind a moving
  owner, kept as the object at `Unk_800CAA20::unk3C` of the type-0x70000 effects
  (`Unk_800BCA78`, tu_E50C0). `func_80117E60` builds an `Unk_80002C58` model from the
  platform (`Unk_80003278::vfunc5`, given back with `vfunc18` in `func_80118E6C`) sized for
  `sections * steps` rows of `width` points (`Unk_80119048_Params`, `Unk_800BCA78::params`);
  `func_80118058` starts it at a point and direction; `func_80118DD8` adds a straight segment,
  `func_801185F4` a curved one (quadratic: `func_80118AC0` interpolates point and colour; the
  control point is pushed sideways and up by `unk130`/`unk12C`); `func_801181C4` writes a row of
  vertices (offsets per point, `jitter` while flag 2), `func_80118C74` the strip indices,
  `func_80118458` the command words of a batch (load 0x0, strip 0x1, start 0x4, end 0x6);
  `func_80118D38` ends it (flag 1), `func_80118BFC` draws it once ended.
- Strings: none. Data: `.rodata` the floats of `func_80117E60`, `{0, 0, 1}` (the up vector of
  `func_80118058`, a local aggregate), 0.5 (`func_801185F4`), then junk.
- Types: `Unk_80119048`, `Unk_80119048_Params` in `include/types/unk_80119048.h`;
  `Unk_800BCA78::params` is an `Unk_80119048_Params`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80117E60` | build from params | NON_MATCHING tier 1 |
| `func_80118058` | start | NON_MATCHING tier 2 |
| `func_801181C4` | write a row | NON_MATCHING tier 2 |
| `func_80118458` | close a batch | NON_MATCHING tier 2 |
| `func_801185F4` | curved segment | NON_MATCHING tier 3 |
| `func_80118A94`, `func_80118AAC` | clear / set the jitter table | matching |
| `func_80118AC0` | interpolate point and colour | matching |
| `func_80118BFC` | draw | matching |
| `func_80118C3C` | set the three colours | matching |
| `func_80118C74` | strip indices | NON_MATCHING tier 2 |
| `func_80118D38` | end | matching |
| `func_80118DD8` | straight segment | matching |
| `func_80118E6C`, `func_80118F60` | release / clear | matching |
| `_._12Unk_80119048` | destructor | matching (alias) |
| `__12Unk_80119048` | constructor | matching |

## Reported to the coordinator
- Renames: `_._12Unk_80119048 -> _._12Unk_80119048`, `__12Unk_80119048 -> __12Unk_80119048` (auto).
