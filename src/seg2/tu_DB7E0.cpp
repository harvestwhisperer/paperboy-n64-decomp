#include "common.h"
#include "types/unk_80113994.h"
#include "types/unk_800BBAA0.h"
#include "types/unk_800C87D8.h"
#include "types/gol_model_entity.h"

static inline void vec3_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Unk_80113994::toWorld(Vec3f* out) {
    if (parent != NULL && (flags & 1)) {
        Vec3f rel;
        Vec3f origin;
        parent->obj->obj->entity->vfunc14(&pos, &rel);
        origin = parent->pos;
        vec3_add(out, &origin, &rel);
    } else {
        *out = pos;
    }
}

inline void Unk_80113994::fromWorld(Vec3f* world) {
    if (parent != NULL && (flags & 1)) {
        Vec3f rel;
        Vec3f origin = parent->pos;
        vec3_sub(&rel, world, &origin);
        parent->obj->obj->entity->vfunc15(&rel, &pos);
    } else {
        pos = *world;
    }
}

void Unk_80113994::func_80113400(Unk_80113994_Parent* newParent) {
    Vec3f world;

    toWorld(&world);
    parent = newParent;
    pos = world;
    fromWorld(&world);
}

s32 Unk_80113994::func_801135A4(Vec3f* point) {
    Vec3f d;
    Vec3f world;

    toWorld(&world);
    vec3_sub(&d, point, &world);
    return d.x * d.x + d.y * d.y + d.z * d.z < radius * radius;
}

#ifdef NON_MATCHING
void Unk_80113994::func_801136E0(Vec3f* world) {  // differs: the ROM keeps world in a0 and &rel in a1
    pos = *world;
    fromWorld(world);
}
#else
INCLUDE_ASM("src/seg2/tu_DB7E0", func_801136E0);
#endif

#ifdef NON_MATCHING
void Unk_80113994::func_801137C0(Vec3f* out) {  // differs: the ROM reads rel.y, rel.z through a register copy of &rel
    toWorld(out);
}
#else
INCLUDE_ASM("src/seg2/tu_DB7E0", func_801137C0);
#endif

void Unk_80113994::func_80113894(s32 attached) {
    Vec3f world;

    func_801137C0(&world);
    if (attached) {
        flags |= 1;
    } else {
        flags &= ~1;
    }
    func_801136E0(&world);
}

void Unk_80113994::func_801138F4(Unk_80113994* other) {
    func_80113894(other->flags & 1);
    radius = other->radius;
    func_801136E0(&other->pos);
}

void Unk_80113994::func_80113940(Unk_80113994* other) {
    func_80113894(other->flags & 1);
}

void Unk_80113994::func_80113960() {
}

void Unk_80113994::func_80113968() {
}

Unk_80113994::~Unk_80113994() {
}

Unk_80113994::Unk_80113994() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    parent = NULL;
    flags = 0;
    radius = 1.0f;
}

// The constructor's and destructor's atlas names until the atlas has the compiler's.
asm(".globl func_80113994\n.set func_80113994, __12Unk_80113994\n"
    ".globl func_80113970\n.set func_80113970, _._12Unk_80113994");
