#ifndef SRC_SEG2_LEVEL_TABLE_H
#define SRC_SEG2_LEVEL_TABLE_H

#include "common.h"
#include "types/level_table.h"
#include "types/game.h"

#ifdef __cplusplus
extern "C" {
#endif
extern LevelTable* gLevelTable;
extern s32 gLevelPrerequisites[28];
extern f32 gLevelFarClip[28];
extern s32 gLevelHudTypes[28];
LevelTable* LevelTable_GetInstance(void);
void LevelTable_InitFarClips(void);
int LevelTable_CompareScores(const void* a, const void* b);
#ifdef __cplusplus
}
#endif

#endif
