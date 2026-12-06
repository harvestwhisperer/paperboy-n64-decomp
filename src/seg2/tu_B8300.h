#ifndef SRC_SEG2_TU_B8300_H
#define SRC_SEG2_TU_B8300_H

#include "common.h"

class Unk_800F0CF8;
class Unk_800F097C;

extern "C" {
Unk_800F0CF8* func_800EFF20(Unk_800F097C* blobs, u32 count, u32* outCount);
void func_800F0B7C(Unk_800F0CF8* groups, u32 count);
}

#endif
