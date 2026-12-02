# TU research

| File | What | Made by |
|---|---|---|
| `<block>.spec` | the cuts applied to each coarse code block (one TU per line: id, first function, status, basis) | `tools/tu_split.py --pad-spec`, applied with `tools/tu_split.py` |
| `review_cuts.spec` | the cuts of the review pass and of the candidate resolution (one block per TU cut, its first line the TU's own start) | applied per block with `tools/tu_split.py` |
| `review/<seg>_<tu>.txt` | evidence sheet per game TU: one line per function (cut verdict, callers/callees, tables, strings, private data, identical code elsewhere) | `tools/tu_evidence.py` |
| `review/batch_<n>.md` | the review workers' reports: purpose per TU, cuts proposed and rejected, outside-scope findings | review pass (phase 5) |
| `review/candidates.md` | decisions on the TUs the review left `candidate`: cuts made and possible cuts kept in notes, with evidence | phase 5 |
| `sect_junk.tsv` | junk in `.rodata`/`.data` pads: object boundaries | `tools/sect_junk.py` |
| `scan/<tu>.tsv` | per function start: alignment in every version, `.rodata`/`.data` feasibility, junk fit, verdict | `tools/tu_scan.py` |
| `owners.tsv` | owner TU and basis of every `.rodata`/`.data`/`.bss` label | `tools/tu_owner.py` |

Method and results: `docs/rom_layout.md` (Game-code TUs, Sections per TU).
