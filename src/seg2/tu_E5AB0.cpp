#include "common.h"
#include "types/gol_bounded_entity.h"

INCLUDE_RODATA("src/seg2/tu_E5AB0", D_800BCBD0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011D6D0);

INCLUDE_RODATA("src/seg2/tu_E5AB0", D_800BCBE0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011D8B0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011DAF0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011DC28);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E138);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E3E0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E684);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E974);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EC68);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EC74);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011ED0C);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EE50);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EEC4);

INCLUDE_RODATA("src/seg2/tu_E5AB0", D_800BCC90);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EF88);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011EFD8);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F014);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F030);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F03C);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F048);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F058);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F064);

void GolBoundedEntity::func_8011F070(Vec3f* a, Vec3f* b, TriData* triData, Vec3f* hitPoint, s32* hitIndex) {
    Vec3f localA;
    Vec3f localB;
    vfunc13(a, &localA);
    vfunc13(b, &localB);
    boundingVolume->func_8011F7B4(&localA, &localB, triData, hitPoint, hitIndex, NULL);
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
