#include "common.h"
#include "types/gol_bsp_model_entity.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/bsp_tree.h"
#include "types/bsp_tree.h"

void* GolBspModelEntity::getTree(s32 index) {
    return unk84[index];
}

GolBspModelEntity::GolBspModelEntity() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
}

void GolBspModelEntity::setModelTree(GolModelBase* model, void* node, f32 radius) {
    GolModelEntity::setModel(model, radius);
    unk84[0] = node;
}

void GolBspModelEntity::reset() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        unk84[i] = NULL;
    }
    GolModelEntity::reset();
}

// Sets the first free slot (or the last: there is one).
void GolBspModelEntity::setFirstSlot(GolModelBase* model, void* node, f32 radius) {
    s32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (anim[i] == NULL) {
            break;
        }
    }
    anim[i] = model;
    unk84[i] = node;
    animRadius[i] = radius;
}

void GolBspModelEntity::draw(GolRenderDevice* dev) {
    dev->drawSortedModel(this);
}

void GolBspModelEntity::mirrorWithTrees() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        if (unk84[i] != NULL) {
            ((BspTree*)unk84[i])->mirrorY();
        }
    }
    mirrorY();
}
