# Phase 10, pass 20: the last three drafts

Targets: `showCodes`, `updateMarkerKeys` and `Collision_PushApart`, open since pass 13 to 17 (one session, no workers).

## Result
All three match in both versions: every game function is C++, with no `NON_MATCHING` draft left.

| Function | What was missing |
|---|---|
| `showCodes__10CheatCodes` | a `do { } while (0)` around the first item's block and around the loop's body: loop weight, so register priority |
| `updateMarkerKeys` | the search is an inline helper shared with `findNearestShown`, with the -1 as its argument, the count in a local and a note before the store |
| `Collision_PushApart` | the test with two equal arms compares two sums of products (`push . normal` against the relative speed along the normal) |

`cheat_codes`' literals come from its object now: `RODATA_JUNK` after the last one and the pad `pad/seg2_800B7888`.

### Wording the ROM can't confirm
- `Collision_PushApart`: the vectors of the deleted comparison, and its sense.
- `updateMarkerKeys`: the condition of the assertion, the helper's name.
- `showCodes`: whether the extra level is a macro or a loop left by `break`.

### Method
- Compute the allocator's priorities from the `-dl` dump first, then try only the nestings that can give the order.
- For wide searches: cut the preprocessed file down to the function and the inlines it needs, compile in parallel, and compare the assembly with that of a
  known match (140 variants a second against one).
