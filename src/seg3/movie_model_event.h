#ifndef SRC_SEG3_MOVIE_MODEL_EVENT_H
#define SRC_SEG3_MOVIE_MODEL_EVENT_H

#include "common.h"

extern "C" {
extern s32 gMovieModelEventHeapId;  // the heap id the model events allocate their tracks with
void MovieModelEvent_SetHeapId(s32 heap);
}

#endif
