#ifndef SRC_MAIN_N64_BILLBOARD_H
#define SRC_MAIN_N64_BILLBOARD_H

#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/scene/gol_billboard.h"

extern "C" {
// N64Billboard's quad vertex tables, by frames per row (1, 2, 3, 4).
extern Vtx gBillboardQuads1[32];
extern Vtx gBillboardQuads2[64];
extern Vtx gBillboardQuads3[96];
extern Vtx gBillboardQuads4[128];
}

#endif
