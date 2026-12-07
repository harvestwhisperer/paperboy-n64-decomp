#ifndef SRC_SEG3_MOVIE_EVENT_H
#define SRC_SEG3_MOVIE_EVENT_H

#include "common.h"

extern "C" {
int MovieEvent_CompareEnd(const void* a, const void* b);
int MovieEvent_CompareStart(const void* a, const void* b);
}

#endif
