#ifndef SRC_SEG3_LEVEL_SIGN_H
#define SRC_SEG3_LEVEL_SIGN_H

#include "common.h"

extern "C" {
extern s32 gLevelSignTurn; // the turn animation playing: towards link 6, 7, 4 or 5 (0..3)
extern s32 gLevelSignTurning; // a turn animation is playing
extern s32 gLevelSignTurnEnded; // the turn animation has ended; the next update starts the idle one
extern s32 gLevelSignBlink; // set once GameSubContext::countLevelFlags of the shown level passes 3
extern s32 gLevelSignBlinkPhase; // toggles every half second while gLevelSignBlink is set
extern s32 gLevelSignBlinkTimer; // ms since the last toggle of gLevelSignBlinkPhase
}

#endif
