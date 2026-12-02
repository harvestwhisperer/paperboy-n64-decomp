#ifndef SRC_MAIN_TU_4D0D0_H
#define SRC_MAIN_TU_4D0D0_H

#include "common.h"

class Unk_8004C74C;

#ifdef __cplusplus
extern "C" {
#endif
/* Defined in tu_4C630's .data piece (atlas); probably this TU's. */
extern Unk_8004C74C* D_80076D40;
void func_8004C4D0(void* sets, u8 slot, u32 count);
void func_8004C4FC(void* sets, const char* name, u8 slot, u16 i, s32 flag);
s32 func_8004C590(void* sets, const char* name);
#ifdef __cplusplus
}
#endif

#endif
