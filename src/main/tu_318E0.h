#ifndef SRC_MAIN_TU_318E0_H
#define SRC_MAIN_TU_318E0_H

#include "common.h"
#include "types/render/gol_render_device.h"

extern "C" {
void func_80036BF4(s32);
void func_80037598(s32 v);
void func_80036108(void* arg);

extern s32 D_80072C20;
extern s32 D_80072C24;
extern s32 D_80072C28;
extern u32 D_80072C2C;
extern Mtx D_80072C30;
extern const u32 D_80003028[64];
extern u64 D_8008CB10[0x400 / 8];
extern u64 D_8008CF10[0x20000 / 8];
extern u64 D_800ACF10[0xC00 / 8];
extern OSMesgQueue D_800ADB10;
extern OSMesg D_800ADB30[16];
extern OSThread D_800ADB70;
extern u64 D_800ADD20[0x400 / 8];
extern OSScClient D_800AE120;
}

#endif
