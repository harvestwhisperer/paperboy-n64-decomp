#ifndef SRC_SEG3_TU_FC500_H
#define SRC_SEG3_TU_FC500_H

#include "common.h"

extern "C" {
extern s32 gScreenFadePoolHeapId;  // the heap id
void ScreenFadePool_SetHeapId(s32 heap);
}

#endif
