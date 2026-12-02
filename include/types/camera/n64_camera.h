#ifndef CAMERA_N64_CAMERA_H
#define CAMERA_N64_CAMERA_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_camera_base.h"
#include "types/vector.h"

class GolRenderDevice;

// The N64 camera (tu_2A930): the fields N64RenderContext reads when it applies one.
class N64Camera : public GolCameraBase {
  public:
    /* 0x120 */ u8 pad120[0x110];
    /* 0x230 */ Mat4f projection;
    /* 0x270 */ GolRenderDevice* device;
    /* 0x274 */ s32 unk274;
    /* 0x278 */ Vp viewport;
    /* 0x288 */ u16 perspNorm;
};
OFFSET_ASSERT(N64Camera, projection, 0x230);
OFFSET_ASSERT(N64Camera, viewport, 0x278);

#endif
