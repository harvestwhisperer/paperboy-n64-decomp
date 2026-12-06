#ifndef SRC_SEG2_TU_B2220_H
#define SRC_SEG2_TU_B2220_H

#include "common.h"
#include "types/unk_800EADD0.h"

extern "C" {
extern Unk_800EADD0* D_80128630;
extern const char* D_80128634[]; // the steps' texts ("NONE" first)
// The destructor (deleting, `flags` 3) until its row carries `_._12Unk_800EADD0`.
void func_800EADA4(Unk_800EADD0*, s32 flags);
}

#endif
