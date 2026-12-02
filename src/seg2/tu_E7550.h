#ifndef SRC_SEG2_TU_E7550_H
#define SRC_SEG2_TU_E7550_H

#include "common.h"
#include "types/gol_bounding_volume.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 D_801295B0;  // heap the volumes allocate from
void func_801200B0(GolBoundingVolume* self);
void func_8012016C(s32 heapId);
#ifdef __cplusplus
}
#endif

#endif
