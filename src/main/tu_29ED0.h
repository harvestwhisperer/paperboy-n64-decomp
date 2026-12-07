#ifndef SRC_MAIN_TU_29ED0_H
#define SRC_MAIN_TU_29ED0_H

#include "common.h"
#include "types/gol_camera_base.h"
#include "types/vector.h"

extern "C" {
extern s32 gVertexArrayHeapId;

s32 Frustum_TestBox(FrustumData* frustum, f32* box);
s32 Frustum_TestSphere(FrustumData* frustum, Vec3f* point, f32 radius);
}

#endif
