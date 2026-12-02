#include "common.h"
#pragma implementation "unk_800C87D8.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B46D8.h"
#include "types/unk_80001820.h"
#include "types/unk_80002C58.h"
#include "types/gol_bounded_entity.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_90C10.h"

// Loads the resources `parts` asks for (bits 0-15, the same bits in flags), named by the
// description's names[variant][part] (else its own name), and makes the entity.
#ifdef NON_MATCHING
s32 Unk_800C87D8::load(Unk_800C79C0* desc, s32 variant, s32 part, s32 parts) {  // differs: saved registers assigned in another order
    Unk_800B46D8* mgr = D_801272D0;
    char name[8];
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f up2;

    if (desc != NULL) {
        func_8000D2FC(name, desc->names[(u8)variant][(u8)part]);
        if (name[0] == '\0') {
            func_8000D2FC(name, desc);
        }
    }
    flags = parts;
    if (parts & 4) {
        func_800C87AC(mgr->func_800C8D94(name));
    }
    if (parts & 2) {
        func_800C87A4(mgr->func_800C8FF8(name));
    }
    if (parts & 0x10) {
        if (desc->flags & 0x400) {
            func_800C8724(mgr->func_800C9130(name, &bbb));
        } else {
            bbb = NULL;
            func_800C8724(mgr->func_800C9130(name, NULL));
        }
    }
    if (parts & 0x20) {
        if (flags & 0x2000) {
            func_800C871C(mgr->func_800C9564(desc->names[0][(u8)part], desc->flags & 0x8000));
        } else {
            func_800C871C(mgr->func_800C9564(name, desc->flags & 0x8000));
        }
    }
    if (parts & 0x40) {
        func_800C86F8(mgr->func_800C98A4(name));
    }
    if (parts & 1) {
        func_800C879C(mgr->func_800C99D8(name, desc->unk20));
    }
    if ((parts & 0x80) && model != NULL) {
        func_800C8794(mgr->func_800CA6D4());
    }
    if (parts & 0x200) {
        func_800C86A8(mgr->func_800C9F54(name));
    }
    if (parts & 0x100) {
        func_800C86E0(mgr->func_800CA08C(name));
    }
    if (parts & 0x800) {
        func_800C86C8(mgr->func_800CA230());
    }
    if (parts & 0x1000) {
        func_800C86B0(mgr->func_800CA1E0());
    }
    if (parts & 0x400) {
        func_800C868C(mgr->func_800CA294());
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        dir.x = 1.0f;
        dir.y = 0;
        dir.z = 0;
        up.x = 0;
        up.y = 0;
        up.z = 1.0f;
        bounded->vfunc3(&pos);
        bounded->vfunc16(&dir, &up);
    }
    if ((parts & 8) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            func_800C8748(mgr->func_800CA640());
            entity = (GolModelEntity*)animEntity;
        } else if (unk30 != NULL) {
            func_800C8700(mgr->func_800CA59C());
            entity = unk24;
        } else {
            func_800C8778(mgr->func_800CA494(desc->flags & 0x8000));
        }
        if (entity != NULL) {
            pos.x = 0;
            pos.y = 0;
            pos.z = 0;
            dir.x = 1.0f;
            dir.y = 0;
            dir.z = 0;
            up2.x = 0;
            up2.y = 0;
            up2.z = 1.0f;
            entity->vfunc3(&pos);
            entity->vfunc16(&dir, &up2);
            entity->overrideAnim[0] = (GolModelBase*)materialTable;
        }
    }
    flags |= TRACKOBJ_RADIUS_STALE;
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_8FDA0", func_800C79C0);

INCLUDE_RODATA("src/seg2/tu_8FDA0", D_800B4614);

// The setters' atlas names, which the asm of load calls, until the atlas has the compiler's.
asm(
    ".globl func_800C868C\n.set func_800C868C, func_800C868C__12Unk_800C87D8P16GolBoundedEntity\n"
    ".globl func_800C86A8\n.set func_800C86A8, func_800C86A8__12Unk_800C87D8P17GolBoundingVolume\n"
    ".globl func_800C86B0\n.set func_800C86B0, func_800C86B0__12Unk_800C87D8Pv\n"
    ".globl func_800C86C8\n.set func_800C86C8, func_800C86C8__12Unk_800C87D8Pv\n"
    ".globl func_800C86E0\n.set func_800C86E0, func_800C86E0__12Unk_800C87D8P12GolBillboard\n"
    ".globl func_800C86F8\n.set func_800C86F8, func_800C86F8__12Unk_800C87D8P12Unk_800BCC90\n"
    ".globl func_800C8700\n.set func_800C8700, func_800C8700__12Unk_800C87D8P12Unk_800316E4\n"
    ".globl func_800C871C\n.set func_800C871C, func_800C871C__12Unk_800C87D8P12Unk_80000FA0\n"
    ".globl func_800C8724\n.set func_800C8724, func_800C8724__12Unk_800C87D8P17Unk_80025E7C_Item\n"
    ".globl func_800C8748\n.set func_800C8748, func_800C8748__12Unk_800C87D8P12Unk_80001820\n"
    ".globl func_800C8778\n.set func_800C8778, func_800C8778__12Unk_800C87D8P14GolModelEntity\n"
    ".globl func_800C8794\n.set func_800C8794, func_800C8794__12Unk_800C87D8P21GolModelMaterialTable\n"
    ".globl func_800C879C\n.set func_800C879C, func_800C879C__12Unk_800C87D8P12Unk_80002C58\n"
    ".globl func_800C87A4\n.set func_800C87A4, func_800C87A4__12Unk_800C87D8P12Unk_80002BC8\n"
    ".globl func_800C87AC\n.set func_800C87AC, func_800C87AC__12Unk_800C87D8P12Unk_800034F8\n");
#endif

// Releases what load made.
void Unk_800C87D8::unload(Unk_800C79C0* desc, s32 variant, s32 part) {
    Unk_800B46D8* mgr = D_801272D0;
    char name[8];

    if (desc != NULL) {
        func_8000D2FC(name, desc->names[(u8)variant][(u8)part]);
    }
    if (flags & 4) {
        mgr->func_800C8EE8(name, textures);
    }
    if (flags & 2) {
        mgr->func_800CA83C(name, materials);
    }
    if (flags & 0x10) {
        mgr->func_800C9358(name, skeleton, &bbb);
    }
    if (flags & 0x20) {
        if (flags & 0x2000) {
            mgr->func_800C9788(desc->names[0][(u8)part], anims);
        } else {
            mgr->func_800C9788(name, anims);
        }
    }
    if (flags & 0x40) {
        mgr->func_800CA72C(name, unk30);
    }
    if (flags & 1) {
        mgr->func_800C9B64(name, desc->unk20, model);
    }
    if (flags & 0x100) {
        mgr->func_800CA254(billboard);
    }
    if (flags & 0x800) {
        mgr->func_800CA204(unk3C);
    }
    if (flags & 0x1000) {
        mgr->func_800CA1B4(unk3C);
    }
    if ((flags & 0x80) && model != NULL) {
        mgr->func_800CA69C(materialTable);
    }
    if (flags & 0x200) {
        mgr->func_800CA2DC(name, boundingVolume);
    }
    if (flags & 0x400) {
        mgr->func_800CA278(bounded);
    }
    if ((flags & 8) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            mgr->func_800CA604(animEntity);
        } else if (unk30 != NULL) {
            mgr->func_800CA560(unk24);
        } else {
            mgr->func_800CA458(entity);
        }
    }
    flags = 0;
}

// Advances the animated model by `steps` frames, keeping its place and orientation.
void Unk_800C87D8::update(s32 steps) {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;

    if (animEntity != NULL) {
        animEntity->vfunc2(&pos);
        animEntity->vfunc17(&dir, &up);
        animEntity->vfunc4(steps);
        animEntity->vfunc3(&pos);
        animEntity->vfunc16(&dir, &up);
        if (flags & TRACKOBJ_ANIM_CHANGED) {
            flags = (flags & ~TRACKOBJ_ANIM_CHANGED) | TRACKOBJ_RADIUS_STALE;
        }
    }
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// The bounding radius (the half extents' length), recomputed when stale.
f32 Unk_800C87D8::getRadius() {
    Vec3f v;

    if (flags & TRACKOBJ_RADIUS_STALE) {
        getExtents(&v);
        radius = vec3_length(&v);
        if (radius == 0.0f) {
            switch (flags & TRACKOBJ_KIND) {
                case TRACKOBJ_MODEL:
                case TRACKOBJ_ANIMATED:
                    radius = entity->func_801223AC();
                    break;
                case TRACKOBJ_UNK24: {
                    GolModelBase* m = model;
                    Vec3f center = m->unk24;
                    radius = m->unk30;
                }
                default:
                    radius = 0.0f;
                    break;
            }
        }
        flags &= ~TRACKOBJ_RADIUS_STALE;
    }
    return radius;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

inline Unk_800C87D8::Unk_800C87D8() {
    flags = 0;
    textures = NULL;
    materials = NULL;
    model = NULL;
    materialTable = NULL;
    entity = NULL;
    animEntity = NULL;
    skeleton = NULL;
    anims = NULL;
    unk24 = NULL;
    boundingVolume = NULL;
    bounded = NULL;
    unk30 = NULL;
    billboard = NULL;
    world = NULL;
    bbb = NULL;
    radius = 0;
    unk3C = NULL;
}

inline Unk_800C87D8::~Unk_800C87D8() {
}

inline void Unk_800C87D8::func_800C87AC(Unk_800034F8* p) {
    textures = p;
}

inline void Unk_800C87D8::func_800C87A4(Unk_80002BC8* m) {
    materials = m;
}

inline void Unk_800C87D8::func_800C879C(Unk_80002C58* m) {
    model = m;
}

inline void Unk_800C87D8::func_800C8794(GolModelMaterialTable* t) {
    materialTable = t;
}

inline void Unk_800C87D8::func_800C8778(GolModelEntity* e) {
    entity = e;
    world = e;
    flags |= TRACKOBJ_MODEL;
}

inline void Unk_800C87D8::func_800C8748(Unk_80001820* e) {
    flags |= TRACKOBJ_ANIMATED;
    if (flags & TRACKOBJ_SKELETON) {
        flags ^= TRACKOBJ_SKELETON;
    }
    animEntity = e;
    world = e;
}

inline void Unk_800C87D8::func_800C8724(Unk_80025E7C_Item* s) {
    if (!(flags & TRACKOBJ_ANIMATED)) {
        flags |= TRACKOBJ_SKELETON;
    }
    skeleton = s;
}

inline void Unk_800C87D8::func_800C871C(Unk_80000FA0* a) {
    anims = a;
}

inline void Unk_800C87D8::func_800C8700(Unk_800316E4* e) {
    unk24 = e;
    world = e;
    flags |= TRACKOBJ_UNK24;
}

inline void Unk_800C87D8::func_800C86F8(Unk_800BCC90* p) {
    unk30 = p;
}

inline void Unk_800C87D8::func_800C86E0(GolBillboard* b) {
    billboard = b;
    flags |= 0x80000;
}

inline void Unk_800C87D8::func_800C86C8(void* p) {
    unk3C = p;
    flags |= 0x800000;
}

inline void Unk_800C87D8::func_800C86B0(void* p) {
    unk3C = p;
    flags |= 0x1000000;
}

inline void Unk_800C87D8::func_800C86A8(GolBoundingVolume* v) {
    boundingVolume = v;
}

inline void Unk_800C87D8::func_800C868C(GolBoundedEntity* e) {
    bounded = e;
    world = e;
    flags |= TRACKOBJ_BOUNDED;
}

inline s32 Unk_800C87D8::func_800C867C() {
    return flags & TRACKOBJ_KIND;
}

// The half extents of the box: the animation part's for an animated model, else the entity's, scaled.
#ifdef NON_MATCHING
void Unk_800C87D8::getExtents(Vec3f* out) {  // differs: the two scaling tails are cross-jumped into one
    switch (func_800C867C()) {
        case TRACKOBJ_ANIMATED: {
            anims->parts[animEntity->animIndex].getPos((f32*)out);
            vec3_scale(out, animEntity->scale * animEntity->anim[0]->unk40);
            break;
        }
        case TRACKOBJ_MODEL:
        case TRACKOBJ_UNK24: {
            entity->func_80122390(out);
            f32 s = model->unk40;
            out->x *= s;
            out->y *= s;
            out->z *= s;
            break;
        }
        default:
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_8FDA0", func_800C8270);
#endif

void Unk_800C87D8::getPos(Vec3f* out) {
    switch (func_800C867C()) {
        case TRACKOBJ_ANIMATED:
            animEntity->func_80122414(out);
            break;
        case TRACKOBJ_MODEL:
            entity->func_80122414(out);
            break;
        case TRACKOBJ_UNK24:
        case 0x200000:
        case TRACKOBJ_BOUNDED:
            world->func_80122414(out);
            break;
    }
}

void Unk_800C87D8::getSkeletonPos(Vec3f* out) {
    switch (func_800C867C()) {
        case TRACKOBJ_SKELETON:
        case TRACKOBJ_ANIMATED:
            skeleton->vfunc7(0)->vfunc17((f32*)out);
            break;
        case TRACKOBJ_MODEL:
            out->x = 0;
            out->y = 0;
            out->z = 0;
            break;
    }
}

void Unk_800C87D8::getRotation(Mat3f* out) {
    f32 quat[4];

    switch (func_800C867C()) {
        case TRACKOBJ_SKELETON:
        case TRACKOBJ_ANIMATED:
            skeleton->vfunc7(0)->vfunc6(quat);
            quat_to_mat3(quat, (f32*)out);
            break;
        case TRACKOBJ_MODEL:
            entity->vfunc18(out);
            break;
    }
}

void Unk_800C87D8::func_800C858C(s32 anim, s32 startFrame) {
    animEntity->func_8001FD7C(anim, startFrame);
}

void Unk_800C87D8::func_800C85AC(s32 anim) {
    animEntity->func_8001FEB8(anim);
}

// Plays animation `anim` (blending over 30 frames), or restarts it once it has ended.
void Unk_800C87D8::func_800C85CC(s32 anim, s32 loop) {
    u16 cur;

    if (animEntity->flags & 0x20000) {
        cur = animEntity->blendAnim;
    } else {
        cur = animEntity->animIndex;
    }
    if (anim == cur) {
        if (animEntity->func_8001FBD4()) {
            animEntity->func_8001FEB8(anim);
        }
    } else {
        animEntity->func_8001F038(anim, 30, 0.0f, 1, 0, loop);
        flags |= TRACKOBJ_ANIM_CHANGED;
    }
}

// The constructor's and destructor's atlas names until the atlas has the compiler's.
asm(".globl func_800C87D8\n.set func_800C87D8, __12Unk_800C87D8\n"
    ".globl func_800C87B4\n.set func_800C87B4, _._12Unk_800C87D8");
