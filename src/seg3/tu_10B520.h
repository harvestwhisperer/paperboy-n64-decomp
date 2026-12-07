#ifndef SRC_SEG3_TU_10B520_H
#define SRC_SEG3_TU_10B520_H

#include "common.h"

extern "C" {
void World_SetHeapId(s32 heap);
extern s32 gWorldHeapId;  // the heap id the scene (World) allocates its resources with
}

#endif
