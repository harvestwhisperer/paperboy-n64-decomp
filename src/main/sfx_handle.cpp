#include "common.h"
#include "types/sfx.h"
#include "src/main/sfx_handle.h"
#include "src/main/sfx_player.h"
#include "src/main/sfx_bank_list.h"
#include "src/main/name_utils.h"

u32 gSfxVariantCounter = 0;

void SfxHandle::setVolume(GameObject* owner, s32 id, f32 volume) {
    SfxSound* sound = this->bank->find(id);

    if (sound != NULL) {
        SfxPlayer* player;
        s32 data = sound->effect;
        player = gSfxPlayer;
        player->setSoundVolume(owner, this->pos, data, sound, volume);
    }
}

s32 SfxHandle::isPlaying(GameObject* owner, s32 id) {
    SfxSound* sound = this->bank->find(id);

    if (sound != NULL) {
        SfxPlayer* player;
        s32 data = sound->effect;
        player = gSfxPlayer;
        return player->isSoundPlaying(owner, this->pos, data, sound);
    }
    return 0;
}

void SfxHandle::stopLooping() {
    gSfxPlayer->stopLoopingAt(this->pos);
}

void SfxHandle::stop() {
    gSfxPlayer->stopAt(this->pos);
}

s32 SfxHandle::hasSound(s32 id) {
    return this->bank->find(id) != NULL;
}

void SfxHandle::play(GameObject* owner, s32 id) {
    SfxSound* sound = this->bank->find(id);

    if (sound != NULL) {
        SfxPlayer* player;
        s32 data = sound->effect;
        player = gSfxPlayer;
        player->play(owner, this->pos, data, sound);
    }
}

void SfxHandle::close() {
    this->active = 0;
    if (this->bank != NULL) {
        this->stop();
    }
    this->bank = NULL;
    this->pos = NULL;
}

// Opens the bank `bankName` (loading it if needed) at `pos`.
void SfxHandle::open(const char* bankName, Vec3f* pos) {
    SfxBankList* banks = gSfxBankList;

    this->active = 1;
    if (*bankName != '\0') {
        this->bank = banks->get(bankName);
        if (this->bank != NULL) {
            this->pos = pos;
        }
    }
}


SfxHandle::~SfxHandle() {
}

SfxHandle::SfxHandle() {
    this->active = 0;
    this->pos = NULL;
    this->bank = NULL;
}

void SfxBank::setEntry(s32 index, u16 id, SfxSound* sound) {
    this->ids[index] = id;
    this->sounds[index] = sound;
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

void SfxBank::allocate(s32 count) {
    if (count != 0) {
        this->count = count;
        this->sounds = new SfxSound*[count];
        this->ids = new u16[count];
    }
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

void SfxBank::setName(const char* name) {
    this->loaded = 1;
    Name8_ToBaseName(this->name, name);
}


SfxBank::~SfxBank() {
}

SfxBank::SfxBank() {
    this->loaded = 0;
    this->count = 0;
    this->unk6 = 0;
    this->sounds = NULL;
    this->ids = NULL;
}
