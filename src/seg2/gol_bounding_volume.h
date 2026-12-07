#ifndef SRC_SEG2_GOL_BOUNDING_VOLUME_H
#define SRC_SEG2_GOL_BOUNDING_VOLUME_H

#include "common.h"
#include "types/gol_bounding_volume.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 gBoundingVolumeHeapId;  // heap the volumes allocate from
void BoundingVolume_MirrorY(GolBoundingVolume* self);
void BoundingVolume_SetHeapId(s32 heapId);
#ifdef __cplusplus
}
#endif

#endif
