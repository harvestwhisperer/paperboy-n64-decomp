#include "common.h"
#include "types/sfx.h"
#include "src/main/sfx_bank.h"
#include "src/main/name_utils.h"

u32 gSfxVariantCounter = 0;

SfxBank::SfxBank() {
    this->loaded = 0;
    this->count = 0;
    this->unk6 = 0;
    this->sounds = NULL;
    this->ids = NULL;
}

SfxBank::~SfxBank() {
}

void SfxBank::setName(const char* name) {
    this->loaded = 1;
    Name8_ToBaseName(this->name, name);
}

void SfxBank::release() {
    this->loaded = 0;
    if (this->count != 0) {
        if (this->sounds != NULL) {
            delete[] this->sounds;
        }
        if (this->ids != NULL) {
            delete[] this->ids;
        }
    }
}

void SfxBank::allocate(s32 count) {
    if (count != 0) {
        this->count = count;
        this->sounds = new SfxSound*[count];
        this->ids = new u16[count];
    }
}

// The sound for `id`; a sound with variants yields one of them in turn.
SfxSound* SfxBank::find(u16 id) {
    u32 i;

    for (i = 0; i < this->count; i++) {
        if (this->ids[i] == id) {
            SfxSound* sound = this->sounds[i];

            if (sound != NULL && sound->variantCount != 0) {
                s32 n = gSfxVariantCounter++ % (u32)(sound->variantCount + 1) - 1;

                while (n != -1) {
                    sound = sound->variant;
                    n--;
                }
            }
            return sound;
        }
    }
    return NULL;
}

void SfxBank::setEntry(s32 index, u16 id, SfxSound* sound) {
    this->ids[index] = id;
    this->sounds[index] = sound;
}
