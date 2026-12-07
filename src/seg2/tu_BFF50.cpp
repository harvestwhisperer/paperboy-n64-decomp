#include "common.h"
#include "types/unk_800B8BC8.h"
#include "types/unk_800B9300.h"
#include "types/unk_800F537C.h"
#include "types/unk_800BC580.h"
#include "types/unk_800BC6D0.h"
#include "types/unk_800BC3F0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_80113180.h"
#include "types/unk_80113994.h"
#include "types/unk_800F097C.h"
#include "types/unk_800F1B78.h"
#include "types/unk_800F1F80.h"
#include "types/unk_8011AFC4.h"
#include "types/unk_80111504.h"
#include "types/unk_800B4860.h"
#include "types/unk_80002C58.h"
#include "types/unk_800BD420.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "src/seg2/tu_BFF50.h"
#include "src/seg2/tu_E1810.h"
#include "src/seg2/tu_DDF60.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_BA020.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_D9810.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_4BF90.h"

// The other TUs' destructors under their atlas names until the atlas has the compiler's.
asm(".set _._12Unk_80113180, func_801130E8\n"
    ".set _._12Unk_801113AC, func_80111368\n"
    ".set _._12Unk_800F097C, func_800F0958\n");

// Releases everything the object holds: effects, children, world object, arrays, sounds.
void Unk_800B8BC8::vfunc24() {
    Unk_800BC3F0* factory;

    while (effects != NULL) {
        Unk_800BC6D0* next = effects->next;
        D_80129570->func_801195E8(effects);
        effects = next;
    }
    factory = D_801294E0;
    if (children != NULL) {
        delete[] children;
        children = NULL;
    }
    if (obj != NULL) {
        obj->vfunc2();
        factory->func_80115B80(obj);
        obj = NULL;
    }
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (spheres != NULL) {
        for (u32 i = 0; i < numSpheres; i++) {
            spheres[i].func_80113960();
        }
        delete[] spheres;
        spheres = NULL;
    }
    if (blobs != NULL) {
        for (u32 i = 0; i < numBlobs; i++) {
            blobs[i].func_800F0920();
        }
        delete[] blobs;
        blobs = NULL;
    }
    if (values != NULL) {
        delete[] values;
        values = NULL;
    }
    if (props != NULL) {
        delete[] props;
        props = NULL;
    }
    func_800F9BDC();
}

// Whether this object touches `other`: never its parent or child or a sibling; through their
// world objects when they have them (with the depth test unless either is GAMEOBJ_NO_Z and
// collides in 2D), else as plain world entities.
#ifdef NON_MATCHING
s32 Unk_800B8BC8::func_800F7DC0(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) {  // differs: the parents are compared through a0/a1 copies in the ROM; branch layout
    s32 useZ;
    s32 flat;
    Unk_800B8BC8* myParent = parent;
    Unk_800B8BC8* otherParent = other->parent;

    if (myParent != NULL || otherParent != NULL) {
        if (other == myParent || this == otherParent || myParent == otherParent) {
            return 0;
        }
    }
    useZ = 1;
    flat = 0;
    if (!func_800F9838()) {
        flat = !other->func_800FA798();
    }
    if (flat) {
        useZ = 0;
    }
    flat = 0;
    if (!other->func_800F9838()) {
        flat = !func_800FA798();
    }
    if (flat) {
        useZ = 0;
    }
    flat = 0;
    if (!other->func_800F9838()) {
        flat = !func_800F9838();
    }
    if (flat) {
        useZ = 0;
    }
    if (obj != NULL) {
        if (other->obj != NULL) {
            return obj->vfunc8(other->obj, depth, normal, point, useZ);
        }
        return obj->vfunc7(other, depth, normal, point);
    }
    if (other->obj != NULL) {
        return other->obj->vfunc7(this, depth, normal, point);
    }
    *depth = 0.0f;
    normal->x = 0.0f;
    normal->y = 0.0f;
    normal->z = 0.0f;
    return vfunc7(other);
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F7DC0);
#endif

// Places this child where its offset and orientation put it in the parent's frame.
void Unk_800B8BC8::func_800F7F70(Unk_800B8BC8* parent) {
    Vec3f pos;
    Vec3f up;
    Vec3f dir;

    parent->obj->obj->entity->vfunc14(&this->dir, &dir);
    parent->obj->obj->entity->vfunc14(&this->up, &up);
    parent->obj->obj->entity->vfunc12(&offset, &pos);
    vfunc31(&dir, &up);
    vfunc32(&pos, 0);
}

#ifdef NON_MATCHING
// Makes the object `name` of the object list and attaches it to this one: placed at `local`
// (in this object's frame), turned like this object, with this object's vfunc33 vector plus
// its forward/side/up axes scaled by `axes`.
void Unk_800B8BC8::vfunc35(Vec3f* axes, Vec3f* local, const char* name) {  // differs: draft; func_800F252C takes a third argument (1)
    char buf[0x58];
    Vec3f pos;
    Vec3f vec;
    Vec3f fwdPart;
    Vec3f upPart;
    Vec3f sidePart;
    Vec3f fwd;
    Vec3f up;
    Vec3f side;
    Vec3f moved;
    f32 f;
    Unk_800B8BC8* child;

    func_8000D270(buf, name);
    child = (Unk_800B8BC8*)func_800F252C(D_801286E0, (Unk_800CEAC0*)D_801286D0->func_800F1C40(((Unk_800F537C*)D_80128710)->func_800F5120(buf)));
    if (child->flags & GAMEOBJ_INSTANCED) {
        ((Unk_800B9300*)child)->func_80100EB8();
        child->vfunc28();
    }
    vfunc30(&fwd, &up);
    pos = this->pos;
    vfunc33(&vec, &f);
    side.x = fwd.y * up.z - fwd.z * up.y;
    side.y = fwd.z * up.x - fwd.x * up.z;
    side.z = fwd.x * up.y - fwd.y * up.x;
    vfunc14(local, &moved);
    pos.x += moved.x;
    pos.y += moved.y;
    pos.z += moved.z;
    fwdPart = fwd;
    upPart = up;
    sidePart = side;
    fwdPart.x *= axes->x;
    fwdPart.y *= axes->x;
    fwdPart.z *= axes->x;
    sidePart.x *= axes->y;
    sidePart.y *= axes->y;
    sidePart.z *= axes->y;
    upPart.x *= axes->z;
    upPart.y *= axes->z;
    upPart.z *= axes->z;
    vec.x += fwdPart.x;
    vec.y += fwdPart.y;
    vec.z += fwdPart.z;
    vec.x += upPart.x;
    vec.y += upPart.y;
    vec.z += upPart.z;
    vec.x += sidePart.x;
    vec.y += sidePart.y;
    vec.z += sidePart.z;
    child->parent = this;
    child->vfunc31(&fwd, &up);
    child->vfunc32(&pos, 1);
    child->vfunc34(&vec, f);
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F8064);
#endif

// Drops a coin ("GIcoin") 20 units above the object, once per level (the level's list of
// objects that gave theirs) and once per object.
void Unk_800B8BC8::func_800F839C() {
    if (!func_800FA970()) {
        return;
    }
    if (!func_800FA938()) {
        s8 index = D_80127330->func_800CD658((s32)this);
        if (!D_8006AB10->func_80008D3C(index)) {
            Vec3f dir;
            D_8006AB10->func_80008CE4(index);
            flags |= GAMEOBJ_COIN_DROPPED;
            memset(&dir, 0, sizeof(dir));
            Vec3f offset = { 0.0f, 20.0f, 0.0f };
            vfunc35(&offset, &dir, "GIcoin");
        }
    }
}

// The literals of vfunc22 and vfunc43, which the ROM has here, ahead of the functions'
// (word-aligned after "GIcoin").
__asm__(".pushsection .rodata\n    .align 2\n.popsection\n");
INCLUDE_RODATA("src/seg2/tu_BFF50", D_800B8B84);

INCLUDE_RODATA("src/seg2/tu_BFF50", D_800B8B88);

// Takes its description, place, flags, arrays and properties from a record of the object list.
void Unk_800B8BC8::func_800F8484(Unk_800F1B78* rec) {
    u32 i;

    unk64 = rec->unk9;
    unkCC = rec->unk48;
    unkCE = rec->unk4A;
    s32 type = rec->type;
    unk65 = type;
    u32 size = rec->propsSize;
    if (size != 0) {
        props = new u8[size];
        memcpy(props, rec->props, rec->propsSize);
    } else {
        props = NULL;
    }
    desc = rec->desc;
    rec->func_800F1390(&offset);
    rec->func_800F1488(&dir, &up);
    u32 recFlags = rec->flags;
    flags |= recFlags;
    numItems = rec->func_800F1968();
    if (numItems != 0) {
        items = new Unk_80113180[numItems];
        for (i = 0; i < numItems; i++) {
            items[i].func_80112E90(&rec->func_800F1368()[i]);
        }
    }
    numSpheres = rec->func_800F182C();
    if (numSpheres != 0) {
        spheres = new Unk_80113994[numSpheres];
        for (i = 0; i < numSpheres; i++) {
            spheres[i].func_801138F4(&rec->func_800F1340()[i]);
            Unk_80113994* sphere = (Unk_80113994*)(i * sizeof(Unk_80113994) + (u32)spheres);
            if (sphere->flags & 1) {
                sphere->func_80113400((Unk_80113994_Parent*)this);
            }
        }
    }
    numBlobs = rec->func_800F16F0();
    if (numBlobs != 0) {
        blobs = new Unk_800F097C[numBlobs];
        for (i = 0; i < numBlobs; i++) {
            blobs[i].func_800F089C(&rec->func_800F1318()[i]);
        }
    }
    numValues = rec->func_800F1640();
    if (numValues != 0) {
        s32* v = new s32[numValues];
        values = v;
        memcpy(v, rec->func_800F12F0(), numValues * sizeof(s32));
    }
}

// Makes `count` new items, from the current heap (D_801258DC) when one is set.
void Unk_800B8BC8::func_800F879C(u8 count) {
    numItems = count;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (count != 0) {
        items = NULL;
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            items = new Unk_80113180[count];
            func_8004B390();
        }
        if (items == NULL) {
            items = new Unk_80113180[count];
        }
    }
}

// The sounds of a hit by `other`: its 0xD0/0xD1 for descriptions named "?a"/"?c", then this
// object's 0xDC.
static inline void playHitSounds(Unk_800B8BC8* self, Unk_800B8BC8* other) {
    if (other != NULL && other->func_800FA9E0() && self->desc->name[0] != '\0') {
        char c = self->desc->name[1];
        if (c != '\0') {
            if (c == 'a' || c == 'A') {
                other->vfunc44(0xD0);
            } else if (c == 'c' || c == 'C') {
                other->vfunc44(0xD1);
            }
            self->vfunc44(0xDC);
        }
    }
}

void Unk_800B8BC8::vfunc54(Unk_800B8BC8* other) {
    if (vfunc50(0xA2)) {
        vfunc44(0xA2);
    } else {
        vfunc44(0xA1);
    }
    playHitSounds(this, other);
}

// A zero extent component draws as 0.1.
static inline f32 boxExtent(f32 v) {
    if (v == 0.0f) {
        v = 0.1f;
    }
    return v;
}

// Shows the debug box ("GBOX") at `pos` with half extents `extent`, turned by dir/up: its model's
// vertices are moved out to the extents (in model units) before it is drawn.
#ifdef NON_MATCHING
void Unk_800B8BC8::func_800F89F8(Vec3f pos, Vec3f extent, Vec3f dir, Vec3f up) {  // differs: draft: clamp loop and literal order differ
    Vec3f v;
    GdbVertexArray* verts;
    Unk_800B8BC8* box = (Unk_800B8BC8*)D_80127310->func_800CC3B8("GBOX");
    GolModelBase* model = box->obj->obj->entity->anim[0];
    u16 count;
    f32 zero;
    u32 i;

    model->vfunc11(&verts);
    count = verts->unk0;
    if (model->unk40 > 0.0f) {
        extent.x /= model->unk40;
        extent.y /= model->unk40;
        extent.z /= model->unk40;
        extent.x = boxExtent(extent.x);
        extent.y = boxExtent(extent.y);
        extent.z = boxExtent(extent.z);
        zero = 0.0f;
        for (i = 0; i < count; i++) {
            verts->vfunc6(i, &v);
            if (v.x > zero && extent.x > zero) {
                v.x = extent.x;
            }
            if (v.y > zero && extent.y > zero) {
                v.y = extent.y;
            }
            if (v.z > zero && extent.z > zero) {
                v.z = extent.z;
            }
            if (v.x < zero && extent.x > zero) {
                v.x = -extent.x;
            }
            if (v.y < zero && extent.y > zero) {
                v.y = -extent.y;
            }
            if (v.z < zero && extent.z > zero) {
                v.z = -extent.z;
            }
            verts->vfunc10(i, &v);
        }
        model->vfunc12(1, 0);
        box->vfunc32(&pos, 1);
        box->vfunc31(&dir, &up);
        box->obj->vfunc4();
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F89F8);
#endif

#ifdef NON_MATCHING
// Shows the object's bounding boxes: its world object's box, or with a BBB file one box per
// skeleton node (the file's min/max pairs, moved by the node's matrix).
void Unk_800B8BC8::func_800F8CD4() {  // differs: draft
    Unk_800C87D8* o = obj->obj;
    Vec3f extent;
    Vec3f dir;
    Vec3f up;
    Vec3f center;
    Vec3f pos;
    f32 root[4][3];
    f32 node[4][3];
    GolModelEntity* e;
    Unk_800BD420* skeleton;
    f32 scale;
    f32 inv;
    u32 i;

    if (o->bbb == NULL) {
        o->getPos(&pos);
        vfunc30(&dir, &up);
        obj->obj->getExtents(&extent);
        func_800F89F8(pos, extent, dir, up);
        return;
    }
    e = o->entity;
    e->vfunc24(0);
    scale = e->scale * e->anim[0]->unk40;
    for (i = 0; i < 3; i++) {
        root[i][0] = e->rotation.m[i][0] * scale;
        root[i][1] = e->rotation.m[i][1] * scale;
        root[i][2] = e->rotation.m[i][2] * scale;
    }
    root[3][0] = e->translation.x;
    root[3][1] = e->translation.y;
    root[3][2] = e->translation.z;
    skeleton = o->skeleton;
    skeleton->vfunc9(&root[0][0]);
    scale = e->scale * e->anim[0]->unk40;
    for (i = 0; i < (u32)skeleton->count; i++) {
        Vec3f* box = (Vec3f*)((u8*)o->bbb + i * 0x18);
        f32 s;

        skeleton->vfunc11(i, &node[0][0]);
        extent.x = (box[1].x - box[0].x) * 0.5f;
        extent.y = (box[1].y - box[0].y) * 0.5f;
        extent.z = (box[1].z - box[0].z) * 0.5f;
        center.x = (box[1].x + box[0].x) * 0.5f;
        center.y = (box[1].y + box[0].y) * 0.5f;
        center.z = (box[1].z + box[0].z) * 0.5f;
        s = o->entity->scale * o->entity->anim[0]->unk40;
        extent.x *= s;
        extent.y *= s;
        extent.z *= s;
        pos.x = center.x * node[0][0] + center.y * node[1][0] + center.z * node[2][0] + node[3][0];
        pos.y = center.x * node[0][1] + center.y * node[1][1] + center.z * node[2][1] + node[3][1];
        pos.z = center.x * node[0][2] + center.y * node[1][2] + center.z * node[2][2] + node[3][2];
        inv = 1.0f / scale;
        dir.x = node[0][0] * inv;
        dir.y = node[0][1] * inv;
        dir.z = node[0][2] * inv;
        up.x = node[2][0] * inv;
        up.y = node[2][1] * inv;
        up.z = node[2][2] * inv;
        func_800F89F8(pos, extent, dir, up);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F8CD4);
#endif

// Sets the debug sphere's size: its entity shows `scale` times its model.
static inline void setSphereScale(Unk_800B8BC8* sphere, f32 scale) {
    GolModelEntity* e = sphere->obj->obj->entity;
    e->halfExtent = -1.0f;
    e->scale = scale;
}

// Shows the debug sphere ("GSPH") around the object's world object.
void Unk_800B8BC8::func_800F91A0() {
    f32 radius = obj->obj->getRadius();
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Unk_800B8BC8* sphere;
    Vec3f* p = &pos;

    obj->obj->getPos(p);
    vfunc30(&dir, &up);
    sphere = (Unk_800B8BC8*)D_80127310->func_800CC3B8("GSPH");
    setSphereScale(sphere, radius * 0.1f);
    sphere->vfunc32(p, 1);
    sphere->vfunc31(&dir, &up);
    sphere->obj->vfunc4();
}

// Scales the colours of the model's vertices by brightness/256 (blue +16), up to 255.
void Unk_800B8BC8::func_800F92BC(s32 brightness) {
    u8 color[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    GdbVertexArray* verts = NULL;
    Unk_80002C58* model;

    if (obj != NULL && obj->obj != NULL && (model = obj->obj->model) != NULL && model->unk44 == 0) {
        s32 count;
        s32 i;
        s16 r;
        s16 g;
        s16 b;

        model->vfunc11(&verts);
        count = verts->unk0;
        for (i = 0; i < count; i++) {
            verts->vfunc9(i, color);
            r = (u32)(color[0] * brightness) >> 8;
            g = (u32)(color[1] * brightness) >> 8;
            b = ((u32)(color[2] * brightness) >> 8) + 16;
            if (r > 0xFF) {
                r = 0xFF;
            }
            if (g > 0xFF) {
                g = 0xFF;
            }
            if (b > 0xFF) {
                b = 0xFF;
            }
            color[0] = r;
            color[1] = g;
            color[2] = b;
            verts->vfunc13(i, color);
        }
        model->vfunc12(1, 0);
    }
}

// Whether the description's name contains "BOSS".
s32 Unk_800B8BC8::func_800F9458() {
    char name[16];
    char* p;

    func_8000D2C0(name, desc);
    for (p = name; *p != '\0'; p++) {
        *p += (u8)('A' - 'a');
    }
    return strstr(name, "BOSS") != NULL;
}

s32 Unk_800B8BC8::vfunc50(s32 id) {
    return vfunc49(id - 0xA1);
}

s32 Unk_800B8BC8::vfunc49(s32 id) {
    Unk_8004D5DC* s = &sounds;

    if (s->bank == NULL) {
        return 0;
    }
    return s->func_8004D4A4(id);
}

void Unk_800B8BC8::func_800F950C(s32 i, s32 v) {
    values[i] = v;
}

s32 Unk_800B8BC8::func_800F9520(s32 i) {
    return values[i];
}

Unk_800F097C* Unk_800B8BC8::func_800F9538(s32 i) {
    return &blobs[i];
}

Unk_80113994* Unk_800B8BC8::func_800F9550(s32 i) {
    return &spheres[i];
}

Unk_80113180* Unk_800B8BC8::func_800F9568(s32 i) {
    return &items[i];
}

void Unk_800B8BC8::vfunc40() {
    unkD0 = 1;
}

void Unk_800B8BC8::vfunc56(f32 speed) {
}

// Adds the description's points to the level's score, half as much again for kind 0x2E.
void Unk_800B8BC8::vfunc55(s32 kind) {
    s32 points = *(u16*)((u8*)desc + 0x9C);

    if (kind == 0x2E) {
        points += points >> 1;
    }
    D_80127330->unk68 += points;
    D_80127330->unk6C += points;
}

// Sets the vertex colours of the world object's model.
void Unk_800B8BC8::func_800F95D4(ColorRGBA* colors, u32 count) {
    GdbVertexArray* verts = NULL;
    Unk_80002C58* model;

    if (obj != NULL && obj->obj != NULL && (model = obj->obj->model) != NULL) {
        u32 i;

        model->vfunc11(&verts);
        for (i = 0; i < count; i++) {
            verts->vfunc13(i, (u8*)&colors[i]);
        }
        model->vfunc12(1, 0);
    }
}

INCLUDE_RODATA("src/seg2/tu_BFF50", D_800B8BC8);
// The compiler's name for the vtable the constructor stores.
asm(".set _vt.12Unk_800B8BC8, D_800B8BC8");

// Shows the debug sphere ("GSPH") of radius `radius` at `pos`.
void Unk_800B8BC8::func_800F96A4(Vec3f* pos, f32 radius) {
    Vec3f center;
    Vec3f dir;
    Vec3f up;
    Unk_800B8BC8* sphere;

    obj->obj->getPos(&center);
    vfunc30(&dir, &up);
    sphere = (Unk_800B8BC8*)D_80127310->func_800CC3B8("GSPH");
    setSphereScale(sphere, radius * 0.1f);
    sphere->vfunc32(pos, 1);
    sphere->vfunc31(&dir, &up);
    sphere->obj->vfunc4();
}

s32 Unk_800B8BC8::func_800F97B0() {
    return 0;
}

// The effect made from the Master.EDB record `name`.
Unk_800BC6D0* Unk_800B8BC8::func_800F97B8(const char* name) {
    Unk_800BC6D0* effect = effects;

    while (effect != NULL) {
        s32 differs = func_8000D374(name, (const char*)&effect->record->unk14);
        if (differs == 0) {
            return effect;
        }
        effect = effect->next;
    }
    return NULL;
}

void Unk_800B8BC8::func_800F9810(Unk_800BC6D0* effect) {
    effect->next = effects;
    effects = effect;
}

u32 Unk_800B8BC8::func_800F9820() {
    return !((desc->flags >> 1) & 1);
}

u32 Unk_800B8BC8::func_800F9838() {
    return !((desc->flags >> 13) & 1);
}

u32 Unk_800B8BC8::func_800F9850() {
    return desc->flags & 1;
}

void Unk_800B8BC8::vfunc53(Unk_800B8BC8* other) {
    vfunc44(0xA1);
    playHitSounds(this, other);
}

void Unk_800B8BC8::func_800F9934(Unk_800B8BC8* other) {
    playHitSounds(this, other);
}

void Unk_800B8BC8::vfunc46() {
    Unk_8004D5DC* s = &sounds;

    if (s->bank != NULL) {
        s->func_8004D44C();
    }
}

void Unk_800B8BC8::vfunc45() {
    Unk_8004D5DC* s = &sounds;

    if (s->bank != NULL) {
        s->func_8004D478();
    }
}

void Unk_800B8BC8::vfunc52(s32 id, f32 volume) {
    vfunc51(id - 0xA1, volume);
}

void Unk_800B8BC8::vfunc51(s32 id, f32 volume) {
    if (func_800FA810()) {
        Unk_8004D5DC* s = &sounds;

        if (s->bank != NULL) {
            s->func_8004D380((Unk_8004C158_Owner*)this, id, volume);
        }
    }
}

s32 Unk_800B8BC8::vfunc48(s32 id) {
    return vfunc47(id - 0xA1);
}

s32 Unk_800B8BC8::vfunc47(s32 id) {
    if (func_800FA810()) {
        Unk_8004D5DC* s = &sounds;

        if (s->bank == NULL) {
            return 0;
        }
        return s->func_8004D3EC((Unk_8004C158_Owner*)this, id);
    }
    return 0;
}

void Unk_800B8BC8::vfunc44(s32 id) {
    vfunc43(id - 0xA1);
}

void Unk_800B8BC8::vfunc43(s32 id) {
    char name[8];

    func_8000D270(name, D_800B8B88); // "SCRYU"
    func_8000D374((const char*)desc, name);
    Unk_8004D5DC* s = &sounds;
    if (s->bank != NULL) {
        s->func_8004D4C8((Unk_8004C158_Owner*)this, id);
    }
}

void Unk_800B8BC8::func_800F9BDC() {
    sounds.func_8004D524();
}

// Opens the sound bank its description names (else the one named like the description).
#ifdef NON_MATCHING
void Unk_800B8BC8::vfunc22() {  // differs: the second copy's arguments set in the other order (delay slots)
    Unk_8004D5DC* s = &sounds;

    if (s->bank != NULL) {
        s->func_8004D524();
    }
    char name[8] = "";
    if (desc != NULL) {
        func_8000D2FC(name, (u8*)desc + 0x10);
        if (name[0] == '\0') {
            func_8000D2FC(name, desc->name);
        }
    }
    sounds.func_8004D560(name, &pos);
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F9BF8);
#endif


void Unk_800B8BC8::func_800F9C88(u8 count) {
    numValues = count;
    if (values != NULL) {
        delete[] values;
        values = NULL;
    }
    if (count != 0) {
        values = new s32[count];
    }
}

void Unk_800B8BC8::func_800F9CE4(u8 count) {
    numBlobs = count;
    if (blobs != NULL) {
        delete[] blobs;
        blobs = NULL;
    }
    if (count != 0) {
        blobs = new Unk_800F097C[count];
    }
}

void Unk_800B8BC8::func_800F9DCC(u8 count) {
    numSpheres = count;
    if (spheres != NULL) {
        delete[] spheres;
        spheres = NULL;
    }
    if (count != 0) {
        spheres = new Unk_80113994[count];
    }
}

u8 Unk_800B8BC8::func_800F9EB4() {
    return numValues;
}

u8 Unk_800B8BC8::func_800F9EC0() {
    return numBlobs;
}

u8 Unk_800B8BC8::func_800F9ECC() {
    return numSpheres;
}

u8 Unk_800B8BC8::func_800F9ED8() {
    return numItems;
}

void Unk_800B8BC8::func_800F9EE4() {
}

// A coin object already given in this level (or with the level's coins off) drops none.
#ifdef NON_MATCHING
void Unk_800B8BC8::func_800F9EEC() {  // differs: given = FALSE scheduled one instruction early
    if (func_800FA970() && D_80127330 != NULL) {
        s32 given;
        GameSubContext* sub;

        D_80127330->func_800CD690((s32)this);
        Unk_800B4860* levels = D_80127330;
        given = FALSE;
        s8 index = levels->func_800CD658((s32)this);
        sub = D_8006AB10;
        if (sub->func_80008D3C(index)) {
            given = TRUE;
        } else if (sub->unk20 != 0) {
            given = TRUE;
        }
        if (given) {
            flags |= GAMEOBJ_COIN_DROPPED;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800F9EEC);
#endif

void Unk_800B8BC8::vfunc28() {
    func_800F9EEC();
    vfunc22();
}

void Unk_800B8BC8::func_800F9FCC(f32 scale) {
    setSphereScale(this, scale);
}

f32 Unk_800B8BC8::func_800F9FEC() {
    GolModelEntity* e = obj->obj->entity;
    f32 scale = 1.0f;

    if (e != NULL) {
        scale = e->scale;
    }
    return scale;
}

s32 Unk_800B8BC8::vfunc29() {
    return *(s32*)((u8*)desc + 0x70);
}

void Unk_800B8BC8::vfunc34(Vec3f* v, f32 f) {
}

void Unk_800B8BC8::vfunc33(Vec3f* v, f32* f) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
    *f = 0.0f;
}

void Unk_800B8BC8::vfunc32(Vec3f* pos, s32 arg) {
    u32 i;

    if (obj != NULL) {
        obj->obj->world->vfunc3(pos);
    }
    this->pos = *pos;
    for (i = 0; i < numChildren; i++) {
        children[i]->func_800F7F70(this);
    }
    D_80129040->table.func_800EE6E8(this, arg);
}

void Unk_800B8BC8::vfunc31(Vec3f* dir, Vec3f* up) {
    u32 i;

    obj->obj->world->vfunc16(dir, up);
    for (i = 0; i < numChildren; i++) {
        children[i]->func_800F7F70(this);
    }
}

void Unk_800B8BC8::vfunc30(Vec3f* dir, Vec3f* up) {
    GolOrientedEntity* world = (GolOrientedEntity*)obj->obj->world;
    dir->x = world->rotation.m[0][0];
    dir->y = world->rotation.m[0][1];
    dir->z = world->rotation.m[0][2];
    up->x = world->rotation.m[2][0];
    up->y = world->rotation.m[2][1];
    up->z = world->rotation.m[2][2];
}

f32 Unk_800B8BC8::func_800FA1C8() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y + obj->obj->getRadius();
}

f32 Unk_800B8BC8::func_800FA210() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y - obj->obj->getRadius();
}

f32 Unk_800B8BC8::func_800FA258() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x + obj->obj->getRadius();
}

f32 Unk_800B8BC8::func_800FA2A0() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x - obj->obj->getRadius();
}

f32 Unk_800B8BC8::func_800FA2E8() {
    return obj->obj->getRadius();
}

void Unk_800B8BC8::func_800FA30C(Vec3f* out) {
    obj->obj->getPos(out);
}

s32 Unk_800B8BC8::func_800FA330(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) {
    if (func_800FA86C() || other->func_800FA86C()) {
        return 0;
    }
    return func_800F7DC0(other, depth, normal, point);
}

void Unk_800B8BC8::func_800FA37C() {
    if (func_800FA86C() && *(s32*)((u8*)desc + 0x84) == 0) {
        D_80129040->table.func_800EF01C(this);
        flags &= ~GAMEOBJ_LISTED;
    }
}

void Unk_800B8BC8::func_800FA3DC() {
    D_80129040->table.func_800EEF4C(this);
    flags |= GAMEOBJ_LISTED;
}

// func_800FA544, func_800FA530 and func_800FA4B8 as the functions before them inline them.
static inline void activate(Unk_800B8BC8* self) {
    self->flags |= GAMEOBJ_ACTIVE;
}

static inline void deactivate(Unk_800B8BC8* self) {
    self->flags &= ~GAMEOBJ_ACTIVE;
}

// Puts the object back into the world.
static inline void putBack(Unk_800B8BC8* self) {
    self->flags &= ~GAMEOBJ_REMOVED;
    if (!self->func_800FA860()) {
        activate(self);
    }
    if (self->func_800FA86C()) {
        self->func_800FA37C();
    }
}

// Shows the object again (after vfunc39), back in the world if it was removed.
void Unk_800B8BC8::func_800FA41C() {
    flags &= ~GAMEOBJ_HIDDEN;
    if (func_800FA850()) {
        putBack(this);
    }
}

void Unk_800B8BC8::vfunc39() {
    flags |= GAMEOBJ_HIDDEN;
    vfunc38();
}

void Unk_800B8BC8::func_800FA4B8() {
    putBack(this);
}

void Unk_800B8BC8::vfunc38() {
    flags |= GAMEOBJ_REMOVED;
    deactivate(this);
    func_800FA3DC();
}

void Unk_800B8BC8::func_800FA530() {
    deactivate(this);
}

void Unk_800B8BC8::func_800FA544() {
    activate(this);
}

s32 Unk_800B8BC8::vfunc27() {
    s32 r;

    if (!(flags & GAMEOBJ_ACTIVE)) {
        return 0;
    }
    r = obj->vfunc4();
    if (effects != NULL) {
        effects->vfunc4();
    }
    return r;
}

void Unk_800B8BC8::vfunc26(s32 steps) {
    if (effects != NULL) {
        effects->vfunc3(steps);
    }
}

void Unk_800B8BC8::func_800FA5F4(s32 i, Unk_800B8BC8* child) {
    children[i] = child;
}

void Unk_800B8BC8::func_800FA608(u32 count) {
    numChildren = count;
    if (count != 0) {
        children = new Unk_800B8BC8*[count];
    } else {
        children = NULL;
    }
}

void Unk_800B8BC8::vfunc23(Unk_800BC580* obj) {
    this->obj = obj;
    if (obj != NULL) {
        func_80122330(obj->obj->getRadius());
    }
}

#ifdef NON_MATCHING
Unk_800B8BC8::~Unk_800B8BC8() {  // differs: matches; needs its atlas name (_._12Unk_800B8BC8)
}
#else
INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA684);
#endif

Unk_800B8BC8::Unk_800B8BC8() : obj(NULL), effects(NULL), props(NULL), desc(NULL), items(NULL), spheres(NULL), blobs(NULL), values(NULL), children(NULL), next(NULL), parent(NULL), numChildren(0), flags(GAMEOBJ_ACTIVE | GAMEOBJ_SOUND_4 | GAMEOBJ_LISTED) {
    unkC8 = 0xA0;
    unkD0 = 0;
}

// The in-class members of unk_800B8BC8.h (in reverse order of declaration: they come out after
// the vtable once tu_BFF50 holds `#pragma implementation`; see research/decomp/seg2_tu_BFF50.md).
INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA768);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA774);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA788);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA798);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA7A8);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA7BC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA7CC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA7DC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA7F0);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA800);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA810);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA834);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA840);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA850);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA860);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA86C);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA878);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA880);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA888);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8A4);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8AC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8B8);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8C4);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8D0);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8DC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8E8);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA8F4);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA900);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA910);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA938);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA948);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA970);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA980);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9A8);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9BC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9CC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9E0);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9EC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FA9FC);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA0C);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA1C);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA2C);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA38);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA44);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA4C);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA54);

INCLUDE_ASM("src/seg2/tu_BFF50", func_800FAA60);

// The in-class virtuals' compiler names, for subclass vtables, until this TU emits them.
asm(".globl vfunc25__12Unk_800B8BC8\n.set vfunc25__12Unk_800B8BC8, func_800FAA60\n"
    ".globl vfunc36__12Unk_800B8BC8\n.set vfunc36__12Unk_800B8BC8, func_800FA880\n"
    ".globl vfunc37__12Unk_800B8BC8\n.set vfunc37__12Unk_800B8BC8, func_800FA878\n"
    ".globl vfunc41__12Unk_800B8BC8\n.set vfunc41__12Unk_800B8BC8, func_800FA7BC\n"
    ".globl vfunc42__12Unk_800B8BC8\n.set vfunc42__12Unk_800B8BC8, func_800FA7A8\n");
