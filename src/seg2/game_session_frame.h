#ifndef SRC_SEG2_GAME_SESSION_FRAME_H
#define SRC_SEG2_GAME_SESSION_FRAME_H

#include "common.h"

class GameSession;

extern "C" {
extern char D_800B1700[];
void func_800BD7E0(void);
void func_800BE8D8(void);
GameSession* GameSession_Get(void);
}

#endif
