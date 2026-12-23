# Paperboy (N64) decompilation

Matching decompilation of *Paperboy* for the Nintendo 64. One tree rebuilds two
versions byte-identically:

| Version | ROM file | sha1 |
|---|---|---|
| `us` | `baserom.z64` | `b043c47b9758fa6bb289ca7dba2068bda6cafa3a` |
| `pal` | `baserom.pal.z64` | `7db4808042b9651b47592e814ac4c125b51d4d2f` |

## AI Disclosure

The game was 100% decompiled via Claude Opus with some human guidance and project scaffolding.

## Build

Requirements: Python 3 with pip, curl, GNU binutils for MIPS (`mips-linux-gnu-as`, `-ld`,
`-objcopy`, `-cpp`) and [wibo](https://github.com/decompals/wibo).

```
# put the ROMs (big-endian .z64) in the repo root under the names above
make setup                                  # installs what is missing, then splits the us ROM
make -j                                     # builds and verifies us
make all-versions                           # split + build + verify us and pal
```

`make setup` installs the Python packages (`tools/requirements.txt`) and runs the scripts in
`tools/setup/`: `setup_sn.sh` downloads the SN toolchain kits, `setup_libmus.py` the libmus and
n_audio source (both proprietary, never committed), and `setup_ultralib.sh` builds the libultra
archive the link uses from the ultralib submodule.

ROMs are not included and must never be committed.

## Modding

Modding is supported via the dev (basic shiftability with no code changes) and dev-qol branches.

### Modern GCC

On `dev-qol`, `make MODERN_GCC=1 [VERSION=pal]` compiles the game and every library, libultra too,
with the system's `mips-linux-gnu-gcc` and `mips-linux-gnu-g++` instead of the SN and KMC compilers.
The ROM goes to `build/<version>-modern/shift/`, next to the normal build. Run `make split` for the
version first. Tested with GCC 14.2, in mupen64plus only: not on a console yet.

## Layout

- `docs/engine.md` — **start here**: how the game and its asset files work, and a first edit
- `docs/rom_layout.md` — boot, segments, sections, junk padding
- `docs/versions.md` — the versions and how they relate; related projects
- `docs/compiler.md` — SN 2.8.1, probes, the pattern log
- `docs/resources.md`, `docs/assets.md` — every asset format; converting and rebuilding the files
- `atlas/` — the symbol and TU registry (`atlas/README.md`)
- `CLAUDE.md` — project rules
