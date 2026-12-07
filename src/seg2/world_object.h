#ifndef SRC_SEG2_WORLD_OBJECT_H
#define SRC_SEG2_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

extern "C" {
s32 Obb_Intersect(OrientedBox* a, OrientedBox* b, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ);
void Obb_Make(OrientedBox* box, Vec3f* center, Vec3f* extent, Mat3f* axes);
}

#endif
