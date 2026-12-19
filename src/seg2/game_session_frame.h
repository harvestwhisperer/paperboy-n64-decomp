#ifndef SRC_SEG2_GAME_SESSION_FRAME_H
#define SRC_SEG2_GAME_SESSION_FRAME_H

#include "common.h"

class GameSession;

extern "C" {
extern char D_800B1700[]; // seg2's load address
#ifndef GAME_SESSION_FRAME_TU
// The address of GameSession::runFrame (vfunc13): the end of seg2's constructor list.
void GameSession_RunFrameAddr(void) asm("runFrame__11GameSession");
#endif
void func_800BE8D8(void);
GameSession* GameSession_Get(void);
// The level the level select picked (an index into the level table).
extern u32 gSelectedLevel;
}

#endif
