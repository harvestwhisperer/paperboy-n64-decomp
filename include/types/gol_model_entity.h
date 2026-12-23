#ifndef GOL_MODEL_ENTITY_H
#define GOL_MODEL_ENTITY_H

#include "common.h"
#include "types/gol_oriented_entity.h"
#include "types/gol_model_base.h"
#include "types/gol_transform_base.h"

#define N_ANIM_SLOTS 1

class GolSkeletonBase;

// GolModelEntity::flags bits; an animated entity's are in gol_animated_entity.h.
#define ENTITY_HAS_MODEL 0x1
#define ENTITY_2 0x2
#define ENTITY_ENV_MAPPED 0x4
#define ENTITY_SCROLLED 0x8     // a texture scroll or scroll speed was set
#define ENTITY_10 0x10

// A world entity drawn with a model (GolModelBase), with a scale and texture scroll.
struct GolModelEntity : public GolOrientedEntity {
    /* 0x64 */ f32 scale;
    /* 0x68 */ s32 flags;
    /* 0x6C */ u16 scrollS;
    /* 0x6E */ u16 scrollT;
    /* 0x70 */ s32 scrollSpeedS;
    /* 0x74 */ s32 scrollSpeedT;
    /* 0x78 */ GolModelMaterialTable* overrideModels[N_ANIM_SLOTS]; // drawn with in place of the models' own
    /* 0x7C */ GolModelBase* models[N_ANIM_SLOTS];
    /* 0x80 */ f32 lodDist2[N_ANIM_SLOTS];

    GolModelEntity();

    void computeBounds();
    void update(s32 dt);
    void testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result);
    void draw(GolRenderDevice* dev);
    s32 isTranslucent();
    void adjustColors(VertexColorAdjust* arg);
    void restoreColors();

    virtual void updateBounds(s32 index);
    virtual void setModel(GolModelBase* model, f32 radius);
    virtual void reset();
    virtual GolSkeletonBase* getSkeleton(s32 idx);  // the hierarchy (skeleton) of model slot idx
    virtual void poseSkeleton(s32 idx);            // poses the hierarchy of slot idx

    void setScrollSpeedT(f32 val);
    void setScrollSpeedS(f32 val);
    f32 getScrollSpeedT();
    f32 getScrollSpeedS();
    void setScrollT(f32 val);
    void setScrollS(f32 val);
    f32 getScrollT();
    f32 getScrollS();
    void getLodBounds(s32 index, Vec3f* outPos, f32* outRadius);
    void getLodMatrix(Mat4f* out, s32 index);
    void selectLod(Vec3f* point, GolWorldEntity_FrustumResult* result);
    void addLodModel(GolModelBase* model, f32 radius);
    void getMatrix34Scaled(f32* out);
    void func_800248BC() asm("func_800248BC");
    s32 func_800248CC() asm("func_800248CC");
    void clearEnvMapped();
    void setEnvMapped();
    s32 isEnvMapped();
    void func_80024908() asm("func_80024908");
    void func_8002491C() asm("func_8002491C");
    s32 func_8002492C() asm("func_8002492C");
    s32 isScrolling();
    s32 hasScrollSpeed();
    s32 getLodForDistance(f32 dist);
    void setScale(f32 s);
    f32 getModelScale(s32 index);
    f32 getScale();
    void setLodDistance(s32 index, f32 radius);
    f32 getLodDistance(s32 index);
    GolModelBase* getModel(s32 index);
    void setOverrideModel(GolModelMaterialTable* table, s32 index);
    GolModelMaterialTable* getOverrideModel(s32 index);
    GolModelMaterialTable* getDrawModel(s32 index);
    s32 hasModel();
};

#endif
