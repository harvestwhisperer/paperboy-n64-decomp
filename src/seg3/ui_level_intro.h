#ifndef SRC_SEG3_UI_LEVEL_INTRO_H
#define SRC_SEG3_UI_LEVEL_INTRO_H

#include "common.h"

extern "C" {
// Set by the level intro's action 0; its next draw then marks it started.
extern s32 gLevelIntroStartRequest;
// The level intros' goal texts, one per level (raw words into the TU's .rodata).
extern const char* gLevelGoalTexts[];
}

#endif
