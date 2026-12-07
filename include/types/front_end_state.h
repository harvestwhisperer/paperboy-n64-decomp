#ifndef FRONT_END_STATE_H
#define FRONT_END_STATE_H

#pragma interface

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;
class ScreenTable;

// Game state 1 (front_end_state): the front end ("UI.LDB"), opening the screen GameSubContext::unk178
// asks for (licence, title, credits, ...).
class FrontEndState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* unk18;
    /* 0x1C */ TextRenderer* unk1C;
    /* 0x20 */ ObjectNameTable* names;
    /* 0x24 */ ScreenTable* unk24;

    FrontEndState();
    virtual ~FrontEndState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
};
SIZE_ASSERT(FrontEndState, 0x28);

#endif
