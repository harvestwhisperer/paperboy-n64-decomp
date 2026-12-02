#include "common.h"
#include "types/unk_800BC5E0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B46D8.h"
#include "types/render/gol_render_device.h"
#include "types/scene/gol_billboard.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_90C10.h"

// The render device (GolApp::unk78, typed s32 in app.h).
#define GAME_DEVICE() ((GolRenderDevice*)D_8006AB04->unk48->unk78)

s32 Unk_800BC5E0::vfunc4() {
    GAME_DEVICE()->vfunc45(obj->billboard);
    return 0;
}

s32 Unk_800BC5E0::vfunc3(s32 steps) {
    return 0;
}

void Unk_800BC5E0::vfunc2() {
    D_801272D0->func_800CA9D4(obj, desc, variant, 0);
    Unk_800BC580::vfunc2();
}

s32 Unk_800BC5E0::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    Unk_800BC580::vfunc6(desc, variant, binary);
    obj = D_801272D0->func_800CAA20(desc, variant, 0, 0x106, binary);
    return 0;
}

Unk_800BC5E0::~Unk_800BC5E0() {
}

Unk_800BC5E0::Unk_800BC5E0() {
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_80117C3C\n.set func_80117C3C, _._12Unk_800BC5E0");
