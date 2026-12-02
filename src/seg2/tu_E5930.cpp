#include "common.h"
#include "types/gol_model_entity.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/tu_E5AB0.h"
#include "types/unk_800BCC90.h"

void Unk_800316E4::func_8011D550() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        if (unk84[i] != NULL) {
            ((Unk_800BCC90*)unk84[i])->func_8011EC74();
        }
    }
    func_8002205C();
}

void Unk_800316E4::vfunc8(GolRenderDevice* dev) {
    dev->vfunc36(this);
}

#ifdef NON_MATCHING
// differs: the ROM computes slot 0's offset at run time (li 0; sll 2; addu)
void Unk_800316E4::func_8011D5DC(GolModelBase* model, void* node, f32 radius) {
    s32 i = 0;
    anim[i] = model;
    unk84[i] = node;
    animRadius[i] = radius;
}
#else
INCLUDE_ASM("src/seg2/tu_E5930", func_8011D5DC);
#endif

void Unk_800316E4::vfunc22() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
    GolModelEntity::vfunc22();
}

void Unk_800316E4::vfunc25(GolModelBase* model, void* node, f32 radius) {
    GolModelEntity::vfunc21(model, radius);
    unk84[0] = node;
}

INCLUDE_RODATA("src/seg2/tu_E5930", D_800BCB00);

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800316E4)
Unk_800316E4::Unk_800316E4() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_E5930", func_8011D668);
#endif

void* Unk_800316E4::func_8011D6B4(s32 index) {
    return unk84[index];
}
