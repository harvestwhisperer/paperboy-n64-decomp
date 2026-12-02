#ifndef SRC_MAIN_TU_29ED0_H
#define SRC_MAIN_TU_29ED0_H

#include "common.h"
#include "types/vector.h"

struct FrustumData;

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

s32 func_80029480(FrustumData* frustum, Vec3f* point, f32 radius);

#ifdef _LANGUAGE_C_PLUS_PLUS
}
#endif

#endif
