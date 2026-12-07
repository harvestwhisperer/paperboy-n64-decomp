#ifndef UNK_80147E30_H
#define UNK_80147E30_H

#include "common.h"

struct GolModelMaterialTable;

// seg3 (tu_110160): a keyframe track of a .maf resource (0x18 bytes). Stand-in for tu_110160's
// owner: only what tu_10B520 uses.
struct Unk_80147E30 {
    /* 0x00 */ GolModelMaterialTable* target;
    /* 0x04 */ u16 frame;
    /* 0x06 */ u8 pad6[0xE];
    /* 0x14 */ u32 flags;

    // binds the track to `target` from `frame`; flags 4: loop (`loop`), 2: bound
    void func_80148024(GolModelMaterialTable* target, s32 frame, s32 loop) asm("func_80148024");
};
SIZE_ASSERT(Unk_80147E30, 0x18);

#endif
