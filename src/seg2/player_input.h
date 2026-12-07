#ifndef SRC_SEG2_PLAYER_INPUT_H
#define SRC_SEG2_PLAYER_INPUT_H

#include "common.h"
#include "types/player_input.h"

#ifdef __cplusplus
extern "C" {
#endif
s32 PlayerInput_IsHeld(s32 code);
extern ControlAction gControlActions[9];
extern ControllerButton gControllerButtons[];
extern u8 gLayoutSlotGlyphs[16];
extern u16 gButtonLayoutA[16];
extern u16 gButtonLayoutB[16];
extern u16 gButtonLayoutC[16];
extern u16 gButtonLayoutD[16];
extern u16* gButtonLayout;
extern u16* gStickLayout;
#ifdef __cplusplus
}
#endif

#endif
