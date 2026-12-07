#ifndef SRC_SEG3_TU_108B60_H
#define SRC_SEG3_TU_108B60_H

#include "common.h"

extern "C" {
extern s32 gMovieHeapId;  // the heap id the movies allocate their events with
void Movie_SetHeapId(s32 heap);
}

#endif
