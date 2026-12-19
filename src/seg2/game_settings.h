#ifndef SRC_SEG2_GAME_SETTINGS_H
#define SRC_SEG2_GAME_SETTINGS_H

#include "common.h"
#include "types/game_settings.h"

extern "C" {
extern s32 gSecondsPerSubscriber;
extern s32 gPerfectTimeBonus;
extern s32 gDeliveryTimeBonus;
extern s32 D_8012749C;
extern GameSettings* gGameSettings;
extern s8 gLevelZoomOverrides[0x1C];
}

#endif
