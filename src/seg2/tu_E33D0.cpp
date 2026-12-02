#include "common.h"
#include "types/unk_8011B00C.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011B00C)
Unk_8011B00C::~Unk_8011B00C() {
}
#else
INCLUDE_ASM("src/seg2/tu_E33D0", func_8011AFF0);
#endif

Unk_8011B00C::Unk_8011B00C() {
    unk40 = 0;
    unk20[0] = '\0';
    unk28.clear();
    unk34.clear();
    unk1C = 0x40000;
}
