#ifndef UNK_8013419C_H
#define UNK_8013419C_H

#include "common.h"
#include "types/surface/color.h"

class GolMaterial;
class GolRenderDevice;
struct GolCameraBase;

// A screen fade (tu_FC110; seg3's fade pool Unk_801346BC holds them): a quad over the camera's
// viewport (or the whole screen) in `color` with `material`, whose alpha runs from opaque to
// clear over `duration` ticks (from clear to opaque with flag 2). Flag 1: running; flag 4: done
// (cleared on the next update).
class Unk_8013419C {
  public:
    /* 0x00 */ GolMaterial* material;
    /* 0x04 */ GolCameraBase* camera;
    /* 0x08 */ ColorRGBA color;
    /* 0x0C */ u32 remaining;
    /* 0x10 */ u32 duration;
    /* 0x14 */ u8 flags;

    Unk_8013419C() asm("func_8013419C");
    ~Unk_8013419C();  // func_80134158

    void func_80133DE0(GolRenderDevice* dev) asm("func_80133DE0");
    void func_80134044(u32 dt) asm("func_80134044");
    void func_801340B8() asm("func_801340B8");
    void func_801340E0(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) asm("func_801340E0");
    void func_80134114() asm("func_80134114");
    void func_8013413C() asm("func_8013413C");
};
SIZE_ASSERT(Unk_8013419C, 0x18);

#endif
