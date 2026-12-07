#ifndef SRC_SEG3_MOVIE_SET_H
#define SRC_SEG3_MOVIE_SET_H

#include "common.h"

class GolMovieSet;

extern "C" {
extern s32 gMovieSetHeapId;  // the heap id the movie sets allocate with
void MovieSet_SetHeapId(s32 heap);
}

#endif
