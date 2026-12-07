#ifndef SRC_SEG2_UI_COMMANDS_H
#define SRC_SEG2_UI_COMMANDS_H

#include "common.h"
#include "types/game.h"
#include "types/ui_command_registry.h"

#ifdef __cplusplus
extern "C" {
#endif
extern HeadlineDb* gHeadlineDb;
void UiCmd_ShowControls(u32);
void UiCmd_CountdownToDemo(s32);
void UiCmd_ResetAttract(s32);
void UiCmd_PlayMusic1C(s32);
extern PakSaveMenu* gPakSaveMenu;
extern UiCommandRegistry* gUiCommandRegistry;
extern UiCommand_Handler gUiCommandHandlers[41];
void UiCmd_SetDifficulty(u32 arg);
void UiCmd_LoadGame(s32);
void HighScore_AddName(HighScoreEntry* table, const char* name);
int HighScore_Compare(const void* a, const void* b);
void UiCmd_SetMusicVolume(u8 volume);
void UiCmd_ResetIdleTimer(s32);
void func_800D966C(s32);
void UiCmd_PlayMusic1E(s32);
void UiCmd_PlayMusic1D(s32);
void func_800D9870(u8 value);
void UiCmd_SetThrowAngle(u8 value);
extern s8 gNextLevelIndex;      // the first level not yet open (level_sign), -1: none
extern s32 D_8012795C;
extern s32 gLockedLevelTimer;     // ms left of level_sign's "points needed" prompt
extern s32 D_80127964;     // ms left of level_sign's "coins needed" prompt
extern char gNextLevelName[8]; // that level's name
extern s8 gNextLevelIndex; // the bonus level the round opened, -1 if none
#ifdef __cplusplus
}
#endif

#endif
