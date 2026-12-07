#include "common.h"
#include "types/unk_800B9528.h"
#include "types/unk_800B49A4.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C87D8.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "ultra_gu.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98F50.h"

// Pulses the model's scale with the frame count; with a description of kind 9, stays just
// above D_8012765C instead.
void Unk_800B9528::vfunc26(s32 steps) {
    if (desc->kind == 9) {
        Vec3f pos = *(Vec3f*)D_8012765C;
        pos.z += 1.0f;
        vfunc32(&pos, 1);
        return;
    }
    GolModelEntity* entity = obj->obj->entity;
    pulse = ((Unk_800B49A4*)D_801274D0)->frame * 0.003f;
    f32 scale = __cosf(pulse) * __cosf(pulse * 3.0f) * 0.5f + 1.5f;
    pulse = scale;
    entity->halfExtent = -1.0f;
    entity->scale = scale;
    Unk_800B9300::vfunc26(steps);
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/tu_CA340", D_800B9528);

// Draws with the render device's vfunc46 set from the pulse.
s32 Unk_800B9528::vfunc27() {
    if (desc->kind == 9) {
        return 0;
    }
    GameContext* game = D_8006AB04;
    ((GolRenderDevice*)game->unk48->unk78)->vfunc46((pulse - 1.0f) * 200.0f, 1);
    s32 drawn = Unk_800B8BC8::vfunc27();
    ((GolRenderDevice*)game->unk48->unk78)->vfunc47();
    return drawn;
}

#ifdef NON_MATCHING
Unk_800B9528::~Unk_800B9528() {  // differs: matches; needs its atlas name (_._12Unk_800B9528; the vtable _vt.12Unk_800B9528)
}
#else
INCLUDE_ASM("src/seg2/tu_CA340", func_8010215C);
#endif

#ifdef NON_MATCHING
Unk_800B9528::Unk_800B9528() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B9528)
}
#else
INCLUDE_ASM("src/seg2/tu_CA340", func_80102180);
#endif

void Unk_800B9528::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B9528::vfunc57() {
    Unk_800B9300::vfunc57();
    pulse = 2.0f;
}
