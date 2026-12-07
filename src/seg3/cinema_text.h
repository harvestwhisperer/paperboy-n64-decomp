#ifndef SRC_SEG3_CINEMA_TEXT_H
#define SRC_SEG3_CINEMA_TEXT_H

#include "common.h"

extern "C" {
void CinemaText_SetHeapId(s32 heap);
}

// The heap id the text elements' strings come from (-1: the default).
extern s32 gCinemaTextHeapId;

#endif
