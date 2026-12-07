#ifndef SRC_SEG2_TU_9FDA0_H
#define SRC_SEG2_TU_9FDA0_H

#include "common.h"
#include "types/game.h"
#include "types/unk_800D991C.h"

#ifdef __cplusplus
extern "C" {
#endif
extern Unk_800DA834* D_80127950;
void func_800D8890(u32);
void func_800D956C(s32);
void func_800D962C(s32);
void func_800D9700(s32);
extern Unk_800E69AC* D_80127954;
extern Unk_800D991C* D_80127970;
extern Unk_800D8A54_Handler D_80127974[41];
void func_800D8C94(u32 arg);
void func_800D8F38(s32);
void func_800D9214(Unk_800D92D4* table, const char* name);
int func_800D92D4(const void* a, const void* b);
void func_800D945C(u8 volume);
void func_800D9658(s32);
void func_800D966C(s32);
void func_800D9680(s32);
void func_800D96C0(s32);
void func_800D9870(u8 value);
void func_800D9880(u8 value);
extern s8 D_80127958;      // the first level not yet open (tu_FF910), -1: none
extern s32 D_8012795C;
extern s32 D_80127960;     // ms left of tu_FF910's "points needed" prompt
extern s32 D_80127964;     // ms left of tu_FF910's "coins needed" prompt
extern char D_80127968[8]; // that level's name
extern s8 D_80127958; // the bonus level the round opened, -1 if none
#ifdef __cplusplus
}
#endif

#endif
