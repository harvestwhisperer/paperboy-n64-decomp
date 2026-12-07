#ifndef GOL_MODEL_ENTITY_H
#define GOL_MODEL_ENTITY_H

// The vtable is still asm (INCLUDE_RODATA in gol_model_entity): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/gol_oriented_entity.h"
#include "types/gol_model_base.h"
#include "types/gol_transform_base.h"

#define N_ANIM_SLOTS 1

class GolSkeletonBase;

// A world entity drawn with a model (GolModelBase), with a scale and yaw/pitch spin.
struct GolModelEntity : public GolOrientedEntity {
    /* 0x64 */ f32 scale;
    /* 0x68 */ s32 flags;
    /* 0x6C */ u16 yawRate;
    /* 0x6E */ u16 pitchRate;
    /* 0x70 */ s32 yawVel;
    /* 0x74 */ s32 pitchVel;
    /* 0x78 */ GolModelBase* overrideAnim[N_ANIM_SLOTS];
    /* 0x7C */ GolModelBase* anim[N_ANIM_SLOTS];
    /* 0x80 */ f32 animRadius[N_ANIM_SLOTS];

    GolModelEntity();

    void computeBounds();
    void update(s32 dt);
    void testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result);
    void draw(GolRenderDevice* dev);
    s32 isTranslucent();
    void adjustColors(void* arg);
    void restoreColors();

    virtual void updateBounds(s32 index);
    virtual void setModel(GolModelBase* model, f32 radius);
    virtual void reset();
    virtual GolSkeletonBase* getSkeleton(s32 idx);  // the hierarchy (skeleton) of model slot idx
    virtual void poseSkeleton(s32 idx);            // poses the hierarchy of slot idx

    void setPitchSpeed(f32 val);
    void setYawSpeed(f32 val);
    f32 getPitchSpeed();
    f32 getYawSpeed();
    void setPitch(f32 val);
    void setYaw(f32 val);
    f32 getPitch();
    f32 getYaw();
    void getLodBounds(s32 index, Vec3f* outPos, f32* outRadius);
    void getLodMatrix(Mat4f* out, s32 index);
    void selectLod(Vec3f* point, GolWorldEntity_FrustumResult* result);
    void addLodModel(GolModelBase* model, f32 radius);
    void getMatrix34Scaled(f32* out);
    void func_800248BC() asm("func_800248BC");
    s32 func_800248CC() asm("func_800248CC");
    void clearRotated();
    void setRotated();
    s32 isRotated();
    void func_80024908() asm("func_80024908");
    void func_8002491C() asm("func_8002491C");
    s32 func_8002492C() asm("func_8002492C");
    s32 isSpinning();
    s32 hasSpin();
    s32 getLodForDistance(f32 dist);
    void setScale(f32 s);
    f32 getModelScale(s32 index);
    f32 getScale();
    void setLodDistance(s32 index, f32 radius);
    f32 getLodDistance(s32 index);
    GolModelBase* getModel(s32 index);
    void setOverrideModel(GolModelBase* model, s32 index);
    GolModelBase* getOverrideModel(s32 index);
    GolModelBase* getDrawModel(s32 index);
    s32 hasModel();
};

// A model entity GolRenderDevice::drawSortedModel draws: it adds an object per model slot that
// cullFrustum tests against the frustum. Its vtable (_vt.17GolBspModelEntity) and constructor are in
// gol_bsp_model_entity, so its placeholder name would be Unk_800BCB00.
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
