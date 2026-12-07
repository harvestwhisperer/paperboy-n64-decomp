#ifndef SRC_SEG3_TU_FF910_H
#define SRC_SEG3_TU_FF910_H

#include "common.h"

extern "C" {
extern s32 D_801481F0; // the turn animation playing: towards link 6, 7, 4 or 5 (0..3)
extern s32 D_801481F4; // a turn animation is playing
extern s32 D_801481F8; // the turn animation has ended; the next update starts the idle one
extern s32 D_801481FC; // set once GameSubContext::func_80008F50 of the shown level passes 3
extern s32 D_80148200; // toggles every half second while D_801481FC is set
extern s32 D_80148204; // ms since the last toggle of D_80148200
}

#endif
