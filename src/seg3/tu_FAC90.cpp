#include "common.h"
#include "types/unk_80129C98.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/audio.h"
#include "types/unk_80004090.h"

// Parses the element's block: distances (0x37, 0x38), where it plays (0x39..0x3B), the sound
// element's tokens and the common ones; it needs a bank.
void Unk_80129C98::func_80132960(GolFileParser* parser, Unk_8012D950* player) {
    s32 token;

    if (bank != NULL) {
        func_80133068();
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
                if (!func_801326EC(parser, player, token)) {
                    func_8012D100(parser, player, token);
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
INCLUDE_RODATA("src/seg3/tu_FAC90", D_80129C98);

static inline void setDistances(Unk_80003CE8* source, f32 minDist, f32 maxDist) {
    source->minDist2 = minDist * minDist;
    source->maxDist2 = maxDist * maxDist;
}

static inline void setVelocity(Unk_80003CE8* source, Vec3f* vel) {
    source->vel.x = vel->x;
    source->vel.y = vel->y;
    source->vel.z = vel->z;
}

// Starts the sound source at `at` (or at `pos`).
static inline void startSound(Unk_80129C98* e, Vec3f* at) {
    e->sound = e->bank->vfunc9(e->effect);
    e->sound->vfunc1(e->loop);
    e->voice->vfunc4(e->volume);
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
void Unk_80129C98::vfunc3(Vec3f* at, Vec3f* a, Vec3f* b) {
    if (sound == NULL) {
        if (entity != NULL || (flags & 1)) {
            vfunc2();
        } else {
            startSound(this, at);
        }
    }
}

// Follows the object or joint while the sound plays; stops when it has finished.
void Unk_80129C98::func_80132C30() {
    Vec3f at;
    Vec3f vel;
    GolWorldEntity* src;

    if (sound != NULL) {
        if (sound->vfunc3() != 0) {
            flags |= 8;
        } else if (flags & 8) {
            vfunc7();
            return;
        }
        if (flags & 4) {
            func_8012D3C8(joint, &at);
            sound->pos = at;
            src = jointed;
        } else if (flags & 2) {
            entity->vfunc2(&at);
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
void Unk_80129C98::vfunc7() {
    if (sound != NULL) {
        flags &= ~8;
        bank->vfunc10(sound);
        sound = NULL;
    }
}

void Unk_80129C98::vfunc6(GolModelEntity* jointed) {
    if (sound == NULL) {
        if (this->jointed == NULL) {
            this->jointed = jointed;
            this->entity = jointed;
        }
        vfunc2();
    }
}

void Unk_80129C98::vfunc4(GolWorldEntity* entity) {
    if (sound == NULL) {
        if (this->entity == NULL) {
            this->entity = entity;
        }
        vfunc2();
    }
}

void Unk_80129C98::func_80132E50(Vec3f* at) {
    if (sound == NULL) {
        startSound(this, at);
    }
}

// Starts at the joint, at `pos` or at the object (with its velocity).
void Unk_80129C98::vfunc2() {
    Vec3f at;
    Vec3f vel;
    GolWorldEntity* src;

    if (sound == NULL) {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        if ((flags & 4) && jointed != NULL) {
            func_8012D3C8(joint, &at);
            src = jointed;
            goto copyVel;
        } else if (flags & 1) {
            at = pos;
        } else if (entity != NULL) {
            entity->vfunc2(&at);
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
        func_80132E50(&at);
        setVelocity(sound, &vel);
    }
}

void Unk_80129C98::func_80133068() {
    sound = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    flags = 0;
    joint = 0;
    minDist = 100.0f;
    maxDist = 500.0f;
    func_801328D0();
    func_8012D5A4();
}

void Unk_80129C98::func_801330C4() {
    sound = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    flags = 0;
    joint = 0;
    minDist = 100.0f;
    maxDist = 500.0f;
    func_801328D0();
    func_8012D5A4();
}

#ifdef NON_MATCHING
Unk_80129C98::Unk_80129C98() {  // differs: matches; needs its atlas name (__12Unk_80129C98)
    func_801330C4();
}
#else
INCLUDE_ASM("src/seg3/tu_FAC90", func_80133120);
#endif

// The compiler's implicit destructor (_._12Unk_80129C98), emitted with the vtable.
INCLUDE_ASM("src/seg3/tu_FAC90", func_8013315C);
