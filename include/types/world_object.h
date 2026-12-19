#ifndef WORLD_OBJECT_H
#define WORLD_OBJECT_H

#include "common.h"
#include "types/vector.h"
#include "types/visual.h"

class GolWorldEntity;
class GolModelBase;
struct ObjectDesc;

// An oriented box: centre, half extents along its axes, and the axes (rows of `axes`).
struct OrientedBox {
    /* 0x00 */ Vec3f center;
    /* 0x0C */ Vec3f extent;
    /* 0x18 */ Mat3f axes;
};
SIZE_ASSERT(OrientedBox, 0x3C);

// A world object made of up to two track objects (`objs`, one shown at a time: obj ==
// objs[cur]), loaded from an object description (`desc`, variant `variant`). Two objects
// collide when their bounding spheres and boxes meet; collideParts is the finer test of objects
// with a BBB file. Subclasses (bsp_world_object, hidden_world_object, static_world_object, billboard_world_object, collision_world_object) load and draw
// one kind of object each; world_object_factory's factory makes them.
class WorldObject : public Visual {
  public:
    /* 0x08 */ TrackObj* objs[2];
    /* 0x10 */ ObjectDesc* desc;
    /* 0x14 */ u8 variant;
    /* 0x15 */ u8 cur;

    WorldObject();
    void release();
    s32 update(s32 steps);
    s32 draw();
    virtual ~WorldObject();
    virtual s32 load(ObjectDesc* desc, u8 variant, s32 binary);
    virtual s32 collideSphere(GolWorldEntity* other, f32* depth, Vec3f* normal, Vec3f* point);
    virtual s32 collide(WorldObject* other, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ);
    virtual s32 collideParts(WorldObject* other, f32* depth, Vec3f* normal, Vec3f point, s32 useZ);
    virtual s32 isAnimated();
    virtual void showPart(s32 index); // shows objs[index]

    void setMaterialTable(void* materials);
};
SIZE_ASSERT(WorldObject, 0x18);

#endif
