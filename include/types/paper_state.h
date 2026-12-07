#ifndef PAPER_STATE_H
#define PAPER_STATE_H

#pragma interface

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;
class WorldLevelDb;

// Game state 3 (paper_state): the paper screen ("PAPER.LDB", the level's `LEVELS\<name>.LDB` with
// "STBASIC"; screen "SPNP").
class PaperState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* unk18;
    /* 0x1C */ TextRenderer* unk1C;
    /* 0x20 */ ObjectNameTable* names;
    /* 0x24 */ WorldLevelDb* unk24;

    PaperState();
    virtual ~PaperState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
};
SIZE_ASSERT(PaperState, 0x28);

#endif
