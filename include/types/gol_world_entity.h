#ifndef GOL_WORLD_ENTITY_H
#define GOL_WORLD_ENTITY_H

#include "common.h"
#include "types/vector.h"

struct GolWorldEntity_FrustumResult {
    s32 result;
    s32 lod;
};

class GolRenderDevice;
struct VertexColorAdjust;
struct FrustumData;

struct GolWorldEntity {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 halfExtent;
    /* 0x10 */ f32 minBound;
    /* 0x14 */ f32 maxBound;
    /* 0x18 */ Vec3f vel;
    /* 0x24 */ Vec3f target;
    /* 0x30 */ // vtable

    GolWorldEntity();
    virtual void computeBounds();
    virtual void getPosition(Vec3f* out);
    virtual void setPosition(Vec3f* v);
    virtual void update(s32 steps);
    virtual void integrate(f32 dt);
    virtual void testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* out);
    virtual s32 overlaps(GolWorldEntity* other);
    virtual void draw(GolRenderDevice* dev);
    virtual s32 isTranslucent();
    virtual void adjustColors(VertexColorAdjust* arg);
    virtual void restoreColors();
    virtual void localToWorld(Vec3f* a, Vec3f* out);
    virtual void worldToLocal(Vec3f* a, Vec3f* out);
    virtual void localToWorldDir(Vec3f* src, Vec3f* dst);
    virtual void worldToLocalDir(Vec3f* src, Vec3f* dst);
    virtual void setOrientation(Vec3f* dir, Vec3f* up);
    virtual void getAxes(Vec3f* scale, Vec3f* translation);
    virtual void getRotation(Mat3f* out);
    virtual void setRotation(Mat3f* mat);

    void setTarget(Vec3f* v);
    void setRadius(f32 halfExtent);
    void placeAt(Vec3f* v);
    void getTarget(Vec3f* out);
    f32 getRadius();
    void getCenter(Vec3f* out);
    f32 distanceSq(Vec3f* point);
    f32 getMaxX();
    f32 getMinX();
    void setVelocity(Vec3f* v);
    void getVelocity(Vec3f* out);
};

#endif
