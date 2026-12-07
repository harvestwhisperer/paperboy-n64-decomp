#ifndef SRC_MAIN_N64_PLATFORM_H
#define SRC_MAIN_N64_PLATFORM_H

#include "types/app.h"

extern "C" {
void N64Platform_SetHeapId(s32);
extern s32 gPlatformHeapId;
}

#endif
