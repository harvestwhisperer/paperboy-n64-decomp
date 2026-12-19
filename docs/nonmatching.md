# Non-matching C

A function whose C does not match yet stays in the build as its asm:

```cpp
#ifdef NON_MATCHING
void Foo::func_80012345() {  // differs: s0/s1 swapped in the loop
    ...
}
#else
INCLUDE_ASM("src/main/tu_12340", func_80012345);
#endif
```

`make check-nm` compiles every file with such drafts under `-DNON_MATCHING` (objects only);
`tools/compare_func.py -D NON_MATCHING <file> <func>` compares one draft with the ROM.
`make progress` counts these functions as `draft`.

Every draft has a row in `research/nonmatching/tiers.csv` (`function,tu,tier,differs`):

| Tier | Meaning |
|---|---|
| 1 | Same instructions; only register allocation or instruction order differs |
| 2 | Small structural differences: branch layout, an instruction more or less, a different load or store sequence |
| 3 | Draft: the logic is written but differs widely or is unverified |

Phase 10 (matching) drives the tiers down; a tier-1 or tier-2 function is behaviourally the same
as the ROM, a tier-3 one may not be.

`tools/nm_rank.py` measures them: it compiles every draft, aligns it with the ROM and lists the
instructions that differ, the same with register numbers ignored, and the callees, globals and
literals only one side has (`-d FUNC` prints the aligned diff). A draft whose references differ may
behave differently from the ROM whatever its tier says. It compares sets of references: two literals
used in each other's place do not show (`drawBossOutcome__14UiRoundResults` had two y positions swapped); the
compiled `.rodata` against the ROM's does.
