#ifndef SRC_SEG2_TU_EB720_H
#define SRC_SEG2_TU_EB720_H

#include "common.h"

extern "C" {
void func_80124198(s32);
class Unk_80003278;
void func_80123340(void* obj, Unk_80003278* a1, s32 a2, s32 a3, s32 a4);
struct Vec3f;
class GolTexture;
struct Unk_8011B00C_Sub;
void func_801234F4(void* obj, s32 dt);
void func_80123654(void* obj, s32 dt, f32 a2, f32 a3, Vec3f* pos);
void func_801238E8(void* obj, s32 a1);
void func_801245C4(void* obj, GolTexture* tex, f32 a2, f32 a3, f32 a4, f32 a5, f32 a6, Unk_8011B00C_Sub* v);
}

#endif
