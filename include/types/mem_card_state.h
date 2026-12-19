#ifndef MEM_CARD_STATE_H
#define MEM_CARD_STATE_H

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;

// Game state 7 (memcard_state): the Controller Pak check at start-up ("MEMCARD.LDB"; screens "LIC0",
// "NC00" no controller, "MCB0").
class MemCardState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* commands;
    /* 0x1C */ TextRenderer* text;
    /* 0x20 */ ObjectNameTable* names;

    MemCardState();
    virtual ~MemCardState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
};
SIZE_ASSERT(MemCardState, 0x24);

#endif
