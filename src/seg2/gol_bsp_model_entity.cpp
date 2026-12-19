#include "common.h"
#include "types/gol_bsp_model_entity.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/bsp_tree.h"
#include "types/bsp_tree.h"

BspTree* GolBspModelEntity::getTree(s32 index) {
    return trees[index];
}

GolBspModelEntity::GolBspModelEntity() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        trees[i] = NULL;
    }
}

void GolBspModelEntity::setModelTree(GolModelBase* model, BspTree* tree, f32 radius) {
    GolModelEntity::setModel(model, radius);
    trees[0] = tree;
}

void GolBspModelEntity::reset() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        trees[i] = NULL;
    }
    GolModelEntity::reset();
}

// Sets the first free slot (or the last: there is one).
void GolBspModelEntity::setFirstSlot(GolModelBase* model, BspTree* tree, f32 radius) {
    s32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (models[i] == NULL) {
            break;
        }
    }
    models[i] = model;
    trees[i] = tree;
    lodDist2[i] = radius;
}

void GolBspModelEntity::draw(GolRenderDevice* dev) {
    dev->drawSortedModel(this);
}

void GolBspModelEntity::mirrorWithTrees() {
    u32 i;

    for (i = 0; i < N_ANIM_SLOTS; i++) {
        if (trees[i] != NULL) {
            trees[i]->mirrorY();
        }
    }
    mirrorY();
}
