#include "common.h"
#include "types/cinema_positional_sound.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/audio.h"
#include "types/mus_sound_source.h"
#include "ids/tokens/ceb.h"

// Parses the element's block: distances (MinDistance, MaxDistance), where it plays (Position,
// FollowObject, Joint), the sound element's tokens and the common ones; it needs a bank.
void CinemaPositionalSound::parsePositional(GolFileParser* parser, CinemaScene* player) {
    s32 token;

    if (bank != NULL) {
        resetPositional();
    }
    parser->expectToken(TOKEN_OPEN_BRACE);
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CEB_MinDistance:
                minDist = parser->readFloat();
                break;
            case CEB_MaxDistance:
                maxDist = parser->readFloat();
                break;
            case CEB_Position:
                pos.x = parser->readFloat();
                pos.y = parser->readFloat();
                pos.z = parser->readFloat();
                flags |= CINESOUND_POSITION;
                break;
            case CEB_FollowObject:
                flags |= CINESOUND_FOLLOW_OBJECT;
                flags &= ~CINESOUND_JOINT;
                break;
            case CEB_Joint:
                joint = parser->readInt();
                flags |= CINESOUND_JOINT;
                flags &= ~CINESOUND_FOLLOW_OBJECT;
                break;
            default:
                if (!parseSoundToken(parser, player, token)) {
                    parseModel(parser, player, token);
                }
                break;
        }
    }
    if (bank == NULL) {
        parser->parseError(PARSEERR_EXPECTED_KEYWORD);
    }
}

static inline void setDistances(SoundSource* source, f32 minDist, f32 maxDist) {
    source->minDist2 = minDist * minDist;
    source->maxDist2 = maxDist * maxDist;
}

static inline void setPitch(SoundSource* source, f32 pitch) {
    source->pitch = pitch;
}

static inline void setPosition(SoundSource* source, Vec3f* pos) {
    source->pos = *pos;
}

static inline void setVelocity(SoundSource* source, Vec3f* vel) {
    source->vel.x = vel->x;
    source->vel.y = vel->y;
    source->vel.z = vel->z;
}

CinemaPositionalSound::CinemaPositionalSound() {
    initPositional();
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

// Starts at the joint, at `pos` or at the object (with its velocity).
void CinemaPositionalSound::begin() {
    Vec3f at;
    Vec3f vel;
    GolWorldEntity* src;

    if (sound == NULL) {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        if ((flags & CINESOUND_JOINT) && jointed != NULL) {
            getJointPosition(joint, &at);
            src = jointed;
            goto copyVel;
        } else if (flags & CINESOUND_POSITION) {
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

// Starts the sound source at `at` (or at `pos`).
void CinemaPositionalSound::startSourceAt(Vec3f* at) {
    if (sound == NULL) {
        sound = bank->createSource(effect);
        sound->start(loop);
        voice->setVolume(volume);
        setPitch(sound, pitch);
        setDistances(sound, minDist, maxDist);
        flags &= ~CINESOUND_PLAYING;
        if (flags & CINESOUND_POSITION) {
            setPosition(sound, &pos);
        } else {
            setPosition(sound, at);
        }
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

void CinemaPositionalSound::attachJointed(GolModelEntity* jointed) {
    if (sound == NULL) {
        if (this->jointed == NULL) {
            this->jointed = jointed;
            this->entity = jointed;
        }
        begin();
    }
}

// Gives the sound source back to the bank.
void CinemaPositionalSound::stop() {
    if (sound != NULL) {
        flags &= ~CINESOUND_PLAYING;
        bank->destroySource(sound);
        sound = NULL;
    }
}

// Place: starts at the event's position unless the element follows an object or `pos`.
void CinemaPositionalSound::startAt(Vec3f* at, Vec3f* a, Vec3f* b) {
    if (sound == NULL) {
        if (entity != NULL || (flags & CINESOUND_POSITION)) {
            begin();
        } else {
            startSourceAt(at);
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
            flags |= CINESOUND_PLAYING;
        } else if (flags & CINESOUND_PLAYING) {
            stop();
            return;
        }
        if (flags & CINESOUND_JOINT) {
            getJointPosition(joint, &at);
            sound->pos = at;
            src = jointed;
        } else if (flags & CINESOUND_FOLLOW_OBJECT) {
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
