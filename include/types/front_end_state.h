#ifndef FRONT_END_STATE_H
#define FRONT_END_STATE_H

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;
class ScreenTable;

// Game state 1 (front_end_state): the front end ("UI.LDB"), opening the screen GameSubContext::frontEndScreen
// asks for (licence, title, credits, ...).
class FrontEndState : public GameState {
  public:
    /* 0x10 */ UiManager* ui;
    /* 0x14 */ UiLevelDb* ldb;
    /* 0x18 */ UiCommandRegistry* commands;
    /* 0x1C */ TextRenderer* text;
    /* 0x20 */ ObjectNameTable* names;
    /* 0x24 */ ScreenTable* screens;

    FrontEndState();
    virtual ~FrontEndState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
};
SIZE_ASSERT(FrontEndState, 0x28);

#endif
