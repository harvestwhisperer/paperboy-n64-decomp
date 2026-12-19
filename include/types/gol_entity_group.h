#ifndef GOL_ENTITY_GROUP_H
#define GOL_ENTITY_GROUP_H

#include "common.h"
#include "types/gol_world_entity.h"

// A group of world entities that moves as one: its position is the children's centre and its
// radius encloses theirs (computeBounds); moves, draws and per-frame updates go to every child, queries
// to the first. The child array (`capacity`) comes from the heap gEntityGroupHeapId selects.
class GolEntityGroup : public GolWorldEntity {
  public:
    /* 0x34 */ u32 capacity;
    /* 0x38 */ f32 invCount; // 1 / count
    /* 0x3C */ s32 count;
    /* 0x40 */ GolWorldEntity** children;

    void computeBounds();
    void update(s32 steps);
    void restoreColors();
    void adjustColors(VertexColorAdjust* arg);
    void getRotation(Mat3f* out);
    void setRotation(Mat3f* mat);
    void getAxes(Vec3f* scale, Vec3f* translation);
    void setOrientation(Vec3f* dir, Vec3f* up);
    void getPosition(Vec3f* out);
    void setPosition(Vec3f* v);
    void worldToLocalDir(Vec3f* src, Vec3f* dst);
    void localToWorldDir(Vec3f* src, Vec3f* dst);
    void worldToLocal(Vec3f* a, Vec3f* out);
    void localToWorld(Vec3f* a, Vec3f* out);
    void draw(GolRenderDevice* dev);
    virtual ~GolEntityGroup();
    GolEntityGroup();

    void addChild(GolWorldEntity* child);   // adds a child
    void freeChildren();                        // frees the array
    void allocChildren(u32 capacity);            // allocates it
    GolWorldEntity* getChild(u32 index);
    s32 getCount();
    u32 getCapacity();
    s32 hasChildren();
};
SIZE_ASSERT(GolEntityGroup, 0x44);

#endif
