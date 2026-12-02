#ifndef SRC_MAIN_TU_1F7F0_H
#define SRC_MAIN_TU_1F7F0_H

#include "common.h"
#include "types/unk_80001820.h"

extern "C" {
// Unk_80001820's slots 24 and 23 (see the class): pose skeleton `index`; skeleton `index`.
void func_8001EBF0(Unk_80001820* self, s32 index);
WorldNode* func_8002009C(Unk_80001820* self, s32 index);
}

#endif
