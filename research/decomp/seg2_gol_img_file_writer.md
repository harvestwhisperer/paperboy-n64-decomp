# src/seg2/gol_img_file_writer — GolImgFileWriter (an image-file writer base) and a colour class

## Summary
- Purpose: `GolImgFileWriter`, a `GolImgFile` whose `vfunc3` opens the named file for writing
  (`GolStream::open(path, 5, 0x1000)`; the base opens with 2, 0x2000 and reads the header),
  appending the extension `vfunc5` gives when the name has no dot, and keeps the path
  (`0x5B0`); `vfunc4` frees the path and closes the file. It makes `vfunc5` pure again and adds a
  pure `vfunc10`: an abstract writer. No subclass or constructor call is in the ROM.
  Then `PackedColor`, a 4-byte RGBA colour class with a constructor (opaque white) and a
  by-value setter, used by seg3 (`movie`, `world`, `directional_light`, `movie_light_event`).
- Strings: `""` (assert), `"\nFile: "` (open-error message: `errorMessage(err)`, this, the path).
- Data owned: `.rodata` the strings, `_vt.16GolImgFileWriter` (atlas `_vt.16GolImgFileWriter`, 0x58), then junk
  (`pad/seg2_800BCF38`).
- Types: `GolImgFileWriter`, `PackedColor` in `include/types/gol_img_file_writer.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `open__16GolImgFileWriterPCc` | `vfunc3`: open for writing (adds the extension) | vtable | matching | |
| `close__16GolImgFileWriter` | `vfunc4`: free the path, close | vtable, destructor | matching | |
| `_._16GolImgFileWriter` | destructor | vtable | matching | `_._16GolImgFileWriter` |
| `__16GolImgFileWriter` | constructor | | matching | `__16GolImgFileWriter` |
| `set__11PackedColorT0` | `PackedColor`: set from a colour passed by value | seg3 | matching | |
| `__11PackedColor` | `PackedColor` constructor (255, 255, 255, 255) | seg3 | matching | `__11PackedColor` |

## Reported to the coordinator
- Renames (auto): `_vt.16GolImgFileWriter -> _vt.16GolImgFileWriter`, `_._16GolImgFileWriter -> _._16GolImgFileWriter`
  (the compiler emits both under these names already; nothing else references them),
  `__16GolImgFileWriter -> __16GolImgFileWriter`, `__11PackedColor -> __11PackedColor` (asm labels keep the
  atlas names until then).
