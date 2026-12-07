#include "common.h"
#include "types/cinema_positional_sound.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/audio.h"
#include "types/mus_sound_source.h"

// Parses the element's block: distances (0x37, 0x38), where it plays (0x39..0x3B), the sound
// element's tokens and the common ones; it needs a bank.
void CinemaPositionalSound::parsePositional(GolFileParser* parser, CinemaScene* player) {
    s32 token;

    if (bank != NULL) {
        resetPositional();
    }
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x37:
                minDist = parser->readFloat();
                break;
            case 0x38:
                maxDist = parser->readFloat();
                break;
            case 0x39:
                pos.x = parser->readFloat();
                pos.y = parser->readFloat();
                pos.z = parser->readFloat();
                flags |= 1;
                break;
            case 0x3A:
                flags |= 2;
                flags &= ~4;
                break;
            case 0x3B:
                joint = parser->readInt();
                flags |= 4;
                flags &= ~2;
                break;
            default:
                if (!parseSoundToken(parser, player, token)) {
                    parseModel(parser, player, token);
                }
                break;
        }
    }
    if (bank == NULL) {
        parser->parseError(0x13);
    }
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/cinema_positional_sound", _vt.21CinemaPositionalSound);

static inline void setDistances(SoundSource* source, f32 minDist, f32 maxDist) {
    source->minDist2 = minDist * minDist;
    source->maxDist2 = maxDist * maxDist;
}

static inline void setVelocity(SoundSource* source, Vec3f* vel) {
    source->vel.x = vel->x;
    source->vel.y = vel->y;
    source->vel.z = vel->z;
}

// Starts the sound source at `at` (or at `pos`).
static inline void startSound(CinemaPositionalSound* e, Vec3f* at) {
    e->sound = e->bank->createSource(e->effect);
    e->sound->start(e->loop);
    e->voice->setVolume(e->volume);
    e->sound->pitch = e->pitch;
    setDistances(e->sound, e->minDist, e->maxDist);
    e->flags &= ~8;
    if (e->flags & 1) {
        e->sound->pos = e->pos;
    } else {
        e->sound->pos = *at;
    }
}

// Place: starts at the event's position unless the element follows an object or `pos`.
void CinemaPositionalSound::startAt(Vec3f* at, Vec3f* a, Vec3f* b) {
    if (sound == NULL) {
        if (entity != NULL || (flags & 1)) {
            begin();
        } else {
            startSound(this, at);
        }
    }
}

// Follows the object or joint while the sound plays; stops when it has finished.
void CinemaPositionalSound::updatePositional() {
    Vec3f at;
    Vec3f vel;
    GolWorldEntity* src;

    if (sound != NULL) {
        if (sound->isPlaying() != 0) {
            flags |= 8;
        } else if (flags & 8) {
            stop();
            return;
        }
        if (flags & 4) {
            getJointPosition(joint, &at);
            sound->pos = at;
            src = jointed;
        } else if (flags & 2) {
            entity->getPosition(&at);
            sound->pos = at;
            src = entity;
        } else {
            return;
        }
        vel.x = src->vel.x;
        vel.y = src->vel.y;
        vel.z = src->vel.z;
        setVelocity(sound, &vel);
    }
}

// Gives the sound source back to the bank.
void CinemaPositionalSound::stop() {
    if (sound != NULL) {
        flags &= ~8;
        bank->destroySource(sound);
        sound = NULL;
    }
}

void CinemaPositionalSound::attachJointed(GolModelEntity* jointed) {
    if (sound == NULL) {
        if (this->jointed == NULL) {
            this->jointed = jointed;
            this->entity = jointed;
        }
        begin();
    }
}

void CinemaPositionalSound::attachEntity(GolWorldEntity* entity) {
    if (sound == NULL) {
        if (this->entity == NULL) {
            this->entity = entity;
        }
        begin();
    }
}

void CinemaPositionalSound::startSourceAt(Vec3f* at) {
    if (sound == NULL) {
        startSound(this, at);
    }
}

// Starts at the joint, at `pos` or at the object (with its velocity).
void CinemaPositionalSound::begin() {
    Vec3f at;
    Vec3f vel;
    GolWorldEntity* src;

    if (sound == NULL) {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        if ((flags & 4) && jointed != NULL) {
            getJointPosition(joint, &at);
            src = jointed;
            goto copyVel;
        } else if (flags & 1) {
            at = pos;
        } else if (entity != NULL) {
            entity->getPosition(&at);
            src = entity;
        copyVel:
            vel.x = src->vel.x;
            vel.y = src->vel.y;
            vel.z = src->vel.z;
        } else {
            at.x = 0.0f;
            at.y = 0.0f;
            at.z = 0.0f;
        }
        startSourceAt(&at);
        setVelocity(sound, &vel);
    }
}

void CinemaPositionalSound::resetPositional() {
    sound = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    flags = 0;
    joint = 0;
    minDist = 100.0f;
    maxDist = 500.0f;
    initSound();
    reset();
}

void CinemaPositionalSound::initPositional() {
    sound = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    flags = 0;
    joint = 0;
    minDist = 100.0f;
    maxDist = 500.0f;
    initSound();
    reset();
}

CinemaPositionalSound::CinemaPositionalSound() {
    initPositional();
}

// The compiler's implicit destructor (_._21CinemaPositionalSound), emitted with the vtable.
INCLUDE_ASM("src/seg3/cinema_positional_sound", _._21CinemaPositionalSound);
