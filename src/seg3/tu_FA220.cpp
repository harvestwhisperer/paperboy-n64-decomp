#include "common.h"
#include "types/unk_80129BC8.h"
#include "types/unk_801299F0.h"
#include "types/unk_80129ED0.h"
#include "types/unk_80134CFC.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"

// Parses the element's block: the effect (0x3D: `.emb` set index and name), position (0x39),
// axes (0x3E), flag 4 (0x3A), joint (0x3B) and the common tokens.
void Unk_80129BC8::func_80131EF0(GolFileParser* parser, Unk_801299F0* scene) {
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
                func_8012D100(parser, scene, token);
                break;
        }
    }
}

static inline void setPos(Unk_80134D5C* slot, Vec3f* p) {
    if (slot->emitter != NULL) {
        slot->emitter->func_80134BA4(p);
    }
}

static inline void setAxes(Unk_80134D5C* slot, Vec3f* forward, Vec3f* up) {
    if (slot->emitter != NULL) {
        slot->emitter->func_801346D0(forward, up);
    }
}

// Keeps a running effect on its joint.
void Unk_80129BC8::func_801320E4(s32 dt) {
    Vec3f fwd;
    Vec3f upAxis;
    Vec3f p;

    if (slot != NULL && (flags & 8) && jointed != NULL) {
        func_8012D3C8(joint, &p);
        func_8012D2A4(joint, &fwd, &upAxis);
        setPos(slot, &p);
        setAxes(slot, &fwd, &upAxis);
    }
}

void Unk_80129BC8::vfunc7() {
    if (slot != NULL) {
        emb->func_80135540(slot);
        slot = NULL;
    }
}

void Unk_80129BC8::func_801321CC() {
    slot = emb->func_80135090(name, &pos, &forward, &up);
}

void Unk_80129BC8::vfunc6(GolModelEntity* jointed) {
    if (slot == NULL) {
        if (this->jointed == NULL) {
            this->jointed = jointed;
        }
        vfunc2();
    }
}

void Unk_80129BC8::vfunc4(GolWorldEntity* entity) {
    if (slot == NULL) {
        if (this->entity == NULL) {
            this->entity = entity;
        }
        vfunc2();
    }
}

// Starts the effect: on the joint, or at the position and axes given in the file, else those
// of the attached object, else those of the event.
void Unk_80129BC8::vfunc3(Vec3f* pos, Vec3f* a, Vec3f* b) {
    if (slot == NULL) {
        if ((flags & 8) && jointed != NULL) {
            func_8012D3C8(joint, &this->pos);
            func_8012D2A4(joint, &forward, &up);
        } else {
            if (!(flags & 1)) {
                if (entity != NULL) {
                    entity->vfunc2(&this->pos);
                } else {
                    this->pos = *pos;
                }
            }
            if (!(flags & 2)) {
                if (entity != NULL) {
                    entity->vfunc17(&forward, &up);
                } else {
                    forward = *a;
                    up = *b;
                }
            }
        }
        func_801321CC();
    }
}

INCLUDE_RODATA("src/seg3/tu_FA220", D_80129BC8);

// The constructor stores the vtable by its compiler name.
asm(".set _vt.12Unk_80129BC8, D_80129BC8");

// Starts the effect at the origin, facing x with z up (unless placed otherwise).
void Unk_80129BC8::vfunc2() {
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
        vfunc3(&p, &x, &z);
    }
}

void Unk_80129BC8::func_8013244C() {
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
    func_8012D5A4();
}

void Unk_80129BC8::func_80132498() {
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

Unk_80129BC8::Unk_80129BC8() {
    func_80132498();
}

// The compiler's implicit destructor (_._12Unk_80129BC8), emitted with the vtable.
INCLUDE_ASM("src/seg3/tu_FA220", func_8013250C);
