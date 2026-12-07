#include "common.h"
#include "types/unk_800B4F90.h"
#include "types/camera/n64_camera.h"
#include "types/game.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_98F50.h"
#include "src/seg2/tu_B78F0.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"
#include "ultra_gu.h"

#ifdef NON_MATCHING
void Unk_800B4F90::func_800D0B70(s32 g) {  // differs: the table row address is computed into $v1, not $v0
    s32 special = FALSE;
    if (D_8006AB10->unkE4 == 18 || D_8006AB10->unkE4 == 27) {
        special = TRUE;
    }
    Unk_800B4F90_Params* p;
    if (special) {
        g = 4;
    }
    p = D_80127540;
    p += g;
    gear = g;
    unk264 = p->unk0;
    unk260 = p->unk4;
    unk288 = p->unk8;
    unk28C = p->unkC;
    unk268 = p->unk10;
    unk294 = p->unk18 * 0.017453292519944444;
    unk298 = p->unk1C * 0.017453292519944444;
    unk2A0 = p->unk20 * 0.017453292519944444;
    func_800D0430(p->viewAngle);
}
#else
INCLUDE_ASM("src/seg2/tu_98F50", func_800D0B70);
#endif

static inline void Vec3f_scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Vec3f_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Vec3f_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Vec3f_zero(Vec3f* v) {
    v->x = v->y = v->z = 0.0f;
}

#ifdef NON_MATCHING
Unk_800B4F90::Unk_800B4F90() {  // differs: register allocation and store order of the zeroed vectors
    Vec3f t;
    Vec3f dummy;
    D_8012765C = this;
    unk430 = 0;
    unk434 = 0;
    unk420 = 0;
    unk424 = 0;
    unk428 = 0;
    unk42C = 0;
    unk438 = 1.0f;
    Vec3f_zero(&unk1E4);
    Vec3f_zero(&unk1F0);
    Vec3f_zero(&unk1FC);
    Vec3f_zero(&unk208);
    Vec3f_zero(&unk214);
    Vec3f_zero(&unk23C);
    Vec3f_zero(&unk248);
    Vec3f_zero(&unk254);
    Vec3f_zero(&unk270);
    Vec3f_zero(&unk27C);
    Vec3f_zero(&unk2A4);
    Vec3f_zero(&unk43C);
    Vec3f_zero(&unk220);
    camera = NULL;
    unk2D8 = 1;
    Vec3f_zero(&t);
    vfunc32(&t, 1);
    Vec3f_zero(&unk150);
    Vec3f_zero(&unk448);
    unk448.x = 1.0f;
    unk454 = 0;
    unk2B0 = 0;
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    unk2C0 = D_8006ADE0[D_8006B5E0] & 3;
    unk26C = 10.0f;
    unk294 = 0.7853982f;
    unk298 = 0.13962634f;
    unk290 = 4.0f;
    unk29C = 10.0f;
    gear = 5;
    unk2B8 = D_801274A0->func_800CEA74(-1);
    unk2BC = 7;
    func_800D0B70(gear);
    unk238 = 0;
    springPos = 0;
    springVel = 0;
    springMass = 1.0f;
    springDamping = 8.0f;
    springStiffness = 200.0f;
    unk23C = ((Unk_800B9300*)D_80128FD8)->pos;
    ((Unk_800B9300*)D_80128FD8)->vfunc30(&unk248, &dummy);
    ((Unk_800B9300*)D_80128FD8)->vfunc30(&unk27C, &dummy);
    Vec3f_sub(&unk270, &unk23C, &unk27C);
    func_800D33BC();
    unk460 = 0;
    unk45C = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_98F50", func_800D0C48);
#endif

INCLUDE_ASM("src/seg2/tu_98F50", func_800D0F74);

INCLUDE_RODATA("src/seg2/tu_98F50", D_800B4E0C);

INCLUDE_ASM("src/seg2/tu_98F50", func_800D11D0);

void Unk_800B4F90::func_800D1DE8() {
    Vec3f t;
    Vec3f_scale(&t, &unk27C, unk28C);
    Vec3f_add(&t, &unk1E4, &t);
    unk23C = t;
    unk23C.z = unk1E4.z;
    unk248 = unk23C;
    Vec3f_sub(&unk248, &unk248, &unk1E4);
    vec3_normalize(&unk248, &unk248);
    Vec3f up = D_800B4E0C;
    Vec3f* f = &unk248;
    Vec3f* c = &unk254;
    unk254.x = f->y * up.z - f->z * up.y;
    c->y = f->z * up.x - unk248.x * up.z;
    c->z = unk248.x * up.y - f->y * up.x;
    vec3_normalize(c, c);
}

INCLUDE_ASM("src/seg2/tu_98F50", func_800D1F6C);

INCLUDE_ASM("src/seg2/tu_98F50", func_800D268C);

void Unk_800B4F90::func_800D2DF4(Unk_800B8BC8* other) {
    Vec3f op;
    Vec3f d;
    Vec3f m;
    other->func_800FA30C(&op);
    f32 r = other->func_800FA2E8();
    Vec3f_sub(&d, &unk150, &op);
    f32 dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    vec3_normalize(&d, &d);
    f32 pen = r + 5.0f - dist;
    if (pen < 0.0f) {
        Vec3f_scale(&m, &d, pen);
        Vec3f_add(&unk150, &unk150, &m);
    }
}

INCLUDE_RODATA("src/seg2/tu_98F50", D_800B4F84);

INCLUDE_RODATA("src/seg2/tu_98F50", D_800B4F90);

void Unk_800B4F90::vfunc78() {
    unk42C = 0.0f;
}

void Unk_800B4F90::vfunc77() {
    unk42C = -1.0f;
}

void Unk_800B4F90::vfunc76() {
    unk42C = 0.0f;
}

void Unk_800B4F90::vfunc75() {
    unk42C = 1.0f;
}

void Unk_800B4F90::vfunc74() {
    unk428 = 0.0f;
}

void Unk_800B4F90::vfunc73() {
    unk428 = -1.0f;
}

void Unk_800B4F90::vfunc72() {
    unk428 = 0.0f;
}

void Unk_800B4F90::vfunc71() {
    unk428 = 1.0f;
}

void Unk_800B4F90::vfunc70() {
    unk424 = 0.0f;
}

void Unk_800B4F90::vfunc69() {
    unk424 = 1.0f;
}

void Unk_800B4F90::vfunc68() {
    unk424 = 0.0f;
}

void Unk_800B4F90::vfunc67() {
    unk424 = -1.0f;
}

void Unk_800B4F90::vfunc66() {
    unk420 = 0.0f;
}

void Unk_800B4F90::vfunc65() {
    unk420 = -1.0f;
}

void Unk_800B4F90::vfunc64() {
    unk420 = 0.0f;
}

void Unk_800B4F90::vfunc63() {
    unk420 = 1.0f;
}

void Unk_800B4F90::vfunc32(Vec3f* p, s32 b) {
    Vec3f down = D_800B4F84;
    Unk_800B8BC8::vfunc32(p, b);
    if (camera != NULL) {
        vfunc31(&unk15C, &down);
        if (unk1D4 != 0) {
            GolCameraBase* cam = camera;
            cam->node->vfunc10((f32*)&unk15C, (f32*)&down);
            cam->flags |= 1;
            cam = camera;
            cam->node->vfunc18((f32*)p);
            cam->flags |= 1;
        }
    }
}

INCLUDE_ASM("src/seg2/tu_98F50", func_800D30E8);

void Unk_800B4F90::func_800D3138(s32 ticks) {
    f32 dt = ticks * 0.001f;

    f32 spring = -(springPos * springStiffness);
    f32 damper = -(springVel * springDamping);

    springVel += ((spring + damper) / springMass) * dt;
    springPos += springVel * dt;
}

static inline f32 Vec3f_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void Unk_800B4F90::func_800D3198() {
    f32 d = -(Vec3f_dot(&unk254, &unk208) * 0.2f);
    if (unk45C != 0) {
        unk2B0 -= d;
    }
    if (unk2B0 > unk290) {
        unk2B0 = unk290;
    } else if (unk2B0 < -unk290) {
        unk2B0 = -unk290;
    }
}

INCLUDE_ASM("src/seg2/tu_98F50", func_800D3224);

INCLUDE_ASM("src/seg2/tu_98F50", func_800D32F0);

#ifdef NON_MATCHING
f32 func_800D3314(f32 a, f32 b, f32 c) {  // differs: float register allocation (a*b first in the ROM)
    f32 ab = a * b;
    f32 cosv = (c * c - a * a - b * b) / (ab * -2.0f);
    if (cosv > 1.0f) {
        cosv = 1.0f;
    } else if (cosv < -1.0f) {
        cosv = -1.0f;
    }
    return D_8006C5F0[(s32)((cosv + 1.0f) * 511.5f) & 0x3FF];
}
#else
INCLUDE_ASM("src/seg2/tu_98F50", func_800D3314);
#endif

void Unk_800B4F90::func_800D33BC() {
    D_8012763C = 1;
}

s32 func_800D33CC(Vec3f* pos, TriData* result) {
    Vec3f below;
    Vec3f above;
    Vec3f hit;
    above.x = pos->x;
    above.y = pos->y;
    above.z = pos->z + 100.0f;
    below.x = pos->x;
    below.y = pos->y;
    below.z = pos->z - 100.0f;
    if (D_801286B0->func_800EFC40(&above, &below, result, &hit)) {
        pos->x = hit.x;
        pos->y = hit.y;
        pos->z = hit.z;
        return 1;
    }
    return 0;
}

void Unk_800B4F90::vfunc61(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = unk1C4;
    f32 prevC = unk1C8;
    unk1C4 = b;
    unk1C8 = c;
    unk1CC = prevB;
    unk1D0 = prevC;
}

void Unk_800B4F90::func_800D3490() {
    Vec3f p = pos;
    unk1FC.x = p.x - unk1E4.x;
    unk1FC.y = p.y - unk1E4.y;
    unk1FC.z = p.z - unk1E4.z;
}

void Unk_800B4F90::func_800D34E4(Unk_800B9300* target) {
    unk1E0 = target;
    unk1E4 = target->pos;
    func_800D3490();
}

void Unk_800B4F90::vfunc62(GolCameraBase* cam) {
    Vec3f p;
    Vec3f* pp = &p;
    camera = cam;
    cam->node->vfunc17((f32*)pp);
    vfunc32(pp, 1);
    func_800D3490();
}

Unk_800B4F90::~Unk_800B4F90() {
    D_8012765C = NULL;
}

void Unk_800B4F90::func_800D35B8(s32 g) {
    unk2B8 = g;
    switch (g) {
        case 0:
            gear = 0;
            break;
        case 2:
            gear = 2;
            break;
        case 3:
            gear = 3;
            break;
        case 4:
            gear = 4;
            break;
        case 5:
            gear = 3;
            break;
        case 6:
            gear = 2;
            break;
        case 1:
        case 7:
            gear = 1;
            break;
    }
    func_800D0B70(gear);
}

void Unk_800B4F90::func_800D3638() {
    s32 mode = D_8006AB10->unkE4;
    if (mode == 18 || mode == 27) {
        return;
    }
    unk2B8++;
    if (unk2B8 >= 8) {
        unk2B8 = 0;
    }
    D_801274A0->func_800CEA3C((u8)unk2B8, (s8)mode);
    switch (unk2B8) {
        case 0:
            gear = 0;
            break;
        case 2:
            gear = 2;
            break;
        case 3:
            gear = 3;
            break;
        case 4:
            gear = 4;
            break;
        case 5:
            gear = 3;
            break;
        case 6:
            gear = 2;
            break;
        case 1:
        case 7:
            gear = 1;
            break;
    }
    func_800D0B70(gear);
}

INCLUDE_RODATA("src/seg2/tu_98F50", D_800B5288);

void Unk_800B4F90::func_800D3714(Vec3f* out) {
    *out = unk270;
}

void Unk_800B4F90::func_800D3734(Vec3f* v) {
    unk270 = *v;
}

void Unk_800B4F90::func_800D3754(Vec3f* v) {
    unk448 = *v;
}

void Unk_800B4F90::func_800D3774(s32 value) {
    unk454 = value;
}

void Unk_800B4F90::func_800D377C(Vec3f* v) {
    unk43C = *v;
}

void Unk_800B4F90::func_800D379C(f32 value) {
    springVel += value;
}

s32 Unk_800B4F90::func_800D37B0() {
    return gear;
}

void Unk_800B4F90::func_800D37BC(f32 value) {
    unk2A0 = value;
}

void Unk_800B4F90::func_800D37C4() {
    unk2D8 = 0;
}

void Unk_800B4F90::func_800D37CC() {
    unk2D8 = 1;
}

Unk_800B4F90* func_800D37D8() {
    return D_8012765C;
}

// The atlas's names for the destructor and the vtable until it has the compiler's.
asm(".globl func_800D358C\n.set func_800D358C, _._12Unk_800B4F90\n"
    ".set _vt.12Unk_800B4F90, D_800B4F90\n");
