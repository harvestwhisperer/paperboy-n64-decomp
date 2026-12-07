#include "common.h"
#include "types/gol_bounded_entity.h"

s32 GolBoundedEntity::func_8011F070(Vec3f* a, Vec3f* b, TriData* triData, Vec3f* hitPoint, s32* hitIndex) {
    Vec3f localA;
    Vec3f localB;
    vfunc13(a, &localA);
    vfunc13(b, &localB);
    return boundingVolume->func_8011F7B4(&localA, &localB, triData, hitPoint, hitIndex, NULL);
}

void GolBoundedEntity::func_8011F118() {
    boundingVolume = NULL;
    unk6C = 0;
}

void GolBoundedEntity::func_8011F124(GolBoundingVolume* j) {
    boundingVolume = j;
}

GolBoundedEntity::GolBoundedEntity() {
    boundingVolume = NULL;
    unk6C = 0;
}
