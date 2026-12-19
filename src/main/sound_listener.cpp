#include "common.h"
#include "types/audio.h"

SoundListener::SoundListener() {
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
    this->forward.x = 1.0f;
    this->forward.y = 0.0f;
    this->forward.z = 0.0f;
    this->up.x = 0.0f;
    this->up.y = 0.0f;
    this->up.z = 1.0f;
    this->left.x = 0.0f;
    this->left.y = 1.0f;
    this->left.z = 0.0f;
    this->speedOfSound = 343.0f;
    this->maxSpeed = 171.5f;
    this->changed = 1;
}
