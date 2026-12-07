#ifndef SRC_MAIN_GAME_CONTEXT_H
#define SRC_MAIN_GAME_CONTEXT_H

#include "common.h"

class GameContext;

#ifdef __cplusplus
extern "C" {
#endif
extern char D_800005C0[];
extern char D_800005CC[];
extern u32 gScreenWidth;
extern u32 gScreenHeight;
extern u32 gScreenDepth;
extern s32 gArchiveName;
extern f32 gCameraFar;
extern GameContext* gGameContextPtr;
void Seg2_RunDestructors(void);
void Seg2_RunConstructors(void);
#ifdef __cplusplus
}
#endif

#endif
