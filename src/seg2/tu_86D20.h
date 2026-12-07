#ifndef SRC_SEG2_TU_86D20_H
#define SRC_SEG2_TU_86D20_H

#include "common.h"
#include "types/game_session.h"

extern "C" {
extern GameSession* gGameSession;
s32 GameSession_IsAOrStartHeld(void);
}

#endif
