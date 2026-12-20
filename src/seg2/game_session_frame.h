#ifndef SRC_SEG2_GAME_SESSION_FRAME_H
#define SRC_SEG2_GAME_SESSION_FRAME_H

#include "common.h"

class GameSession;

extern "C" {
void Game_EndState(void);
GameSession* GameSession_Get(void);
// The level the level select picked (an index into the level table).
extern u32 gSelectedLevel;
}

#endif
