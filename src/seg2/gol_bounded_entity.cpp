#include "common.h"
#include "types/gol_bounded_entity.h"

GolBoundedEntity::GolBoundedEntity() {
    boundingVolume = NULL;
    unk6C = 0;
}

void GolBoundedEntity::setVolume(GolBoundingVolume* j) {
    boundingVolume = j;
}

void GolBoundedEntity::clearVolume() {
    boundingVolume = NULL;
    unk6C = 0;
}

s32 GolBoundedEntity::rayTest(Vec3f* a, Vec3f* b, GolTriangle* triData, Vec3f* hitPoint, s32* hitIndex) {
    Vec3f localA;
    Vec3f localB;
    worldToLocal(a, &localA);
    worldToLocal(b, &localB);
    return boundingVolume->rayTest(&localA, &localB, triData, hitPoint, hitIndex, NULL);
}
