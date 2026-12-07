#ifndef SRC_MAIN_GAME_MAIN_H
#define SRC_MAIN_GAME_MAIN_H

#include "common.h"

class GameContext;

#ifdef __cplusplus
extern "C" {
#endif
extern char D_800004A0[];
extern char D_800004B0[];
extern GameContext gGameContext;
extern s32 gFrameBufferHeap;
extern s32 gDisplayListHeap;
extern s32 gFileHeap;
extern s32 gMusicHeap;
extern s32 gSongHeap;
extern s32 gSoundBankHeap;
extern s32 gGameHeap;
extern s32 gSurfaceHeap;
extern char gErrorText[];
void Game_InitHeaps(void);
void Error_Halt(s32 errCode, const char* file, s32 line, const char* prettyMsg);
void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg);
s32 Game_Main(s32 argc, u8** argv);
#ifdef __cplusplus
}
#endif

#endif
