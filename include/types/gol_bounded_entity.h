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
    void func_8011F070(Vec3f* a, Vec3f* b, TriData* triData, Vec3f* hitPoint, s32* hitIndex) asm("func_8011F070");
    void func_8011F118() asm("func_8011F118");
    void func_8011F124(GolBoundingVolume* j) asm("func_8011F124");
};

#endif
