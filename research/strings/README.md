# String survey (phase 0)

Printable runs of 6+ characters ending in NUL in the code segments (ROM 0x1060 to the archive),
both versions.

- 1084 strings in each version. The differences are junk-pad contents and one PAL addition,
  `INSERT CONTROLLER%CPAK NOW`.
- No `__FILE__` paths, build dates, compiler or SDK version strings in code. The microcode string
  `RSP Gfx ucode F3DEX.NoN   fifo 2.08  Yoshitaka Yasumoto 1999 Nintendo.` is in main `.data`.
- Error reporting: `%s,\nfile %s, line %d, (%s)` with `Invalid error condition`,
  `Assertion Failed`, ... (main `.rodata` 0x10A0); I/O error tables (`File not found`, ...,
  0x528E) and a parser's (`Expected left curly`, ..., 0x569C).
- File names: `game.jam`, `GAMEDATA\AUDIO\AUDION64`, `genmidi.ptr`/`genmidi.wbk` (libmus-style
  bank names), `LEVELS\%s.scb`, `*.UDB`, `*.CDB`, `*.LDB`/`*.LDF`, `*.HLB`, `*.mdf`, `Master.EDB`.
- Script vocabulary in seg2 `.rodata` (0x7AA80–0x7C2A4): `VAR_*`, `S_*` (sounds), `AS_*`
  (animation states), `MS_*` (motion states), `EV_*` (events).
- Junk pads hold source text: `#incTITLES`, `double  ceil(`, `\base\\`, `\common.`,
  `float co`, `[ (looku`. Fragments of the developers' headers, useful for names later.
