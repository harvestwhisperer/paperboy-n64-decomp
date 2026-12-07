#ifndef PRE_GAME_STATE_H
#define PRE_GAME_STATE_H

#pragma interface

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;

// Game state 4 (pregame_state): the pre-game screen ("PREGAME.LDB", screen "NEIG").
class PreGameState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* unk18;
    /* 0x1C */ TextRenderer* unk1C;
    /* 0x20 */ ObjectNameTable* names;

    PreGameState();
    virtual ~PreGameState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
};
SIZE_ASSERT(PreGameState, 0x24);

#endif
