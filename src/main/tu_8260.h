#ifndef SRC_MAIN_TU_8260_H
#define SRC_MAIN_TU_8260_H

#include "common.h"

class GameContext;

#ifdef __cplusplus
extern "C" {
#endif
extern char D_800004A0[];
extern char D_800004B0[];
extern GameContext D_8006A480;
extern s32 D_8006AAD0;
extern s32 D_8006AAD4;
extern s32 D_8006AAD8;
extern s32 D_8006AADC;
extern s32 D_8006AAE0;
extern s32 D_8006AAE4;
extern s32 D_8006AAE8;
extern s32 D_8006AAEC;
extern char D_80079360[];
void func_80007660(void);
void func_800078DC(s32 errCode, const char* file, s32 line, const char* prettyMsg);
void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg);
s32 func_800079F4(s32 argc, u8** argv);
#ifdef __cplusplus
}
#endif

#endif
