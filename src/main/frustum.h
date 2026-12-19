#ifndef SRC_MAIN_FRUSTUM_H
#define SRC_MAIN_FRUSTUM_H

#include "common.h"
#include "types/gol_camera_base.h"
#include "types/vector.h"

extern "C" {
s32 Frustum_TestBox(FrustumData* frustum, f32* box);
s32 Frustum_TestSphere(FrustumData* frustum, Vec3f* point, f32 radius);
}

#endif
