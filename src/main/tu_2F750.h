#ifndef SRC_MAIN_TU_2F750_H
#define SRC_MAIN_TU_2F750_H

#include "common.h"
#include "types/unk_80002C58.h"

extern "C" {
extern const char D_80002C40[];  // "": a literal the ROM places before the float literals of earlier functions
// Unk_80002C58's slot 9: sets up `type` vertices (1 Unk_80003460, 2 Unk_80003840,
// 3 Unk_800038F0), materials and the command list.
void func_80030510(Unk_80002C58* self, GolRenderDevice* ctx, u16 type, s32 vertexCount,
                   s32 faceCount, u32 commandCount, u32 materialCount);
}

#endif
