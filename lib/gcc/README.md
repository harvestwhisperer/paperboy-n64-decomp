# libgcc (GCC 2.8.1)

`src/libgcc2.c` is the part of GCC 2.8.1's `libgcc2.c` the game links, with the `longlong.h`
macros it needs on MIPS (C `udiv_qrnnd`, so `UDIV_NEEDS_NORMALIZATION` is 1; 2.8.1's `umul_ppmm`
with `=l`/`=h` constraints). One object per member, each built with its `-DL_<member>`:

| Object | Function | `us` ROM |
|---|---|---|
| `_divdi3` | `__divdi3` (own static `__clz_tab`, inlined `__udivmoddi4`) | 0x63EA0 |
| `_udivdi3` | `__udivdi3` | 0x64490 |
| `_umoddi3` | `__umoddi3` | 0x64A20 |
| `_op_vnew` | `__builtin_vec_new` (`operator new[]`) | 0x64F20 |
| `_op_vdel` | `__builtin_vec_delete` (`operator delete[]`) | 0x64F40 |

Each object is a `c` TU built from a two-line wrapper (`src/_<member>.c`: `#define L_<member>`,
`#include "libgcc2.c"`), as GCC builds its members. Compiled with the game's compiler (SN 2.8.1
`cc1n64 -O2 -G0`), every function and `__clz_tab` match the ROM word for word; each object ends in
junk up to its 0x10 boundary (`pad/` pieces). `__builtin_new` and `__builtin_delete` are the
game's own (its heap, in game code `heap_pool_global`), not libgcc's: the members' relocations name them.
