#ifndef SRC_SEG2_TU_90C10_H
#define SRC_SEG2_TU_90C10_H

#include "common.h"
#include "types/unk_800CAA20.h"

extern "C" {
extern void* D_801272D0;
s32 func_800C8D94(void* obj, const char* name);
void func_800C8EE8(void* obj, const char* name, s32 res);
class Unk_800023D0;
Unk_800023D0* func_800C8FF8(void* obj, const char* name);
void func_800CA83C(void* obj, const char* name, s32 res);
void func_800CA9D4(void* obj, Unk_800CAA20* handle, s32 a2, s32 a3, s32 a4);
Unk_800CAA20* func_800CAA20(void* obj, s32 a1, s32 a2, s32 a3, s32 flags, s32 a5);
}

#endif
