#ifndef SRC_SEG2_TU_B8300_H
#define SRC_SEG2_TU_B8300_H

#include "common.h"

struct Unk_800B8BC8_Group;
class Unk_800B8BC8;

extern "C" {
Unk_800B8BC8_Group* func_800EFF20(void* src, u32 count, u32* outCount);
s32 func_800F09E0(Unk_800B8BC8_Group* group, Unk_800B8BC8* obj);
void func_800F0B7C(Unk_800B8BC8_Group* groups, u32 count);
}

#endif
