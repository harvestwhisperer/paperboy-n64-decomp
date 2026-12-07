#include "common.h"
#include "types/unk_8011CB30.h"
#include "src/seg2/tu_E4DB0.h"

Unk_8011CB30* D_80129590 = NULL;

void Unk_8011CB30::func_8011C9D0(void* arg) {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].func_8011C930(arg);
    }
}

void Unk_8011CB30::func_8011CA24() {
}

void Unk_8011CB30::func_8011CA2C() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].func_8011C938();
    }
}

void Unk_8011CB30::func_8011CA70() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].func_8011C978(i);
    }
}


Unk_8011CB30::~Unk_8011CB30() {
    D_80129590 = NULL;
}

Unk_8011CB30::Unk_8011CB30() {
    D_80129590 = this;
}
