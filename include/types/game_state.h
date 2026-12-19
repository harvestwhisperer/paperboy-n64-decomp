#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "common.h"

// A game state (title, level, ...): Game_RunState creates one for the state it enters, runs it
// (enter), ends it (exit) and deletes it. Its one instance is gGameState. A state that runs
// seg3's code (usesSeg3) has the overlay loaded; otherwise the overlay's memory is a heap
// (prepareSeg3). Subclasses: cinema_state, level_state, pregame_state, front_end_state, memcard_state, paper_state.
class GameState {
  public:
    /* 0x00 */ s32 entered; // set by the base enter
    /* 0x04 */ s32 exited; // set by the base exit
    /* 0x08 */ s32 state;
    /* 0x0C */ // vtable

    GameState();
    // Whether the state runs seg3's code.
    virtual s32 usesSeg3();
    virtual ~GameState();
    virtual void enter();
    virtual void exit();
    // Each frame: draw, then update by dt.
    virtual void draw();
    virtual void update(s32 dt);
    virtual s32 loadsLevelData();
    virtual s32 isInGame();

    void loadSeg3();
    void bindSeg3Heap();
    void freeSeg3Heap();
    void unloadSeg3();
    void prepareSeg3();
};
SIZE_ASSERT(GameState, 0x10);

#endif
