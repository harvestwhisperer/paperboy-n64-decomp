#ifndef GOL_BSP_MODEL_ENTITY_H
#define GOL_BSP_MODEL_ENTITY_H

#include "common.h"
#include "types/gol_model_entity.h"

// A model entity GolRenderDevice::drawSortedModel draws: it adds an object per model slot that
// cullFrustum tests against the frustum.
struct GolBspModelEntity : public GolModelEntity {
    /* 0x84 */ void* unk84[N_ANIM_SLOTS];

    GolBspModelEntity();
    void draw(GolRenderDevice* dev);
    void reset();
    virtual void setModelTree(GolModelBase* model, void* node, f32 radius);

    void mirrorWithTrees();
    void setFirstSlot(GolModelBase* model, void* node, f32 radius);
    void* getTree(s32 index);
};

#endif
