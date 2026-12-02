# Per-TU research notes

One file per TU, `research/decomp/<seg>_<tu>.md` (`main_tu_D2C0.md`), written by whoever
decompiles it:

```markdown
# src/<seg>/<tu> — <one-line purpose>

## Summary
- Purpose: what the TU does, in a few bullets.
- Strings: quoted strings it owns or uses, and what they show.
- Data owned: .rodata/.data/.bss labels, what they hold.
- Types: classes/structs defined or extended (include/types/<topic>.h).
- Versions: differences per version (also docs/version_diffs.md).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80012345` | behaviour | callers | matching / NON_MATCHING tier N: what differs | `Thing::Verb` (tentative: evidence) |

## Open questions
- Unknown fields, suspected bugs (also docs/game_bugs.md), names that need more evidence.

## Reported to the coordinator
- Renames: `old -> new` (status, evidence).
- Layout changes to types another TU owns: `Type.field` (evidence).
```

Pass plans and worker briefs: `pass<N>.md`.
