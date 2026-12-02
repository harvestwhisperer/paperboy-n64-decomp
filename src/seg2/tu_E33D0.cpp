#include "common.h"
#include "types/unk_8011B00C.h"


Unk_8011B00C::~Unk_8011B00C() {
}

Unk_8011B00C::Unk_8011B00C() {
    unk40 = 0;
    unk20[0] = '\0';
    unk28.clear();
    unk34.clear();
    unk1C = 0x40000;
}
