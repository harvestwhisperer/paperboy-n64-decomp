#ifndef GOL_BSP_MODEL_ENTITY_H
#define GOL_BSP_MODEL_ENTITY_H

#include "common.h"
#include "types/gol_model_entity.h"

class BspTree;

// A model entity GolRenderDevice::drawSortedModel draws: each model slot has the BSP tree whose
// leaves order the model's faces.
struct GolBspModelEntity : public GolModelEntity {
    /* 0x84 */ BspTree* trees[N_ANIM_SLOTS];

    GolBspModelEntity();
    void draw(GolRenderDevice* dev);
    void reset();
    virtual void setModelTree(GolModelBase* model, BspTree* tree, f32 radius);

    void mirrorWithTrees();
    void setFirstSlot(GolModelBase* model, BspTree* tree, f32 radius);
    BspTree* getTree(s32 index);
};

#endif
