# Paperboy (N64) decompilation

Work-in-progress decompilation of *Paperboy* for the Nintendo 64. One tree rebuilds two
versions byte-identically:

| Version | ROM file | sha1 |
|---|---|---|
| `us` | `baserom.z64` | `b043c47b9758fa6bb289ca7dba2068bda6cafa3a` |
| `pal` | `baserom.pal.z64` | `7db4808042b9651b47592e814ac4c125b51d4d2f` |

Status: see `docs/roadmap.md`; `make progress` reports the share of code built from C or library
source (it builds and verifies first).

## Build

Requirements: Python 3 with `splat64`, `spimdisasm`, `rabbitizer`, GNU binutils for MIPS
(`mips-linux-gnu-as`, `-ld`, `-objcopy`, `-cpp`), `wibo`, and the SN toolchain kits
(`tools/setup/setup_sn.sh`; proprietary, never committed).

```
git submodule update --init ultralib
tools/setup/setup_ultralib.sh               # the libultra archive the link uses
tools/setup/setup_sn.sh
tools/setup/setup_libmus.py                 # downloads the libmus and n_audio source
# put the ROMs (big-endian .z64) in the repo root under the names above
make split VERSION=us && make VERSION=us
make all-versions
```

ROMs are not included and must never be committed.

## Layout

- `docs/engine.md` — **start here**: how the game and its asset files work, and a first edit
- `docs/rom_layout.md` — boot, segments, sections, junk padding
- `docs/versions.md` — the versions and how they relate; related projects
- `docs/compiler.md` — SN 2.8.1, probes, the pattern log
- `docs/resources.md`, `docs/assets.md` — every asset format; converting and rebuilding the files
- `atlas/` — the symbol and TU registry (`atlas/README.md`)
- `CLAUDE.md` — project rules
