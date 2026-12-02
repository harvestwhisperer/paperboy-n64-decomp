# src/main/tu_3D5E0 — MusicGroupState, the abstract music group base

## Summary
- Purpose: the base of the music group object (`Unk_80003EC0`, `tu_3E8E0`): one word at 0x00,
  a vtable of six pure virtuals after the destructor. `MusicGroupState` is paperboy-n64's
  behaviour name (atlas `tentative`).
- Data owned: `.rodata` `_vt.15MusicGroupState`.
- Types: `MusicGroupState` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._15MusicGroupState` | destructor (empty) | subclass destructor | matching | |
| `__15MusicGroupState` | constructor: `unk0 = 0` | subclass constructor | matching | |
| `func_8003CA28` | returns `unk0` | | matching | |
