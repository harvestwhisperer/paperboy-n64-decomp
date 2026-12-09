#ifndef SRC_SEG2_UI_MANAGER_H
#define SRC_SEG2_UI_MANAGER_H

#include "common.h"
#include "types/ui_manager.h"
#include "types/round_hud.h"
#include "types/object_name_table.h"

extern "C" {
extern RoundHud* gRoundHud;
extern UiManager* gUiManager;
extern char gLastScreenName[];      // the name of the screen shown last
extern s32 gScreenShownTime;         // GameSubContext::unk178 when it was shown
extern const char D_800B6590[]; // "LV1", the first of the level screens' names
// The screen manager's action tables (UiManager::actionCounts[0..5]).
extern UiManager_Action* gFrontEndActions;
extern UiManager_Action* gLevelActions;
extern UiManager_Action* gPreGameActions;
extern UiManager_Action* gCinemaActions;
extern UiManager_Action* gPaperActions;
extern UiManager_Action* gPakCheckActions;
// The TU's .data, defined in C once every function is: the clock second last warned about,
// the crash hints (pairs of lines), the low-paper blink counter, the "DEMO" pulse, the attract
// screens and the hint idle time.
extern s32 sLastClockSecond;
extern const char* gCrashQuips[];
extern s32 sLowPaperBlink;
extern u8 sDemoPulse;
extern s32 gDemoScreenIndex;
extern const char* gDemoScreens[28];
extern s32 sHintIdleTime;
}

#endif
