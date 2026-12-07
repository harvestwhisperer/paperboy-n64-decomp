#ifndef WORLD_COLLISION_H
#define WORLD_COLLISION_H

#include "common.h"
#include "types/vector.h"
#include "types/gol_bounding_volume.h"

class CollideObject;
class GameObject;

// A vector built zeroed and then filled (world_collision and collision_grid build their ray ends with it;
// route_map, ui_model_item, player, stationary_motion and seg3 call memset the same way).
struct ClearedVec3 : public Vec3f {
    ClearedVec3(const f32& ax, const f32& ay, const f32& az) {
        memset(this, 0, sizeof(ClearedVec3));
        x = ax;
        y = ay;
        z = az;
    }
    ClearedVec3() {
        memset(this, 0, sizeof(ClearedVec3));
    }
};

// A point that follows the ground of the world's collision geometry (made by the player and
// the effect objects): where it is and was, the ground point and the triangle under it, the
// ground's normal, whether it stands on that triangle and the triangle's index.
// What a ground query found (GroundProbe::surface, the material's unk10): a kind word, and a
// word at 0x20 (the player tests both).
struct GroundSurface {
    /* 0x00 */ s32 kind;
    /* 0x04 */ u8 pad4[0x20 - 0x4];
    /* 0x20 */ s32 unk20;
};

class GroundProbe {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f prev;
    /* 0x18 */ Vec3f ground;
    /* 0x24 */ GolTriangle tri;
    /* 0x58 */ Vec3f normal;
    /* 0x64 */ s32 onGround;
    /* 0x68 */ GroundSurface* surface;

    GroundProbe();
    void reset();
};
SIZE_ASSERT(GroundProbe, 0x6C);

// world_collision: ground and ray queries against the collision geometry of the world object set by
// setWorld (an CollideObject whose carried object's track object is the geometry); the base of CollisionManager (collision_manager), whose one
// instance is also D_801286B0.
class WorldCollision {
  public:
    /* 0x0 */ CollideObject* world;

    WorldCollision();
    ~WorldCollision();

    s32 testAndSeparate(GameObject* a, GameObject* b);
    s32 followGround(GroundProbe* p);
    void snapToGround(Vec3f* pos, GolTriangle* tri, Vec3f* out, s32 useTri, s32 far);
    s32 rayCast(Vec3f* a, Vec3f* b, GolTriangle* tri, Vec3f* hit, Vec3f* normal, s32* index);
    s32 rayCastLocal(Vec3f* a, Vec3f* b, GolTriangle* tri, Vec3f* hit);
    void setWorld(CollideObject* world);
    void onFrame();
    void onReset();
    s32 liftToGround(Vec3f* pos);
};
SIZE_ASSERT(WorldCollision, 0x4);

#endif
