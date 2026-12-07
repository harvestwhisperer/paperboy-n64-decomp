#ifndef SRC_MAIN_TU_2A930_H
#define SRC_MAIN_TU_2A930_H

#include "common.h"
#include <PR/gbi.h>
#include <PR/mbi.h>
#include "types/vector.h"
#include "types/gol_camera_base.h"

#ifdef __cplusplus
extern "C" {
#endif
/* N64Camera::setWindow's minimum near-plane window width and height, as fractions of the near-plane
extent (f32s). tu_2A500 passes the first one's address as the top of the scheduler stack, the
.data block that ends there, so it is declared as bytes. */
extern u8 gCameraMinWindowWidth[];
extern f32 gCameraMinWindowHeight;
#ifdef __cplusplus
}
#endif

#endif
