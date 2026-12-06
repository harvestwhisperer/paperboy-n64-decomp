#include "common.h"
#include "types/unk_800EFF10.h"
#include "types/unk_800F252C.h"
#include "types/unk_800C87D8.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_material.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_B78F0.h"

// Moves p's ground point under its position: on the triangle it stood on if it is still above
// it, else along a ray from 8 above to 128 below; returns whether it stands on the ground.
#ifdef NON_MATCHING
s32 Unk_800EFF10::func_800EF510(Unk_800EFEBC* p) {  // differs: saved registers shifted by one, frame 8 bytes larger
    Vec3f local;
    Vec3f* pos = &p->pos;
    Vec3f* ground = &p->ground;
    Vec3f saved = *ground;
    Vec3f* prev = &p->prev;
    GolBoundedEntity* geo = world->unk14C[0]->bounded;
    TriData* tri = &p->tri;

    if (p->onGround) {
        geo->vfunc13(&p->pos, &local);
        if (tri_contains_point(&local, &tri->v0)) {
            p->ground.x = p->pos.x;
            ground->y = p->pos.y;
            ground->z = -((p->pos.x * tri->normal.x + p->pos.y * tri->normal.y + tri->d) / tri->normal.z);
            p->prev = p->pos;
            return 1;
        }
    }
    Vec3f a = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z + 8.0f);
    Vec3f b = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z - 128.0f);
    s32 mat = 0;
    if (geo->func_8011F070(&a, &b, tri, ground, &mat)) {
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        p->onGround = 1;
        geo->vfunc12(ground, &local);
        *ground = local;
        p->surface = (Unk_800EFEBC_Surface*)((GolMaterial*)mat)->unk10;
        local.x = tri->normal.x;
        local.y = tri->normal.y;
        local.z = tri->normal.z;
        geo->vfunc14(&local, &p->normal);
    } else {
        if (p->onGround) {
            ground->x = pos->x;
            ground->y = pos->y;
            ground->z = saved.z;
        } else {
            *ground = *pos;
        }
        p->onGround = 0;
    }
    *prev = *pos;
    return p->onGround;
}
#else
INCLUDE_ASM("src/seg2/tu_B78F0", func_800EF510);
#endif

// Puts out on the ground under pos: on tri if useTri and pos is above it, else along a ray
// (4 above to 64 below, or 512 both ways if far).
void Unk_800EFF10::func_800EF828(Vec3f* pos, TriData* tri, Vec3f* out, s32 useTri, s32 far) {
    GolBoundedEntity* geo = world->unk14C[0]->bounded;
    Vec3f local;

    if (useTri) {
        if (pos->x == out->x && pos->y == out->y && pos->z == out->z) {
            return;
        }
        geo->vfunc13(pos, &local);
        if (tri_contains_point(&local, &tri->v0)) {
            out->x = pos->x;
            out->y = pos->y;
            out->z = -((pos->x * tri->normal.x + pos->y * tri->normal.y + tri->d) / tri->normal.z);
            return;
        }
    }
    Vec3f a = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z);
    Vec3f b = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z);
    if (far) {
        a.z += 512.0f;
        b.z -= 512.0f;
    } else {
        a.z += 4.0f;
        b.z -= 64.0f;
    }
    s32 mat = 0;
    if (!geo->func_8011F070(&a, &b, tri, out, &mat)) {
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        out->x = pos->x;
        out->y = pos->y;
        out->z = pos->z;
        return;
    }
    geo->vfunc12(out, &local);
    *out = local;
}

// Casts a ray from a to b: the hit point, the triangle, its normal (in world space) and the
// hit triangle's material index (unk10); returns whether it hit.
s32 Unk_800EFF10::func_800EFAE0(Vec3f* a, Vec3f* b, TriData* tri, Vec3f* hit, Vec3f* normal, s32* index) {
    GolBoundedEntity* geo = world->unk14C[0]->bounded;
    Vec3f local;
    s32 mat;

    if (geo->func_8011F070(a, b, tri, hit, &mat)) {
        geo->vfunc12(hit, &local);
        *hit = local;
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        normal->x = tri->normal.x;
        normal->y = tri->normal.y;
        normal->z = tri->normal.z;
        geo->vfunc14(normal, &local);
        *normal = local;
        if (index != NULL) {
            *index = ((GolMaterial*)mat)->unk10;
        }
        return 1;
    }
    return 0;
}

// Casts a ray from a to b in the geometry's own space.
#ifdef NON_MATCHING
s32 Unk_800EFF10::func_800EFC40(Vec3f* a, Vec3f* b, TriData* tri, Vec3f* hit) {  // differs: the copy of tri is scheduled after the call setup
    s32 r;
    r = world->unk14C[0]->bounded->func_8011F070(a, b, tri, hit, NULL);
    if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
        tri->normal.z = 1.0f;
    }
    return r;
}
#else
INCLUDE_ASM("src/seg2/tu_B78F0", func_800EFC40);
#endif

void Unk_800EFF10::func_800EFCCC(Unk_800F252C* w) {
    world = w;
}

void Unk_800EFF10::func_800EFCD4() {
}

void Unk_800EFF10::func_800EFCDC() {
}

// Lifts pos onto the ground if the ground (searched 4 above to 96 below) is above it.
#ifdef NON_MATCHING
s32 Unk_800EFF10::func_800EFCE4(Vec3f* pos) {  // differs: z + 4 / z - 96 computed before memset
    TriData tri;
    Vec3f hit;
    Vec3f local;
    Vec3f a = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z + 4.0f);
    Vec3f b = Unk_800EFF10_Vec3(pos->x, pos->y, pos->z - 96.0f);
    GolBoundedEntity* geo = world->unk14C[0]->bounded;
    s32 mat;

    if (geo->func_8011F070(&a, &b, &tri, &hit, &mat)) {
        geo->vfunc12(&hit, &local);
        if (pos->z < local.z) {
            pos->z = hit.z;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B78F0", func_800EFCE4);
#endif

static inline void zero(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

void Unk_800EFEBC::func_800EFE30() {
    surface = NULL;
    zero(&pos);
    zero(&prev);
    zero(&ground);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    zero(&tri.v0);
    zero(&tri.v1);
    zero(&tri.v2);
    tri.normal.x = 0.0f;
    tri.normal.y = 0.0f;
    tri.normal.z = 0.0f;
    tri.d = 0.0f;
    onGround = 0;
}

Unk_800EFEBC::Unk_800EFEBC() {
    func_800EFE30();
}

#ifdef NON_MATCHING
Unk_800EFF10::~Unk_800EFF10() {  // differs: matches; needs its atlas name (_._12Unk_800EFF10)
    D_801286B0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B78F0", func_800EFEE4);
#endif

Unk_800EFF10::Unk_800EFF10() {
    D_801286B0 = this;
}
