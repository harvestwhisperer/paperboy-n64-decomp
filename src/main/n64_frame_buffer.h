#ifndef SRC_MAIN_N64_FRAME_BUFFER_H
#define SRC_MAIN_N64_FRAME_BUFFER_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 gFrameBufferHeapId;
void N64FrameBuffer_SetHeapId(s32 v);
#ifdef __cplusplus
}
#endif

#endif
