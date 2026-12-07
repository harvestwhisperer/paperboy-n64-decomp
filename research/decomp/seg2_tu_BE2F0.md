# src/seg2/tu_BE2F0 — the route: houses, subscriptions, delivery statistics

## Summary
- Purpose: `Unk_800F7678` (one instance `D_80128720`, 0xB28 bytes): 32 houses
  (`Unk_800F7678_Entry`, 0x54 bytes), `count` of them on the route in `order`, and the
  statistics made from them when `dirty` (total, subscribers, delivered, delivered
  subscribers, damaged; `subPct` delivered subscribers in percent, `pct` subscribers in
  percent). At the end of a route (`func_800F6D74`) houses become subscribers' by the
  `thresholds`; subscriptions are saved/loaded through a word table (bit 30, bit 31 marks
  the word). `func_800F785C` reads `levels\<name>.scb` (through tu_8F360's
  `func_800C7180`). A house: subscriber, delivered, bonus, damaged, in use, two object lists
  (tu_BD9A0 adds), keys (description name + `unk64` of the object, joined by
  `func_800F6898`), a name. `func_800F5FD0` is the "shown today" test tu_BD9A0's
  `func_800F5CF8` has inlined.
- Also `Unk_800F7A64`, a set of bytes (count + array; used by tu_B38C0), at the end
  (`_._12Unk_800F7A64`..`func_800F7B38`): the review's possible cut before `_._12Unk_800F7A64` has no
  new evidence here (no data of its own, no pad).
- Strings: "levels\\" (in `func_800F785C`'s asm), ".scb" (`D_800B8B68`, `INCLUDE_RODATA`,
  named from C as `extern`; the junk after it stays in the stub).
- Types: `include/types/unk_800F7678.h` (route, house, key, byte set).
- Versions: none.

## Functions (ROM order)
41 matching, 18 `NON_MATCHING` (tiers in `research/nonmatching/tiers.csv`). The destructors
`_._18Unk_800F7678_Entry`, `_._12Unk_800F7678`, `_._12Unk_800F7A64` build under their mangled names with
aliases (renames pending in the atlas notes).

| Function | What |
|---|---|
| `func_800F5F10` | route index of a house (free function) |
| `func_800F5F3C` | house has key |
| `func_800F5FD0`, `func_800F6040` | shown-today tests |
| `func_800F60BC`..`func_800F6974` | house: first object, name, subscriber, messages 0x4C/0x4D/0x49 (damaged, player vfunc43 0x29), player sound 0xF0, rank, variables, materials, empty, remove, keys, release, join |
| `_._18Unk_800F7678_Entry`, `func_800F69CC` | house destructor, constructor |
| `func_800F6A30`..`func_800F7344` | route statistics, end of route, thresholds, searches, subscriptions save/load |
| `func_800F7508`..`func_800F785C` | object leaves/joins a house, new house, house by index, remove, count, release, join all, read `.scb` |
| `_._12Unk_800F7678`, `__12Unk_800F7678` | route destructor, constructor |
| `_._12Unk_800F7A64`..`func_800F7B38` | byte set |

## Reported to the coordinator
- Renames: `_._18Unk_800F7678_Entry -> _._18Unk_800F7678_Entry`, `_._12Unk_800F7678 -> _._12Unk_800F7678`,
  `_._12Unk_800F7A64 -> _._12Unk_800F7A64` (auto), then drop the aliases.
- `Unk_800E3F40` (`D_801282B0`, tu_A80B0) has a `u8` at 0x2C (saved houses) and a word at
  0x63C (written through `pad0`/`pad64` here).
- The player's vfunc43/vfunc44 take an `s32` (sound/effect id): called through a cast to
  `Unk_800B8BC8` here (`Unk_80128FD8_Base::vfunc43()` has no parameter in game.h).
