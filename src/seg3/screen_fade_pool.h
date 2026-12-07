#ifndef SRC_SEG3_SCREEN_FADE_POOL_H
#define SRC_SEG3_SCREEN_FADE_POOL_H

#include "common.h"

extern "C" {
extern s32 gScreenFadePoolHeapId;  // the heap id
void ScreenFadePool_SetHeapId(s32 heap);
}

#endif
