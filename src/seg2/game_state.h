#ifndef SRC_SEG2_GAME_STATE_H
#define SRC_SEG2_GAME_STATE_H

#include "common.h"
#include "types/game_state.h"

class GameState;

#ifdef __cplusplus
extern "C" {
#endif
extern GameState* gGameState;
extern s32 gSeg3Loaded;
extern s32 gSeg3HeapBound;
extern s32 gSeg3HeapId;
s32 GameState_IsStartHeldAtBoot(void);
GameState* GameState_Get(void);
s32 GameState_IsSeg3Loaded(void);
s32 GameState_IsSeg3LoadedCopy(void);
#ifdef __cplusplus
}
#endif

#endif
