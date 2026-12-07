#ifndef SRC_SEG2_CINEMA_STATE_H
#define SRC_SEG2_CINEMA_STATE_H

#include "common.h"
#include "types/game_state.h"

extern "C" {
extern s32 gCinemaMovieIndex;
extern s32 gCinemaSkip;
s32 CinemaState_GetMovieIndex(void);
}

#endif
