#include "common.h"
#include "types/unk_8011C0CC.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C0CC)
Unk_8011C0CC::~Unk_8011C0CC() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4490", func_8011C0B0);
#endif

Unk_8011C0CC::Unk_8011C0CC() {
    unk28 = 0;
    unk2C = 0;
    unk20[0] = '\0';
    unk30.clear();
    unk1C = 0x50000;
}
