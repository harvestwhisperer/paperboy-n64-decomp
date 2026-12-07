#include "common.h"
#include "types/unk_80134CFC.h"
#include "types/unk_80135CAC.h"
#include "types/unk_8012D0D0.h"
#include "src/main/tu_DD50.h"

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// Orients the emitter: forward along `forward`, up along the part of `up` normal to it.
void Unk_80134CFC::func_801346D0(Vec3f* forward, Vec3f* up) {
    Vec3f f;
    Vec3f side;
    Vec3f u;
    Vec3f n;
    Vec3f proj;
    f32 d;

    vec3_normalize(forward, &f);
    vec3_normalize(forward, &n);
    d = up->x * n.x + up->y * n.y + up->z * n.z;
    proj.x = n.x * d;
    proj.y = n.y * d;
    proj.z = n.z * d;
    u.x = up->x - proj.x;
    u.y = up->y - proj.y;
    u.z = up->z - proj.z;
    vec3_normalize(&u, &u);
    vec3_cross(&u, &f, &side);
    basis.m[0][0] = f.x;
    basis.m[0][1] = f.y;
    basis.m[0][2] = f.z;
    basis.m[1][0] = side.x;
    basis.m[1][1] = side.y;
    basis.m[1][2] = side.z;
    basis.m[2][0] = u.x;
    basis.m[2][1] = u.y;
    basis.m[2][2] = u.z;
}

static inline s32 mafUnk0(Unk_8012D0D0* maf) {
    return maf->unk0[0];
}

static inline s32 mafUnk4(Unk_8012D0D0* maf) {
    return maf->unk0[1];
}

// Starts running `desc`: sets the particle system up with its look and acceleration.
void Unk_80134CFC::func_80134834(Unk_80135CAC* desc) {
    Vec3f accel;

    this->desc = desc;
    desc->func_80135B74(&accel);
    Unk_80135CAC* d = this->desc;
    if (d->getFrame() != NULL) {
        particles.func_80124614((s32)d->getFrame(), mafUnk0(d->getMaf()), mafUnk4(d->getMaf()), d->getWidth(),
                                d->getHeight(), d->getWidthGrowth(), d->getHeightGrowth(), d->getRadius(),
                                &accel);
    } else {
        particles.func_801245C4(d->getMaterial(), d->getWidth(), d->getHeight(), d->getWidthGrowth(),
                                d->getHeightGrowth(), d->getRadius(), &accel);
    }
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    timer = this->desc->interval;
    age = 0;
}

static inline s32 descExpired(Unk_80135CAC* d, u32 age) {
    s32 expired = FALSE;
    if (d->duration >= 0) {
        expired = age >= d->duration;
    }
    return expired;
}

static inline u16 nextRandom() {
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    return D_8006ADE0[D_8006B5E0];
}

static inline s32 rollChance(Unk_80135CAC* d) {
    return (u8)nextRandom() >= d->chance;
}

#ifdef NON_MATCHING
// Advances the emitter by `dt` ms: ends it after the description's duration, else spawns a
// particle every interval (by chance) and moves the particles.
void Unk_80134CFC::func_80134910(s32 dt) {  // differs: the random table's address is in $a0, not $a2
    Vec3f v;
    Vec3f w;
    Unk_80135CAC* d;

    timer += dt;
    age += dt;
    d = desc;
    if (d != NULL) {
        if (descExpired(d, age)) {
            desc = NULL;
            particles.func_80124348();
            slot = NULL;
            return;
        }
        if (d->interval > timer) {
            goto update;
        }
        if (rollChance(d)) {
            desc->func_80135B90(&v, nextRandom() % desc->pointCount);
            w.x = basis.m[0][0] * v.x + basis.m[1][0] * v.y + basis.m[2][0] * v.z;
            w.y = basis.m[0][1] * v.x + basis.m[1][1] * v.y + basis.m[2][1] * v.z;
            w.z = basis.m[0][2] * v.x + basis.m[1][2] * v.y + basis.m[2][2] * v.z;
            w.x += vel.x;
            w.y += vel.y;
            w.z += vel.z;
            particles.func_80124384(&pos, &w, desc->lifetime);
        }
        timer = 0;
    }
update:
    particles.func_801234F4(dt);
}
#else
INCLUDE_ASM("src/seg3/tu_FCA00", func_80134910);
#endif

void Unk_80134CFC::func_80134AD0(GolRenderDevice* dev) {
    particles.func_801238E8(dev);
}

void Unk_80134CFC::func_80134AEC(GolRenderDevice* dev) {
}

void Unk_80134CFC::func_80134AF4() {
    desc = NULL;
    particles.func_80124348();
    slot = NULL;
}

void Unk_80134CFC::func_80134B24() {
    desc = NULL;
    particles.func_801242E8();
    slot = NULL;
}

static inline void vec3_scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

// The velocity added to every spawned particle, per ms (`v` is per second).
void Unk_80134CFC::func_80134B54(Vec3f* v) {
    vec3_scale(&vel, v, 1000.0f);
}

void Unk_80134CFC::func_80134B88(Vec3f* out) {
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}

void Unk_80134CFC::func_80134BA4(Vec3f* p) {
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
}

void Unk_80134CFC::func_80134BC0(Mat3f* out) {
    out->m[0][0] = basis.m[0][0];
    out->m[0][1] = basis.m[0][1];
    out->m[0][2] = basis.m[0][2];
    out->m[1][0] = basis.m[1][0];
    out->m[1][1] = basis.m[1][1];
    out->m[1][2] = basis.m[1][2];
    out->m[2][0] = basis.m[2][0];
    out->m[2][1] = basis.m[2][1];
    out->m[2][2] = basis.m[2][2];
}

void Unk_80134CFC::func_80134C0C(Unk_80003278* platform, GolRenderDevice* dev) {
    particles.func_80123340((Unk_80123340*)platform, (s32)dev, 12, 16);
}

void Unk_80134CFC::func_80134C34() {
    pos.z = 0.0f;
    desc = NULL;
    slot = NULL;
    timer = 0;
    age = 0;
    basis.m[0][1] = 0.0f;
    basis.m[0][2] = 0.0f;
    basis.m[1][0] = 0.0f;
    basis.m[1][2] = 0.0f;
    basis.m[2][0] = 0.0f;
    basis.m[2][1] = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    basis.m[0][0] = 1.0f;
    basis.m[1][1] = 1.0f;
    basis.m[2][2] = 1.0f;
    vel.x = vel.y = vel.z = pos.z;
}

void Unk_80134CFC::func_80134C90() {
    func_80134C34();
}

#ifdef NON_MATCHING
Unk_80134CFC::~Unk_80134CFC() {  // differs: matches; needs its atlas name (_._12Unk_80134CFC)
    func_80134C90();
}
#else
INCLUDE_ASM("src/seg3/tu_FCA00", func_80134CAC);
#endif

#ifdef NON_MATCHING
Unk_80134CFC::Unk_80134CFC() {  // differs: matches; needs its atlas name (__12Unk_80134CFC)
    func_80134C34();
}
#else
INCLUDE_ASM("src/seg3/tu_FCA00", func_80134CFC);
#endif

#ifdef NON_MATCHING
Unk_80134D5C::~Unk_80134D5C() {  // differs: matches; needs its atlas name (_._12Unk_80134D5C)
    emitter = NULL;
    flags = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FCA00", func_80134D30);
#endif

#ifdef NON_MATCHING
Unk_80134D5C::Unk_80134D5C() {  // differs: matches; needs its atlas name (__12Unk_80134D5C)
    emitter = NULL;
    flags = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FCA00", func_80134D5C);
#endif
