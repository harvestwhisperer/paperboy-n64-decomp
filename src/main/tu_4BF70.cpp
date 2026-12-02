#include "common.h"
#include "types/heap.h"
#include "src/main/tu_4BF70.h"

#ifdef NON_MATCHING
// differs: only the static constructor's name (_GLOBAL_.I.D_800768F0 here, func_8004B370 in
// the atlas)
HeapPool D_800768F0;
#else
INCLUDE_ASM("src/main/tu_4BF70", func_8004B370);
#endif
