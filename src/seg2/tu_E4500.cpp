#include "common.h"
#include "types/unk_8011C13C.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C13C)
Unk_8011C13C::~Unk_8011C13C() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4500", func_8011C120);
#endif

Unk_8011C13C::Unk_8011C13C() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk1C = 0x60000;
}
