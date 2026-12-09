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
void UiCmd_PlayMainUiMusic(s32);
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
void UiCmd_PlayCreditsMusic(s32);
void UiCmd_PlayTallyMusic(s32);
void func_800D9870(u8 value);
void UiCmd_SetThrowAngle(u8 value);
void UiCmd_GoNextScreen();
void UiCmd_FillScoreScreen();
void UiCmd_FillHighScoresO();
void UiCmd_FillHighScoresN();
void UiCmd_FillHighScoresB();
void UiCmd_NextLevelB();
void UiCmd_FillLevelNameN();
void UiCmd_PrevLevelB();
void UiCmd_NextLevelN();
void UiCmd_PrevLevelN();
void UiCmd_OpenSoundMenu();
void UiCmd_ToggleCheatList();
void UiCmd_OpenLevelEntry();
void UiCmd_ShowPakScreen();
void UiCmd_FillLayoutChoice();
void UiCmd_FillAngleSliders();
void UiCmd_SelectSnd();
void UiCmd_SaveGame();
void UiCmd_SelectSdlm();
void UiCmd_ShowSdlm();
void UiCmd_SelectSdls();
void UiCmd_FillLevelNameB();
void UiCmd_RefreshB();
void UiCmd_RefreshN();
void UiCmd_FillTotalScore();
void UiCmd_ShowSdls();
void UiCmd_LeaveSoundMenu();
void UiCmd_SetSfxVolume(u8 volume);
void UiCmd_ShowPakDelete();
void func_800D9770();
void UiCmd_PakDelete();
void UiCmd_PakAbortDelete();
void UiCmd_LeaveFrontEnd();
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
