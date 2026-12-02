#include "common.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C87D8.h"
#include "types/gol_model_entity.h"
#include "src/seg2/tu_DE960.h"

// TRUE if all three components are 0.
static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// Whether this object meets `other`: their bounding spheres, then their boxes (an object
// without extents always meets), then vfunc9 of whichever has a BBB file. `normal` points
// from this object to the other.
s32 Unk_800BC580::vfunc8(Unk_800BC580* other, s32 a2, Vec3f* normal, Vec3f* point, s32 a5) {
    Unk_80117844 box;
    Unk_80117844 otherBox;
    Vec3f pos;
    Vec3f extent;
    Mat3f axes;
    GolModelEntity* entity = obj->entity;
    GolModelEntity* otherEntity = other->obj->entity;
    s32 hit;

    if (!entity->vfunc7(otherEntity)) {
        return 0;
    }
    obj->getPos(&pos);
    obj->getExtents(&extent);
    if (vec3_isZero(&extent)) {
        return 1;
    }
    entity->vfunc18(&axes);
    func_80117844(&box, &pos, &extent, &axes);
    other->obj->getPos(&pos);
    other->obj->getExtents(&extent);
    if (vec3_isZero(&extent)) {
        return 1;
    }
    otherEntity->vfunc18(&axes);
    func_80117844(&otherBox, &pos, &extent, &axes);
    if (!func_80116CD8(&box, &otherBox, a2, normal, point, a5)) {
        return 0;
    }
    if (obj->bbb != NULL) {
        return vfunc9(other, a2, normal, *point, a5);
    }
    if (other->obj->bbb != NULL) {
        hit = other->vfunc9(this, a2, normal, *point, a5);
        normal->x = -normal->x;
        normal->y = -normal->y;
        normal->z = -normal->z;
        return hit;
    }
    return 1;
}

INCLUDE_ASM("src/seg2/tu_DE960", func_80116838);

INCLUDE_ASM("src/seg2/tu_DE960", func_80116CD8);

void func_80117844(Unk_80117844* box, Vec3f* center, Vec3f* extent, Mat3f* axes) {
    box->center = *center;
    box->extent = *extent;
    box->axes.m[0][0] = axes->m[0][0];
    box->axes.m[0][1] = axes->m[0][1];
    box->axes.m[0][2] = axes->m[0][2];
    box->axes.m[1][0] = axes->m[1][0];
    box->axes.m[1][1] = axes->m[1][1];
    box->axes.m[1][2] = axes->m[1][2];
    box->axes.m[2][0] = axes->m[2][0];
    box->axes.m[2][1] = axes->m[2][1];
    box->axes.m[2][2] = axes->m[2][2];
}

s32 Unk_800BC580::vfunc7(GolWorldEntity* other) {
    return obj->entity->vfunc7(other);
}

// Sets the material table every object's entity draws with.
void Unk_800BC580::func_801178F4(void* materials) {
    GolModelEntity* shown = obj->entity;
    s32 i;

    if (shown != NULL) {
        shown->overrideAnim[0] = (GolModelBase*)materials;
    }
    for (i = 0; i < 2; i++) {
        Unk_800C87D8* o = objs[i];
        if (o != NULL && o->entity != NULL && o->entity != shown) {
            o->entity->overrideAnim[0] = (GolModelBase*)materials;
        }
    }
}

// Shows objs[index] in place of the current object, at its place and orientation.
void Unk_800BC580::vfunc11(s32 index) {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    GolModelEntity* entity = obj->entity;

    if (entity != NULL) {
        entity->vfunc2(&pos);
        entity->vfunc17(&dir, &up);
    }
    if (objs[index] != NULL) {
        obj = objs[index];
        entity = obj->entity;
        if (entity != NULL) {
            entity->vfunc3(&pos);
            entity->vfunc16(&dir, &up);
        }
    }
}

s32 Unk_800BC580::vfunc4() {
    return Unk_800BBAA0::vfunc4();
}

s32 Unk_800BC580::vfunc3(s32 steps) {
    obj->update(steps);
    return Unk_800BBAA0::vfunc3(steps);
}

void Unk_800BC580::vfunc2() {
    Unk_800BBAA0::vfunc2();
}

s32 Unk_800BC580::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    this->desc = desc;
    this->variant = variant;
    cur = 0;
    Unk_800BBAA0::vfunc1();
    return 0;
}

Unk_800BC580::~Unk_800BC580() {
}

Unk_800BC580::Unk_800BC580() {
    for (s32 i = 1; i >= 0; i--) {
        objs[i] = NULL;
    }
}

s32 Unk_800BC580::vfunc10() {
    return 0;
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_80117AB0\n.set func_80117AB0, _._12Unk_800BC580");
