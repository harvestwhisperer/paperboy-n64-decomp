#ifndef SRC_SEG2_TU_E5AB0_H
#define SRC_SEG2_TU_E5AB0_H

#include "common.h"
#include "types/gol_camera_base.h"

extern "C" {
void BspTree_SetHeapId(s32);
}

// The heap id the tree's arrays come from (-1: the default).
extern s32 gBspTreeHeapId;

#endif
