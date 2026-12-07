# src/main/n64_display_list — N64DisplayList, a display-list buffer

## Summary
- Purpose: `N64DisplayList` (paperboy-n64 `Bowerbird`, no vtable): an F3DEX2 display list of
  `capacity` `Gfx` words, allocated from the heap `gDisplayListHeapId`; open/close (optional full sync,
  end, writeback), branch to another list, reserve space, toggle clipping.
- Data owned: `.data` `gDisplayListHeapId` (the heap id, -1 = default, set by `setHeapId__14N64DisplayListl`); `.rodata`
  the `""` assert literal, then three junk bytes (`RODATA_JUNK`, per version) and
  `pad/main_80002904`.
- Versions: identical code; the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `disableClipping__14N64DisplayList`, `enableClipping__14N64DisplayList` | `G_CLIPPING` off / on | | matching | |
| `close__14N64DisplayListl` | end the list, write back the cache | | matching | |
| `branch__14N64DisplayListP14N64DisplayList` | `gSPDisplayList` to another list | | matching | |
| `commit__14N64DisplayListl` | commit `n` reserved words | | matching | |
| `reserve__14N64DisplayListPP3GfxUl`, `clear__14N64DisplayList`, `open__14N64DisplayListlUl` | reserve, free, allocate | | matching | |
| `setHeapId__14N64DisplayListl` | set the allocation heap | | matching | |
| `_._14N64DisplayList`, `__14N64DisplayList` | destructor, constructor | | matching | |
