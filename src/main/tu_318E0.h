#ifndef SRC_MAIN_TU_318E0_H
#define SRC_MAIN_TU_318E0_H

#include "common.h"
#include "PR/gbi.h"

class GolRenderDevice;
struct GolTexture;

extern "C" {
void func_80036BF4(s32);
void func_80033528(GolRenderDevice* device, Gfx** dl, GolTexture* tex);
}

#endif
