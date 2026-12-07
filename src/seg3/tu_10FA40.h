#ifndef SRC_SEG3_TU_10FA40_H
#define SRC_SEG3_TU_10FA40_H

#include "common.h"

extern "C" {
extern s32 gMaterialAnimHeapId;  // the heap id the .mab resources allocate with
void MaterialAnim_SetHeapId(s32 heap);
}

#endif
