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
// The zoom presets.
extern ChaseCamera_Params gChaseCameraZoomPresets[7];
extern s32 gChaseCameraSnap;
extern s32 gChaseCameraClear; // updateView: the camera is clear of `obstacle`
extern Vec3f gChaseCameraLastDir; // updateView: the last view direction
extern s32 D_80127650; // not used
extern f32 gChaseCameraTurnPitch; // updateTargets: the pitch added for the target's turning (zeroed)
extern f32 gChaseCameraLastYaw; // updateTargets: the last angle about the vertical; not read
// The angle opposite side c of a triangle with sides a, b, c (law of cosines, acos table).
f32 Math_TriangleAngle(f32 a, f32 b, f32 c);
ChaseCamera* ChaseCamera_GetInstance(void);
#ifdef __cplusplus
}
#endif

#endif
