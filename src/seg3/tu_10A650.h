#ifndef SRC_SEG3_TU_10A650_H
#define SRC_SEG3_TU_10A650_H

#include "common.h"

class GolMovieSet;

extern "C" {
extern s32 gMovieSetHeapId;  // the heap id the movie sets allocate with
void MovieSet_SetHeapId(s32 heap);
}

#endif
