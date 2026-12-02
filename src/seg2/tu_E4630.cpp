#include "common.h"
#include "types/unk_8011C26C.h"


Unk_8011C26C::~Unk_8011C26C() {
}

Unk_8011C26C::Unk_8011C26C() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk34 = 0;
    unk2C[0] = '\0';
    unk38.clear();
    unk1C = 0x20000;
}


Unk_8011C2DC::~Unk_8011C2DC() {
}

Unk_8011C2DC::Unk_8011C2DC() {
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30[0] = '\0';
    unk38.clear();
    unk1C = 0x10000;
}
