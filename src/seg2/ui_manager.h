#ifndef SRC_SEG2_UI_MANAGER_H
#define SRC_SEG2_UI_MANAGER_H

#include "common.h"
#include "types/ui_manager.h"
#include "types/round_hud.h"
#include "src/seg2/round_hud.h"
#include "types/object_name_table.h"

extern "C" {
extern UiManager* gUiManager;
extern char gLastScreenName[];      // the name of the screen shown last
extern s32 gScreenShownTime;         // GameSubContext::unk178 when it was shown
// Strings of the .data tables (literals once those are defined in C): the demo screens "NEIG",
// "SPNP", "TOP", "SBTY", and "LV1", the first of the level screens' names.
extern const char D_800B6580[]; // "NEIG"
extern const char D_800B6548[]; // "SPNP"
extern const char D_800B6588[]; // "TOP"
extern const char D_800B661C[]; // "SBTY"
extern const char D_800B6590[]; // "LV1"
// The screen manager's action tables (UiManager::actionCounts[0..5]).
extern UiManager_Action* gFrontEndActions;
extern UiManager_Action* gLevelActions;
extern UiManager_Action* gPreGameActions;
extern UiManager_Action* gCinemaActions;
extern UiManager_Action* gPaperActions;
extern UiManager_Action* gPakCheckActions;
// The TU's .data, defined in C once every function is: the "DEMO" pulse, the attract screens and
// the hint idle time.
extern u8 sDemoPulse;
extern s32 gDemoScreenIndex;
extern const char* gDemoScreens[28];
extern s32 sHintIdleTime;
}

#endif
