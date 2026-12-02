# TU research

| File | What | Made by |
|---|---|---|
| `<block>.spec` | the cuts applied to each coarse code block (one TU per line: id, first function, status, basis) | `tools/tu_split.py --pad-spec`, applied with `tools/tu_split.py` |
| `scan/<tu>.tsv` | per function start: alignment in every version, `.rodata`/`.data` feasibility, verdict | `tools/tu_scan.py` |
| `owners.tsv` | owner TU and basis of every `.rodata`/`.data`/`.bss` label | `tools/tu_owner.py` |

Method and results: `docs/rom_layout.md` (Game-code TUs, Sections per TU).
