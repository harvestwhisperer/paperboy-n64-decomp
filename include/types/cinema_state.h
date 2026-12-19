#ifndef CINEMA_STATE_H
#define CINEMA_STATE_H

#include "common.h"
#include "types/game_state.h"

class UiManager;
class UiLevelDb;
class UiCommandRegistry;
class TextRenderer;
class ObjectNameTable;
class GolMovieSet;
class CinemaScene;
struct Movie;

// Game state 6 (cinema_state): a cinema ("CINEMA.LDB"; the boy's or girl's `.CDB` movie set from
// seg3's movie_set, played by cinema_scene's player; screen "ECIN"). Runs seg3's code.
class CinemaState : public GameState {
  public:
    /* 0x010 */ UiManager* ui;
    /* 0x014 */ UiLevelDb* ldb;
    /* 0x018 */ UiCommandRegistry* commands;
    /* 0x01C */ TextRenderer* text;
    /* 0x020 */ ObjectNameTable* names;
    /* 0x024 */ GolMovieSet* movies;
    /* 0x028 */ CinemaScene* player;
    /* 0x02C */ Movie* movie;  // the one playing (gCinemaMovieIndex is its index)
    /* 0x030 */ u8 pad30[0x230 - 0x30];
    /* 0x230 */ s32 cameraIndex;
    /* 0x234 */ s32 demoCountdown;

    CinemaState();
    virtual ~CinemaState();
    virtual void enter();
    virtual void exit();
    virtual void draw();
    virtual void update(s32 dt);
    void playEndingMusic();
};
SIZE_ASSERT(CinemaState, 0x238);

#endif
