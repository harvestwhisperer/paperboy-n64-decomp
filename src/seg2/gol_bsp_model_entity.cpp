#include "common.h"
#include "types/gol_model_entity.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/bsp_tree.h"
#include "types/bsp_tree.h"

void GolBspModelEntity::mirrorWithTrees() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        if (unk84[i] != NULL) {
            ((BspTree*)unk84[i])->mirrorY();
        }
    }
    mirrorY();
}

void GolBspModelEntity::draw(GolRenderDevice* dev) {
    dev->drawSortedModel(this);
}

#ifdef NON_MATCHING
// differs: the ROM computes slot 0's offset at run time (li 0; sll 2; addu)
void GolBspModelEntity::setFirstSlot(GolModelBase* model, void* node, f32 radius) {
    s32 i = 0;
    anim[i] = model;
    unk84[i] = node;
    animRadius[i] = radius;
}
#else
INCLUDE_ASM("src/seg2/gol_bsp_model_entity", setFirstSlot__17GolBspModelEntityP12GolModelBasePvf);
#endif

void GolBspModelEntity::reset() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
    GolModelEntity::reset();
}

void GolBspModelEntity::setModelTree(GolModelBase* model, void* node, f32 radius) {
    GolModelEntity::setModel(model, radius);
    unk84[0] = node;
}

INCLUDE_RODATA("src/seg2/gol_bsp_model_entity", _vt.17GolBspModelEntity);


GolBspModelEntity::GolBspModelEntity() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
}

void* GolBspModelEntity::getTree(s32 index) {
    return unk84[index];
}
