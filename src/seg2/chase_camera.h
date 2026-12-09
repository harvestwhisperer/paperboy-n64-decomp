#ifndef SRC_SEG2_CHASE_CAMERA_H
#define SRC_SEG2_CHASE_CAMERA_H

#include "common.h"
#include "types/vector.h"
#include "types/chase_camera.h"

struct GolTriangle;

#ifdef __cplusplus
extern "C" {
#endif
s32 Ground_DropPoint(Vec3f* pos, GolTriangle* tri);
extern ChaseCamera* gChaseCamera;
// The handling table, one row per gear.
extern ChaseCamera_Params gChaseCameraZoomPresets[7];
extern s32 gChaseCameraSnap;
extern s32 D_80127640; // updateView: the camera is clear of unk458
extern Vec3f D_80127644; // updateView: the last view direction
extern f32 D_80127654; // updateTargets: the pitch added for the target's turning (zeroed)
extern f32 D_80127658; // updateTargets: the last roll angle
// (0, 0, 1) and (0, 0, -1), copied by the physics and by vfunc32.
extern const Vec3f sChaseCameraUp;
extern const Vec3f D_800B4F84;
// The angle opposite side c of a triangle with sides a, b, c (law of cosines, acos table).
f32 Math_TriangleAngle(f32 a, f32 b, f32 c);
ChaseCamera* ChaseCamera_GetInstance(void);
#ifdef __cplusplus
}
#endif

#endif
