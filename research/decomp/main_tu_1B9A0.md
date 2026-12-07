# src/main/tu_1B9A0 — TiledSurface: tile-size helpers, reset, constructor/destructor, accessors

## Summary
- Purpose: the rest of `TiledSurface` (`tu_1AA60` has the loader and the grid code): the
  power-of-two tile-size helpers, the reset, constructor and destructor, and 30 accessors.
- Strings: none. Data owned: none (the vtable is `tu_1AA60`'s: its key function is `vfunc5`).
- Types: `TiledSurface` (`include/types/surface/tiled_surface.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `pickTileSize__12TiledSurfaceUlUlUl` | tile size for what is left: power of two in [min, max] | `tu_1AA60` grid code | matching | |
| `roundUpPow2__12TiledSurfaceUl` | smallest power of two >= n | `tu_1AA60` grid code | matching | |
| `clear__12TiledSurface` | resets every field | ctor, `vfunc7` | matching | |
| `reset__12TiledSurface` | `vfunc7`: reset | vtables, subclass | matching | |
| `_._12TiledSurface` | destructor | vtable, subclass dtor | matching | |
| `__12TiledSurface` | constructor | subclass ctor (`tu_2DC10`) | matching | |
| `getColor__12TiledSurfaceP9ColorRGBA`…`setTexFlags__12TiledSurfaceUs` | accessors: `unk46` colour, tile size (r, c), flag bits (0x38), name, format, sizes, counts, `texFlags`, colour key, device | none seen in code yet | matching | |

## TU boundary
- Starts at us 0x1B9A0 (pal 0x1B9B0), right after `tu_1AA60`'s static init/fini (the compiler
  puts those last in a TU); ends at the junk pad `pad/main_8001B228`. Cut in pass 3.

## Open questions
- `unk46` (a colour, reset to opaque white) and the flag bits 0x38: no users seen yet.
