#include "common.h"
#include "types/unk_8011C34C.h"

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C34C)
Unk_8011C34C::~Unk_8011C34C() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4710", func_8011C330);
#endif

Unk_8011C34C::Unk_8011C34C() {
    u32 i;

    unk28 = 3;
    unk2C = 3;
    unk30 = 1;
    count = 16;
    handles = NULL;
    unk34 = 1.0f;
    for (i = 0; i < 6; i++) {
        unk38[i].unk0 = 1.0f;
        unk38[i].unk4 = 0;
    }
    unk1C = 0x70000;
    unk6C = 0;
    unk20[0] = '\0';
    unk68 = 1.0f;
    unk70.clear();
}
