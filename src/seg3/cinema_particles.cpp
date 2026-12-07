#include "common.h"
#include "types/cinema_particles.h"
#include "types/cinema_scene.h"
#include "types/particle_effect_set.h"
#include "types/particle_emitter.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"

// Parses the element's block: the effect (0x3D: `.emb` set index and name), position (0x39),
// axes (0x3E), flag 4 (0x3A), joint (0x3B) and the common tokens.
void CinemaParticles::parseParticles(GolFileParser* parser, CinemaScene* scene) {
    u32 token;
    u32 index;

    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x3D:
                index = parser->readInt();
                if (index >= scene->embCount) {
                    parser->parseError(0xF);
                }
                emb = &scene->embs[index];
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            case 0x39:
                pos.x = parser->readFloat();
                pos.y = parser->readFloat();
                pos.z = parser->readFloat();
                flags |= 1;
                break;
            case 0x3E:
                forward.x = parser->readFloat();
                forward.y = parser->readFloat();
                forward.z = parser->readFloat();
                up.x = parser->readFloat();
                up.y = parser->readFloat();
                up.z = parser->readFloat();
                flags |= 2;
                break;
            case 0x3A:
                flags |= 4;
                break;
            case 0x3B:
                joint = parser->readInt();
                flags |= 8;
                break;
            default:
                parseModel(parser, scene, token);
                break;
        }
    }
}

static inline void setPos(EmitterSlot* slot, Vec3f* p) {
    if (slot->emitter != NULL) {
        slot->emitter->setPosition(p);
    }
}

static inline void setAxes(EmitterSlot* slot, Vec3f* forward, Vec3f* up) {
    if (slot->emitter != NULL) {
        slot->emitter->orient(forward, up);
    }
}

// Keeps a running effect on its joint.
void CinemaParticles::update(s32 dt) {
    Vec3f fwd;
    Vec3f upAxis;
    Vec3f p;

    if (slot != NULL && (flags & 8) && jointed != NULL) {
        getJointPosition(joint, &p);
        getJointAxes(joint, &fwd, &upAxis);
        setPos(slot, &p);
        setAxes(slot, &fwd, &upAxis);
    }
}

void CinemaParticles::stop() {
    if (slot != NULL) {
        emb->stopEffect(slot);
        slot = NULL;
    }
}

void CinemaParticles::startEffect() {
    slot = emb->startEffect(name, &pos, &forward, &up);
}

void CinemaParticles::attachJointed(GolModelEntity* jointed) {
    if (slot == NULL) {
        if (this->jointed == NULL) {
            this->jointed = jointed;
        }
        begin();
    }
}

void CinemaParticles::attachEntity(GolWorldEntity* entity) {
    if (slot == NULL) {
        if (this->entity == NULL) {
            this->entity = entity;
        }
        begin();
    }
}

// Starts the effect: on the joint, or at the position and axes given in the file, else those
// of the attached object, else those of the event.
void CinemaParticles::startAt(Vec3f* pos, Vec3f* a, Vec3f* b) {
    if (slot == NULL) {
        if ((flags & 8) && jointed != NULL) {
            getJointPosition(joint, &this->pos);
            getJointAxes(joint, &forward, &up);
        } else {
            if (!(flags & 1)) {
                if (entity != NULL) {
                    entity->getPosition(&this->pos);
                } else {
                    this->pos = *pos;
                }
            }
            if (!(flags & 2)) {
                if (entity != NULL) {
                    entity->getAxes(&forward, &up);
                } else {
                    forward = *a;
                    up = *b;
                }
            }
        }
        startEffect();
    }
}

INCLUDE_RODATA("src/seg3/cinema_particles", _vt.15CinemaParticles);

// Starts the effect at the origin, facing x with z up (unless placed otherwise).
void CinemaParticles::begin() {
    Vec3f p;
    Vec3f x;
    Vec3f z;

    if (slot == NULL) {
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = 0.0f;
        x.x = 1.0f;
        x.y = 0.0f;
        x.z = 0.0f;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 1.0f;
        startAt(&p, &x, &z);
    }
}

void CinemaParticles::resetParticles() {
    emb = NULL;
    slot = NULL;
    name[0] = '\0';
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    flags = 0;
    reset();
}

void CinemaParticles::initParticles() {
    emb = NULL;
    slot = NULL;
    name[0] = '\0';
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    flags = 0;
}

CinemaParticles::CinemaParticles() {
    initParticles();
}

// The compiler's implicit destructor (_._15CinemaParticles), emitted with the vtable.
INCLUDE_ASM("src/seg3/cinema_particles", _._15CinemaParticles);
