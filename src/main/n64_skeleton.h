#ifndef SRC_MAIN_N64_SKELETON_H
#define SRC_MAIN_N64_SKELETON_H

#include "common.h"
#include "types/render/gol_render_device.h"

#ifdef __cplusplus
extern "C" {
#endif
void N64Skeleton_SetHeapId(s32);
extern s32 gSkeletonHeapId;
#ifdef __cplusplus
}
#endif

#endif
