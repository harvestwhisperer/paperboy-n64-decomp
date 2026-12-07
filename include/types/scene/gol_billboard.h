#ifndef SCENE_GOL_BILLBOARD_H
#define SCENE_GOL_BILLBOARD_H

#include "types/gol_world_entity.h"
#include "types/gol_material.h"
#include "types/gol_model_material_table.h"

struct GolBillboard : GolWorldEntity {
    /* 0x34 */ GolMaterial* material;
    /* 0x38 */ GolModelMaterialTable* frames; // the material per frame (unk56)
    /* 0x3C */ Vec3f unk3C;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ u16 unk54;
    /* 0x56 */ u16 unk56;

    GolBillboard();

    s32 isTranslucent();
    void draw(GolRenderDevice* dev);
    void testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* out);
    void setPosition(Vec3f* v);
    virtual void setImage(GolMaterial* material, f32 width, f32 height, f32 radius);
    virtual void clearImage();

    GolMaterial* getCurrentMaterial();
    void testRange(Vec3f* point, GolWorldEntity_FrustumResult* out);
    void setAnimatedImage(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius);
    void* getFrames();
    void setViewDistance(f32 val);
    f32 getViewDistance();
    void clearFacing();
    void setFacing(Vec3f* v);
    void setHeight(f32 val);
    void setWidth(f32 val);
    void getOrigin(Vec3f* out);
    f32 getHeight();
    f32 getWidth();
    void setMaterial(GolMaterial* val);
    s32 isAnimated();
    s32 hasFacing();
    s32 hasImage();
};

#endif
