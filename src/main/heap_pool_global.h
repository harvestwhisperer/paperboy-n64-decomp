#ifndef SRC_MAIN_HEAP_POOL_GLOBAL_H
#define SRC_MAIN_HEAP_POOL_GLOBAL_H

#include "common.h"
#include "types/heap.h"
// Until their users include it directly: the TU cut from this one.
#include "src/main/operator_new.h"

#ifdef __cplusplus
extern "C" {
#endif
extern HeapPool gHeapPool;
#ifdef __cplusplus
}
#endif

#endif
