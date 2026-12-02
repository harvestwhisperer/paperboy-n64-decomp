# src/main/tu_3EE50 — Unk_80004028, a song

## Summary
- Purpose: one song of a music group (`Unk_80003EC0`, `tu_3E8E0`), 0x28 bytes (paperboy-n64
  `StructWW`): `func_8003E250(name)` loads `<name>.bin` (name up to 8 characters) in 0x1000-byte
  reads into a buffer from heap `D_80074130`; `vfunc1(loop)` starts it with `MusStartSong` at
  volume × the player's music volume (`Unk_80003BF8::unk10`, reached through the group's
  `vfunc6`); `vfunc2` stops; `vfunc3` pauses with a fade-out (volume −0x20 per audio frame,
  `Unk_80003E38::func_8003D778` waits for the audio thread); `vfunc4` resumes; `vfunc6`/`vfunc7`
  set volume and pan (0..0x100); `vfunc9` sets the tempo; `func_8003E830` stops and frees.
  Flags: 1 loaded, 2 playing, 4 looping, 8 paused.
- Strings: `".bin"` (song file suffix), `""` (assert).
- Data owned: `.rodata` the strings, the local copy of `_vt.12Unk_80000AE0` (`D_80003FA0`,
  static), `_vt.12Unk_80004028`, literals 128, 128, junk (`pad/main_80004088`); `.data`
  `D_80074130` (heap id, -1) and zeros (`pad/main_80074134`). The TU carries every section now.
- Types: `Unk_80004028` in `include/types/unk_80004028.h`; its base `Unk_80003BA0` in
  `include/types/unk_80003BF8.h`.
- Versions: identical.
- Emission: the vtables precede the literals of `vfunc7`/`vfunc6`, so `func_8003E250`,
  `vfunc9`, `func_8003E42C`, `vfunc8` are ordinary and the rest `inline`, in reverse ROM order;
  the accessors are inline in the header (defined before `Unk_80000AE0`'s implicit destructor
  is synthesised, so they come out after it). The header is included ahead of `gol_stream.h`:
  the local copy of `Unk_80000AE0`'s vtable precedes this class's in the ROM, and vtables come
  out in reverse order of class definition.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003E250` | load `<name>.bin` | `Unk_80003EC0::vfunc4` | matching | |
| `func_8003E40C` | `vfunc9(tempo)` | vtable | matching | |
| `func_8003E42C` | set heap id `D_80074130` | `tu_7FE0` | matching | |
| `func_8003E438` | `vfunc8`: empty | vtable | matching | |
| `func_8003E440`, `func_8003E4C8` | `vfunc7(pan)`, `vfunc6(volume)` | vtable | matching | |
| `func_8003E578` | `vfunc5`: playing? | vtable | matching | |
| `func_8003E584`, `func_8003E64C` | `vfunc4` resume, `vfunc3` pause (fade out) | vtable | matching | |
| `func_8003E73C`, `func_8003E788` | `vfunc2` stop, `vfunc1(loop)` start | vtable | matching | |
| `func_8003E830` | stop and free | destructor, group | matching | |
| `_._12Unk_80004028`, `__12Unk_80004028` | destructor, constructor | group | matching | |
| `func_8003E924` | local copy of `Unk_80000AE0`'s destructor | `func_8003E250` | matching (compiler-made) | |
| `func_8003E940`…`func_8003E968` | owner, loaded?, set owner, set/get next | | matching | |

## Notes
- `Unk_80003BA0::~Unk_80003BA0` is now defined in `tu_3D370` (not in class): the destructor here
  calls it out of line.
