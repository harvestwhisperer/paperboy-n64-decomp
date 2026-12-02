#include "common.h"
#include "types/unk_8011C19C.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C19C)
Unk_8011C19C::~Unk_8011C19C() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4560", func_8011C180);
#endif

Unk_8011C19C::Unk_8011C19C() {
    unk40 = 30;
    unk44 = 1;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk48.clear();
    unk54.clear();
    unk60.clear();
    unk74.clear();
    unk6C[0] = '\0';
    unk1C = 0x30000;
}
