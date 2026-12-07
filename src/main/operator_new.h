#ifndef SRC_MAIN_OPERATOR_NEW_H
#define SRC_MAIN_OPERATOR_NEW_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 gHeapIdStack[16];
extern s32 gHeapIdStackTop;
void Heap_PopId(void);
void Heap_PushId(s32 heapId);
void __builtin_delete(void* p);
void* __builtin_new(u32 size);
#ifdef __cplusplus
}
#endif

#endif
