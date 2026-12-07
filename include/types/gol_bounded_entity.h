#ifndef GOL_BOUNDED_ENTITY_H
#define GOL_BOUNDED_ENTITY_H

#include "common.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_oriented_entity.h"

struct GolBoundedEntity : public GolOrientedEntity {
    /* 0x64 */ GolBoundingVolume* boundingVolume;
    /* 0x68 */ char pad68[4];
    /* 0x6C */ s32 unk6C;

    GolBoundedEntity();
    s32 rayTest(Vec3f* a, Vec3f* b, GolTriangle* triData, Vec3f* hitPoint, s32* hitIndex);
    void clearVolume();
    void setVolume(GolBoundingVolume* j);
};

#endif
