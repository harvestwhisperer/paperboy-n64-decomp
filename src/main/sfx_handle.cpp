#include "common.h"
#include "types/sfx.h"
#include "src/main/sfx_handle.h"
#include "src/main/sfx_player.h"
#include "src/main/sfx_bank_list.h"

SfxHandle::SfxHandle() {
    this->active = 0;
    this->pos = NULL;
    this->bank = NULL;
}

SfxHandle::~SfxHandle() {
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

void SfxHandle::close() {
    this->active = 0;
    if (this->bank != NULL) {
        this->stop();
    }
    this->bank = NULL;
    this->pos = NULL;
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

s32 SfxHandle::hasSound(s32 id) {
    return this->bank->find(id) != NULL;
}

void SfxHandle::stop() {
    gSfxPlayer->stopAt(this->pos);
}

void SfxHandle::stopLooping() {
    gSfxPlayer->stopLoopingAt(this->pos);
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

void SfxHandle::setVolume(GameObject* owner, s32 id, f32 volume) {
    SfxSound* sound = this->bank->find(id);

    if (sound != NULL) {
        SfxPlayer* player;
        s32 data = sound->effect;
        player = gSfxPlayer;
        player->setSoundVolume(owner, this->pos, data, sound, volume);
    }
}
