#ifndef SRC_MAIN_TU_2A930_H
#define SRC_MAIN_TU_2A930_H

#include "common.h"
#include <PR/gbi.h>
#include <PR/mbi.h>
#include "types/vector.h"
#include "types/gol_camera_base.h"

extern "C" {
extern u8 D_80072BA0[];
void func_8002A3F8(GolCameraBase* camera, Mtx* out, f32 scale, Vec3f* pos);
void func_8002A9C8(GolCameraBase* camera, s32 frame);
void func_8002AB80(GolCameraBase* camera, class GolRenderDevice* device);
}

#endif
