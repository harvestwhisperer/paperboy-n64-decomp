#ifndef LEVEL_STATE_H
#define LEVEL_STATE_H

#pragma interface

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;
class Tutorial;

// Game state 5 (level_state): a level ("MT.LDB"); runs without seg3 (vfunc1).
class LevelState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* unk18;
    /* 0x1C */ TextRenderer* unk1C;
    /* 0x20 */ ObjectNameTable* names;
    /* 0x24 */ Tutorial* unk24;  // only on the first level of a game

    LevelState();
    virtual s32 usesSeg3();
    virtual ~LevelState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
    virtual s32 loadsLevelData();
    virtual s32 isInGame();
};
SIZE_ASSERT(LevelState, 0x28);

#endif
