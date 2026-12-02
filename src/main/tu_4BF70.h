#ifndef SRC_MAIN_TU_4BF70_H
#define SRC_MAIN_TU_4BF70_H

#include "common.h"
#include "types/heap.h"

#ifdef __cplusplus
extern "C" {
#endif
extern HeapPool D_800768F0;
extern s32 D_80076B00[16];
extern s32 D_80076B40;
void func_8004B390(void);
void func_8004B3BC(s32 heapId);
void __builtin_delete(void* p);
void* __builtin_new(u32 size);
#ifdef __cplusplus
}
#endif

#endif
