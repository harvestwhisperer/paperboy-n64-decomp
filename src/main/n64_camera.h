#ifndef SRC_MAIN_N64_CAMERA_H
#define SRC_MAIN_N64_CAMERA_H

#include "common.h"
#include <PR/gbi.h>
#include <PR/mbi.h>
#include "types/vector.h"
#include "types/gol_camera_base.h"

#ifdef __cplusplus
extern "C" {
#endif
// N64Camera::setWindow's minimum near-plane window width and height, as fractions of the near-plane extent
extern f32 gCameraMinWindowWidth;
extern f32 gCameraMinWindowHeight;
#ifdef __cplusplus
}
#endif

#endif
