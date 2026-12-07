#include "common.h"
#include "types/unk_801296E8.h"
#include "types/unk_8012D934.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/unk_800BD420.h"
#include "types/unk_801299F0.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_F5430.h"

// ": unable to find jointed model": seg3 starts with it, and its loader (tu_885D0) names it.
INCLUDE_RODATA("src/seg3/tu_F5430", D_80129690);

// Parses one of the element's common tokens: the jointed model (0x5D), model (0x5E) or bsp
// model (0x5F) it is attached to, by name.
void Unk_801296E8::func_8012D100(GolFileParser* parser, Unk_801299F0* player, u32 token) {
    char name[8];
    char msg[0x40];

    parser->nextToken();
    strncpy(name, (char*)parser->stringValue, 8);
    switch (token) {
        case 0x5D:
            entity = unk4 = jointed = (GolModelEntity*)player->func_801308A8(name);
            if (jointed == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, D_80129690);
                __assert("", 0, 0, 0);
            }
            break;
        case 0x5E:
            entity = unk4 = (GolWorldEntity*)player->func_801308C8(name);
            if (unk4 == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, ": unable to find model");
                __assert("", 0, 0, 0);
            }
            break;
        case 0x5F:
            entity = unk4 = (GolWorldEntity*)player->func_80130888(name);
            if (unk4 == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, ": unable to find bsp model");
                __assert("", 0, 0, 0);
            }
            break;
        default:
            parser->parseError(0);
            break;
    }
}

INCLUDE_RODATA("src/seg3/tu_F5430", D_801296E8);

// The constructor stores the vtable by its compiler name.
asm(".set _vt.12Unk_801296E8, D_801296E8");

// The world positions of the jointed model's joint `joint` axes x and z.
void Unk_801296E8::func_8012D2A4(s32 joint, Vec3f* outX, Vec3f* outZ) {
    Vec3f axis;
    Vec3f local;
    Unk_800BD420* skeleton;

    jointed->vfunc24(0);
    skeleton = jointed->vfunc23(0);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    skeleton->func_80124E90(joint, &axis, &local);
    jointed->vfunc14(&local, outX);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    skeleton->func_80124E90(joint, &axis, &local);
    jointed->vfunc14(&local, outZ);
}

// The world position of the jointed model's joint `joint`.
void Unk_801296E8::func_8012D3C8(s32 joint, Vec3f* out) {
    Vec3f origin;
    Vec3f local;
    Unk_800BD420* skeleton;

    jointed->vfunc24(0);
    skeleton = jointed->vfunc23(0);
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    skeleton->func_80124F2C(joint, &origin, &local);
    f32 extent = jointed->anim[0]->unk40;
    f32 scale = jointed->scale * extent;
    local.x *= scale;
    local.y *= scale;
    local.z *= scale;
    jointed->vfunc12(&local, out);
}

void Unk_801296E8::vfunc7() {
}

void Unk_801296E8::vfunc6(GolModelEntity* jointed) {
    if (!started) {
        vfunc5(jointed);
    }
}

void Unk_801296E8::vfunc5(GolWorldEntity* entity) {
    if (!started) {
        vfunc4(entity);
    }
}

void Unk_801296E8::vfunc4(GolWorldEntity* entity) {
    if (!started) {
        vfunc2();
    }
}

void Unk_801296E8::vfunc3(Vec3f* pos, Vec3f* a, Vec3f* b) {
    if (!started) {
        vfunc2();
    }
}

void Unk_801296E8::vfunc2() {
}

void Unk_801296E8::func_8012D5A4() {
    entity = NULL;
    unk4 = NULL;
    jointed = NULL;
    started = FALSE;
}

#ifdef NON_MATCHING
Unk_801296E8::~Unk_801296E8() {  // differs: matches; needs its atlas name (_._12Unk_801296E8)
}
#else
INCLUDE_ASM("src/seg3/tu_F5430", func_8012D5B8);
#endif

Unk_801296E8::Unk_801296E8() {
    func_8012D5A4();
}

void Unk_801296E8::func_8012D61C() {
    started = FALSE;
}

void Unk_801296E8::func_8012D624() {
    started = TRUE;
}

static inline Unk_8012C960_Payload* payload(Unk_8012C960* event) {
    return (Unk_8012C960_Payload*)event;
}

static inline s32 eventKind(Unk_8012C960_Payload* ev) {
    return ev->attach.kind;
}

// An attach event: hands the event's object to the element by kind.
void Unk_8012D934::func_8012D630(Unk_8012C960* event) {
    Unk_8012C960_Payload* ev = payload(event);
    s32 kind = eventKind(ev);

    if (kind == 2) {
        if (on) {
            target->vfunc6((GolModelEntity*)ev->attach.entity);
            return;
        }
    } else if (kind == 3 || kind == 1) {
        if (on) {
            target->vfunc5(ev->attach.entity);
            return;
        }
    } else {
        if (on) {
            target->vfunc4(ev->attach.entity);
            return;
        }
    }
    target->vfunc7();
}

void Unk_8012D934::func_8012D700(Unk_8012C960* event) {
    if (on) {
        target->vfunc2();
    } else {
        target->vfunc7();
    }
}

void Unk_8012D934::func_8012D750(Unk_8012C960* event) {
    if (on) {
        target->vfunc2();
    } else {
        target->vfunc7();
    }
}

static inline void vec3_copy(Vec3f* dst, Vec3f* src) {
    *dst = *src;
}

// A place event: the element's position and two axes.
void Unk_8012D934::func_8012D7A0(Unk_8012C960* event) {
    Unk_8012C960_Payload* ev = payload(event);
    Vec3f pos;
    Vec3f a;
    Vec3f b;

    vec3_copy(&pos, &ev->place.pos);
    vec3_copy(&a, &ev->place.a);
    vec3_copy(&b, &ev->place.b);

    if (on) {
        target->vfunc3(&pos, &a, &b);
    } else {
        target->vfunc7();
    }
}

void Unk_8012D934::func_8012D848(Unk_8012C960* event) {
    Unk_8012C960_Payload* ev = payload(event);
    GolModelEntity* jointed = (GolModelEntity*)ev->source->attach.entity;

    if (jointed != NULL) {
        if (on) {
            target->vfunc6(jointed);
            return;
        }
    } else {
        if (on) {
            target->vfunc2();
            return;
        }
    }
    target->vfunc7();
}

void Unk_8012D934::func_8012D8D8() {
    if (on) {
        target->vfunc2();
    } else {
        target->vfunc7();
    }
}

void Unk_8012D934::func_8012D928(s32 on, Unk_801296E8* target) {
    this->on = on;
    this->target = target;
}

Unk_8012D934::Unk_8012D934() {
    on = 0;
    target = NULL;
    next = NULL;
}
