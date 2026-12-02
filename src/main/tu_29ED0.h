#ifndef SRC_MAIN_TU_29ED0_H
#define SRC_MAIN_TU_29ED0_H

#include "common.h"
#include "types/gol_camera_base.h"
#include "types/vector.h"

extern "C" {
extern s32 D_80070B90;

s32 func_800292D0(FrustumData* frustum, f32* box);
s32 func_80029480(FrustumData* frustum, Vec3f* point, f32 radius);
}

#endif
