#include "common.h"
#include "types/sfx.h"

SfxSound::SfxSound() {
    this->next = NULL;
    this->variant = NULL;
    this->atPlayer = 0;
    this->variantCount = 0;
    this->name[0] = 0;
}
