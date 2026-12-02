#include "common.h"
#include "types/unk_8011C26C.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C26C)
Unk_8011C26C::~Unk_8011C26C() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4630", func_8011C250);
#endif

Unk_8011C26C::Unk_8011C26C() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk34 = 0;
    unk2C[0] = '\0';
    unk38.clear();
    unk1C = 0x20000;
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C2DC)
Unk_8011C2DC::~Unk_8011C2DC() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4630", func_8011C2C0);
#endif

Unk_8011C2DC::Unk_8011C2DC() {
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30[0] = '\0';
    unk38.clear();
    unk1C = 0x10000;
}
