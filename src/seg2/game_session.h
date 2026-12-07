#ifndef SRC_SEG2_GAME_SESSION_H
#define SRC_SEG2_GAME_SESSION_H

#include "common.h"
#include "types/game_session.h"

extern "C" {
extern GameSession* gGameSession;
s32 GameSession_IsAOrStartHeld(void);
}

#endif
