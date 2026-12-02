#ifndef SRC_MAIN_TU_7FE0_H
#define SRC_MAIN_TU_7FE0_H

#include "common.h"

class GameContext;

#ifdef __cplusplus
extern "C" {
#endif
extern char D_800004A0[];
extern char D_800004B0[];
extern char D_800005C0[];
extern char D_800005CC[];
extern GameContext D_8006A480;
extern s32 D_8006AAD0;
extern s32 D_8006AAD4;
extern s32 D_8006AAD8;
extern s32 D_8006AADC;
extern s32 D_8006AAE0;
extern s32 D_8006AAE4;
extern s32 D_8006AAE8;
extern s32 D_8006AAEC;
extern u32 D_8006AAF0;
extern u32 D_8006AAF4;
extern u32 D_8006AAF8;
extern s32 D_8006AAFC;
extern f32 D_8006AB00;
extern GameContext* D_8006AB04;
extern char D_80079360[];
void func_800073E0(u8* src, s8* dest, s32 len);
void func_8000752C(u8* src, s8* dest, s32 len);
void func_80007660(void);
void func_800078DC(s32 errCode, const char* file, s32 line, const char* prettyMsg);
void func_800079A8(const char* msg, const char* file, s32 line, const char* prettyMsg);
s32 func_800079F4(s32 argc, u8** argv);
void func_80007CB8(void);
void func_80007D14(void);
#ifdef __cplusplus
}
#endif

#endif
