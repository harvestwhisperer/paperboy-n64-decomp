#ifndef SCENE_GOL_BILLBOARD_H
#define SCENE_GOL_BILLBOARD_H

#include "types/gol_world_entity.h"
#include "types/gol_material.h"
#include "types/gol_model_material_table.h"

// GolBillboard::flags bits.
#define BILLBOARD_HAS_IMAGE 0x1
#define BILLBOARD_HAS_AXIS 0x2
#define BILLBOARD_ANIMATED 0x4     // the material is frames' entry frameIndex

struct GolBillboard : GolWorldEntity {
    /* 0x34 */ GolMaterial* material;
    /* 0x38 */ GolModelMaterialTable* frames; // the material per frame (frameIndex)
    /* 0x3C */ Vec3f axis;
    /* 0x48 */ f32 imageWidth;
    /* 0x4C */ f32 imageHeight;
    /* 0x50 */ f32 maxDistSq;
    /* 0x54 */ u16 flags;
    /* 0x56 */ u16 frameIndex;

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
    GolModelMaterialTable* getFrames();
    void setMaxDistSq(f32 val);
    f32 getMaxDistSq();
    void clearAxis();
    void setAxis(Vec3f* v);
    void setHeight(f32 val);
    void setWidth(f32 val);
    void getOrigin(Vec3f* out);
    f32 getHeight();
    f32 getWidth();
    void setMaterial(GolMaterial* val);
    s32 isAnimated();
    s32 hasAxis();
    s32 hasImage();
};

#endif
