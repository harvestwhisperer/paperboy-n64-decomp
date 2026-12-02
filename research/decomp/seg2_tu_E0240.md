# src/seg2/tu_E0240 — the resource helpers of the type-0x70000 effect

## Summary
- Purpose: free functions on the object at `Unk_800CAA20::unk3C` (render platform pointer at
  0, colours at 0x118..0x123, flags at 0x124, a GolRenderDevice at 0x12C): `func_80118C3C` sets
  three colours, `func_80118A94`/`func_80118AAC` clear/set flag 2 with a value, `func_80118C74`
  builds strip indices, `func_80118AC0` interpolates a position and a colour.
- Callers: tu_E50C0, tu_90C10.
- Status: all 17 functions still asm (not reached this pass).
- Versions: identical.

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
