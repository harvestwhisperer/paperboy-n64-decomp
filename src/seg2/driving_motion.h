#ifndef SRC_SEG2_DRIVING_MOTION_H
#define SRC_SEG2_DRIVING_MOTION_H

#include "common.h"
#include "types/vector.h"

struct GolTriangle;
class GroundProbe;

#ifdef __cplusplus
extern "C" {
#endif
// Puts `pos` on the ground found within 10 units above or below it; TRUE if it moved up.
s32 Driving_SnapToGround(Vec3f* pos, GolTriangle* tri);
s32 Driving_PickGround(Vec3f* pos, Vec3f* out, GroundProbe* probeA, GroundProbe* probeB, s32* onA);
#ifdef __cplusplus
}
#endif

#endif
