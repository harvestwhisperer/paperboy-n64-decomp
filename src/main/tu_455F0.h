#ifndef SRC_MAIN_TU_455F0_H
#define SRC_MAIN_TU_455F0_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const char D_80004888[];
extern s32 gGolDirEntryHeapId;
extern char gJamNameBuffer[12];
extern u8 gJamLineBuffer[0x14];
void GolDirEntry_SetHeapId(s32 heapId);
#ifdef __cplusplus
}
#endif

#endif
