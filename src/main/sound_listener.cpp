#include "common.h"
#include "types/audio.h"

SoundListener::SoundListener() {
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
    this->unk18.x = 1.0f;
    this->unk18.y = 0.0f;
    this->unk18.z = 0.0f;
    this->unk24.x = 0.0f;
    this->unk24.y = 0.0f;
    this->unk24.z = 1.0f;
    this->unk30.x = 0.0f;
    this->unk30.y = 1.0f;
    this->unk30.z = 0.0f;
    this->speedOfSound = 343.0f;
    this->maxSpeed = 171.5f;
    this->unk44 = 1;
}
