#ifndef SRC_SEG3_TU_1077B0_H
#define SRC_SEG3_TU_1077B0_H

#include "common.h"

extern "C" {
extern s32 gMovieModelEventHeapId;  // the heap id the model events allocate their tracks with
void MovieModelEvent_SetHeapId(s32 heap);
}

#endif
