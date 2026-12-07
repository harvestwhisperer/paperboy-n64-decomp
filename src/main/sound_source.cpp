#include "common.h"
#include "types/audio.h"
#include "ultra_gu.h"

static inline f32 dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#ifdef NON_MATCHING
// Volume, pan and Doppler pitch with the source position relative to the listener.
void SoundSource::computeWithoutListener() {  // differs: the zero constant lives in one callee-saved register; the ROM reloads it after the pan
    Vec3f dir;
    f32 dist2 = dot(&this->pos, &this->pos);
    f32 side2 = this->pos.y * this->pos.y;
    f32 pan;
    f32 dist;
    f32 speed;

    if (dist2 <= this->minDist2) {
        this->outVolume = this->volume;
    } else if (this->maxDist2 <= dist2) {
        this->outVolume = 0.0f;
        return;
    } else {
        this->outVolume = this->minDist2 * this->volume / dist2;
    }
    if (this->outVolume != 0.0f) {
        if (dist2 == 0.0f) {
            this->outPan = 0.0f;
            this->outPitch = this->pitch;
        } else {
            pan = 0.7f;
            if (this->pos.y > 0.0f) {
                pan = -0.7f;
            }
            this->outPan = side2 / dist2 * pan + 0.0f;
            dist = sqrtf(dist2);
            if (dist != 0.0f) {
                scale(&dir, &this->pos, -1.0f / dist);
                speed = dot(&this->vel, &dir);
                if (speed > 171.5f) {
                    speed = 171.5f;
                }
                this->outPitch = this->pitch * 343.0f / (343.0f - speed);
            } else {
                this->outPitch = this->pitch;
            }
        }
    }
}
#else
INCLUDE_ASM("src/main/sound_source", computeWithoutListener__11SoundSource);
#endif

#ifdef NON_MATCHING
// Volume, pan and Doppler pitch as heard by one listener.
void SoundSource::computeForListener(SoundListener* listener) {  // differs: one more callee-saved register; same zero-constant reuse as computeWithoutListener
    Vec3f rel;
    Vec3f axis;
    Vec3f lvel;
    Vec3f lpos;
    Vec3f relVel;
    Vec3f dir;
    f32 dist2;
    f32 side;
    f32 pan;
    f32 dist;
    f32 speed;

    lpos = listener->pos;
    sub(&rel, &this->pos, &lpos);
    dist2 = dot(&rel, &rel);
    if (dist2 <= this->minDist2) {
        this->outVolume = this->volume;
    } else if (this->maxDist2 <= dist2) {
        this->outVolume = 0.0f;
        return;
    } else {
        this->outVolume = this->volume * (1.0f - (dist2 - this->minDist2) / (this->maxDist2 - this->minDist2));
    }
    if (this->outVolume != 0.0f) {
        if (dist2 == 0.0f) {
            this->outPan = 0.0f;
            this->outPitch = this->pitch;
        } else {
            axis = listener->unk30;
            side = dot(&axis, &rel);
            pan = 0.7f;
            if (side > 0.0f) {
                pan = -0.7f;
            }
            this->outPan = side * pan * (side / dist2) + 0.0f;
            dist = sqrtf(dist2);
            if (dist != 0.0f) {
                lvel.x = listener->vel.x;
                lvel.y = listener->vel.y;
                lvel.z = listener->vel.z;
                sub(&relVel, &this->vel, &lvel);
                scale(&dir, &rel, -1.0f / dist);
                speed = dot(&relVel, &dir);
                if (speed > listener->maxSpeed) {
                    speed = listener->maxSpeed;
                }
                this->outPitch = this->pitch * listener->speedOfSound / (listener->speedOfSound - speed);
            } else {
                this->outPitch = this->pitch;
            }
        }
    }
}
#else
INCLUDE_ASM("src/main/sound_source", computeForListener__11SoundSourceP13SoundListener);
#endif

INCLUDE_RODATA("src/main/sound_source", _vt.11SoundSource);

f32 SoundSource::getVolume() {
    f32 master = this->getBank()->getDriver()->unkC;
    return this->volume / master;
}

void SoundSource::setVolume(f32 volume) {
    this->volume = volume * this->getBank()->getDriver()->unkC;
}

void SoundSource::setPriority(s32) {
}

MusSoundBank* SoundSource::getBank() {
    return NULL;
}

s32 SoundSource::isPlaying() {
    return 0;
}

void SoundSource::stop() {
}

void SoundSource::start(s32) {
}

#ifdef NON_MATCHING
// Mixes the sound as heard by every active listener: the loudest volume, pan and pitch weighted
// by volume.
void SoundSource::update(SoundListener* listeners) {  // differs: maxVol/sumVol/sumPan initialised from the zero in another order
    SoundListener* l = listeners;
    s32 n;

    if (l == NULL) {
        this->computeWithoutListener();
        return;
    }
    n = 0;
    if (l->activeNext == NULL) {
        this->computeForListener(l);
        return;
    }
    {
        f32 maxVol;
        f32 sumPan;
        f32 sumPitch;
        f32 sumVol;

        sumPitch = 0.0f;
        sumVol = 0.0f;
        sumPan = 0.0f;
        maxVol = 0.0f;

        do {
            this->computeForListener(l);
            if (this->outVolume != 0.0f) {
                n++;
                if (maxVol < this->outVolume) {
                    maxVol = this->outVolume;
                }
                sumVol += this->outVolume;
                sumPan += this->outPan * this->outVolume;
                sumPitch += this->outPitch * this->outVolume;
            }
            l = l->activeNext;
        } while (l != NULL);
        if (n != 0) {
            this->outPan = sumPan / sumVol;
            this->outVolume = maxVol;
            this->outPitch = sumPitch / sumVol;
        } else {
            this->outVolume = 0.0f;
            this->outPan = 0.0f;
            this->outPitch = 1.0f;
        }
    }
}
#else
INCLUDE_ASM("src/main/sound_source", update__11SoundSourceP13SoundListener);
#endif

SoundSource::~SoundSource() {
}

SoundSource::SoundSource() {
    this->outPan = 0.0f;
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
    this->volume = 1.0f;
    this->pitch = 1.0f;
    this->outVolume = 1.0f;
    this->outPitch = 1.0f;
    this->minDist2 = 8.0f;
    this->maxDist2 = 1024.0f;
}

void SoundSource::setDistances(f32 minDist, f32 maxDist) {
    this->minDist2 = minDist * minDist;
    this->maxDist2 = maxDist * maxDist;
}

void SoundSource::getVelocity(Vec3f* out) {
    out->x = this->vel.x;
    out->y = this->vel.y;
    out->z = this->vel.z;
}

void SoundSource::setVelocity(Vec3f* vel) {
    this->vel.x = vel->x;
    this->vel.y = vel->y;
    this->vel.z = vel->z;
}

void SoundSource::getPosition(Vec3f* out) {
    *out = this->pos;
}

void SoundSource::setPosition(Vec3f* pos) {
    this->pos = *pos;
}

f32 SoundSource::getOutPan() {
    return this->outPan;
}

f32 SoundSource::getOutPitch() {
    return this->outPitch;
}

f32 SoundSource::getPitch() {
    return this->pitch;
}

void SoundSource::setPitch(f32 pitch) {
    this->pitch = pitch;
}

f32 SoundSource::getOutVolume() {
    return this->outVolume;
}
