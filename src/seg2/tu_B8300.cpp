#include "common.h"
#include "types/unk_800B9300.h"
#include "types/unk_800F537C.h"
#include "types/unk_800F1B78.h"
#include "types/unk_800F097C.h"
#include "types/unk_800F0CF8.h"
#include "types/unk_800F0B74.h"
#include "types/unk_800B8BC8.h"
#include "types/unk_80113180.h"
#include "types/unk_80113994.h"
#include "types/unk_800CB950.h"
#include "types/unk_800F1B78_props.h"
#include "src/seg2/tu_B8300.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"

// The properties blocks' constructors: defined here, the one user, so that only this TU
// emits their "NULL".
inline Unk_800F1B78_Props::Unk_800F1B78_Props() {
    for (s32 i = 0; i < UI_LINK_COUNT; i++) {
        strcpy(names[i], "NULL");
    }
    text[0] = '\0';
    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0xFF;
    hidden = 0;
}

inline Unk_800F1B78_Props5::Unk_800F1B78_Props5() {
    blinks = 0;
    scrolls = 0;
    onTime = 0;
    offTime = 0;
    duration = 0;
    scrollStep = 0;
    direction = 0;
    top = 0;
    bottom = 0;
    start = 0;
    caption[0] = '\0';
    delay = 0;
}

inline Unk_800F1B78_Props3::Unk_800F1B78_Props3() {
    unk54 = 0;
    unk58 = 0;
}

inline Unk_800F1B78_Props4::Unk_800F1B78_Props4() {
    unkA0 = -1;
    unk64 = 0;
    unk68 = 0;
    unkA4 = 0;
    unkA8 = 0;
    unkAC = 0;
    unk7C.x = 0;
    unk7C.y = 0;
    unk7C.z = 0;
    unk88.x = 0;
    unk88.y = 0;
    unk88.z = 0;
    unk94.x = 0;
    unk94.y = 0;
    unk94.z = 0;
}

inline Unk_800F1B78_Props2::Unk_800F1B78_Props2() {
    count = 0;
    index = 0;
    for (s32 i = 0; i < 5; i++) {
        strcpy(options[i], "NULL");
    }
}

inline Unk_800F1B78_Props6::Unk_800F1B78_Props6() {
    unk54 = 0;
    for (u32 i = 0; i < 0x8C; i++) {
        entries[i].unk0 = 0;
    }
}

inline Unk_800F1B78_Props7::Unk_800F1B78_Props7() {
    color2[0] = 0xFF;
    color2[1] = 0xFF;
    color2[2] = 0xFF;
    color2[3] = 0xFF;
}

// Fields of the object descriptions (Unk_800C79C0) the groups read; reported, not in its
// header yet.
static inline u8 descInstanceCount(Unk_800C79C0* desc) {
    return *((u8*)desc + 0x95);
}

static inline Unk_800B8BC8* descFirstInstance(Unk_800C79C0* desc) {
    return *(Unk_800B8BC8**)((u8*)desc + 0xA8);
}

static inline s32 descIndex(Unk_800C79C0* desc) {
    return *(s32*)((u8*)desc + 0xB4);
}

// Builds the object groups the named data blocks `blobs` describe: a block with no data names a
// description (all its instances), one with data lists instance numbers of the description it
// names; unk10 is the group. `*outCount` gets the number of groups.
#ifdef NON_MATCHING
Unk_800F0CF8* func_800EFF20(Unk_800F097C* blobs, u32 count, u32* outCount) {  // differs: draft
    Unk_800F537C* db = (Unk_800F537C*)D_80128710;
    Unk_800F0CF8* groups = NULL;
    u32 maxGroup;
    u32 i;
    u32 j;

    if (count == 0) {
        *outCount = 0;
        return groups;
    }
    maxGroup = 0;
    for (i = 0; i < count; i++) {
        if (maxGroup < blobs[i].unk10) {
            maxGroup = blobs[i].unk10;
        }
    }
    *outCount = maxGroup + 1;
    groups = new Unk_800F0CF8[maxGroup + 1];
    for (i = 0; i < count; i++) {
        Unk_800F0CF8* g = &groups[blobs[i].unk10];
        if (blobs[i].size != 0) {
            g->numObjects += blobs[i].size;
        } else {
            g->numDescs++;
        }
    }
    for (i = 0; i < *outCount; i++) {
        if (groups[i].numDescs != 0) {
            groups[i].descs = new s32[groups[i].numDescs];
            groups[i].numDescs = 0;
        }
        if (groups[i].numObjects != 0) {
            groups[i].objects = new Unk_800B8BC8*[groups[i].numObjects];
            groups[i].numObjects = 0;
        }
    }
    for (i = 0; i < count; i++, blobs++) {
        u8 g = blobs->unk10;
        if (blobs->size == 0) {
            if (db->func_800F4FB4(blobs->name)) {
                groups[g].descs[groups[g].numDescs++] = db->func_800F5034(blobs->name);
            }
        } else {
            for (j = 0; j < blobs->size; j++) {
                groups[g].objects[groups[g].numObjects++] = db->func_800F4DB8(blobs->name, blobs->data[j]);
            }
        }
    }
    return groups;
}
#else
INCLUDE_ASM("src/seg2/tu_B8300", func_800EFF20);
#endif

inline Unk_800F0B74::Unk_800F0B74() {
}

inline Unk_800F0B74::~Unk_800F0B74() {
}

// Starts walking `g`: its objects, then the instances of its descriptions from the first one
// that has any; `total` counts them all.
static inline void iterStart(Unk_800F0B74* it, Unk_800F0CF8* g) {
    Unk_800F537C* db = (Unk_800F537C*)D_80128710;
    u32 i;

    it->group = g;
    it->objectIndex = 0;
    it->base = 0;
    it->total = g->numObjects;
    it->cur = NULL;
    it->descIndex = 0;
    while (it->descIndex < it->group->numDescs) {
        Unk_800C79C0* desc = db->func_800F5108(it->group->descs[it->descIndex]);
        it->count = descInstanceCount(desc);
        if (it->count != 0) {
            it->cur = descFirstInstance(desc);
            break;
        }
        it->descIndex++;
    }
    for (i = it->descIndex; i < it->group->numDescs; i++) {
        it->total += descInstanceCount(db->func_800F5108(it->group->descs[i]));
    }
}

// Whether an object of the group (not removed from the world) stands inside `sphere`.
s32 Unk_800F0CF8::func_800F01B0(Unk_80113994* sphere) {
    Unk_800F0B74 it;
    Unk_800B8BC8* obj;

    if (sphere == NULL) {
        return 0;
    }
    iterStart(&it, this);
    if (it.total == 0) {
        return 0;
    }
    while ((obj = it.func_800F0994()) != NULL) {
        Vec3f pos = obj->pos;
        if (sphere->func_801135A4(&pos)) {
            return 1;
        }
    }
    return 0;
}

// Calls func_800FB8D0 (tu_C2F00) with `arg` on the group's objects made from records (those
// of `parent` only, when given).
void Unk_800F0CF8::func_800F02FC(s32 arg, Unk_800B8BC8* parent) {
    Unk_800F0B74 it;
    Unk_800B8BC8* obj;

    iterStart(&it, this);
    if (it.total == 0) {
        return;
    }
    while ((obj = it.func_800F0994()) != NULL) {
        if (parent != NULL && parent != obj->parent) {
            continue;
        }
        if (obj->func_800FAA1C()) {
            ((Unk_800B9300*)obj)->func_800FB8D0(arg);
        }
    }
}

// Sends `msg` to the group's objects made from records (those of `parent` only, when given).
void Unk_800F0CF8::func_800F0458(Unk_800CB950 msg, Unk_800B8BC8* parent) {
    Unk_800F0B74 it;
    Unk_800B8BC8* obj;

    iterStart(&it, this);
    if (it.total == 0) {
        return;
    }
    while ((obj = it.func_800F0994()) != NULL) {
        if (parent != NULL && parent != obj->parent) {
            continue;
        }
        if (obj->func_800FAA1C()) {
            obj->vfunc20(msg);
        }
    }
}

// The group's object number `index`.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800F0B74::func_800F05E4(u32 index) {  // differs: draft: the description walk is shaped differently
    Unk_800F537C* db;
    Unk_800C79C0* desc;
    u32 i;

    if (index < group->numObjects) {
        return group->objects[index];
    }
    if (cur == NULL) {
        return NULL;
    }
    db = (Unk_800F537C*)D_80128710;
    desc = db->func_800F5108(group->descs[descIndex]);
    while (base + count < index) {
        base += count;
        descIndex++;
        desc = db->func_800F5108(group->descs[descIndex]);
        count = descInstanceCount(desc);
    }
    index -= base;
    cur = descFirstInstance(desc);
    for (i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur;
}
#else
INCLUDE_ASM("src/seg2/tu_B8300", func_800F05E4);
#endif

// The next object of the group, NULL after the last.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800F0B74::func_800F0708() {  // differs: first branch and the description search laid out differently; count is reloaded in the ROM
    Unk_800B8BC8* obj;
    u32 i = objectIndex;

    if (i < group->numObjects) {
        objectIndex = i + 1;
        return group->objects[i];
    }
    if (cur == NULL) {
        return NULL;
    }
    obj = cur;
    objectIndex++;
    if (objectIndex < base + count) {
        cur = cur->next;
    } else {
        base += count;
        descIndex++;
        if (descIndex >= group->numDescs) {
            cur = NULL;
        } else {
            Unk_800F537C* db = (Unk_800F537C*)D_80128710;
            Unk_800C79C0* desc;

            while (1) {
                desc = db->func_800F5108(group->descs[descIndex]);
                count = descInstanceCount(desc);
                if (count != 0) {
                    cur = descFirstInstance(desc);
                    break;
                }
                descIndex++;
                if (descIndex >= group->numDescs) {
                    cur = NULL;
                    break;
                }
            }
        }
    }
    return obj;
}
#else
INCLUDE_ASM("src/seg2/tu_B8300", func_800F0708);
#endif

void Unk_800F097C::func_800F0850(u32 size) {
    this->size = size;
    data = new u8[size];
}

void Unk_800F097C::func_800F0880(const char* name) {
    func_8000D2FC(this->name, name);
}

// Copies `src` (its own copy of the data).
void Unk_800F097C::func_800F089C(Unk_800F097C* src) {
    unk10 = src->unk10;
    func_800F0880(src->name);
    size = src->size;
    if (data != NULL) {
        delete[] data;
    }
    data = NULL;
    if (size != 0) {
        data = new u8[size];
        memcpy(data, src->data, size);
    }
}

void Unk_800F097C::func_800F0914(Unk_800F097C* src) {
    unk10 = src->unk10;
}

void Unk_800F097C::func_800F0920() {
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

Unk_800F097C::~Unk_800F097C() {
}

Unk_800F097C::Unk_800F097C() {
    name[0] = '\0';
    size = 0;
    data = NULL;
    unk10 = 0;
}

// The next object still in the world.
Unk_800B8BC8* Unk_800F0B74::func_800F0994() {
    Unk_800B8BC8* obj;

    do {
        obj = func_800F0708();
    } while (obj != NULL && obj->func_800FA850());
    return obj;
}

// Whether `obj` is in the group (named, or an instance of one of its descriptions).
s32 Unk_800F0CF8::func_800F09E0(Unk_800B8BC8* obj) {
    u32 i;
    s32 index;

    if (obj == NULL) {
        return 0;
    }
    i = 0;
    for (; i < numObjects; i++) {
        Unk_800B8BC8* o = objects[i];
        if (o == obj) {
            return 1;
        }
    }
    i = 0;
    index = descIndex(obj->desc);
    for (; i < numDescs; i++) {
        s32 d = descs[i];
        if (d == index) {
            return 1;
        }
    }
    return 0;
}

void Unk_800F0B74::func_800F0A64(Unk_800F0CF8* group) {
    iterStart(this, group);
}

// The iterator's in-class destructor and constructor, out of line.
INCLUDE_ASM("src/seg2/tu_B8300", _._12Unk_800F0B74);

INCLUDE_ASM("src/seg2/tu_B8300", __12Unk_800F0B74);

// The group's arrays go (func_800F0C34, inlined here).
static inline void groupRelease(Unk_800F0CF8* g) {
    if (g->descs != NULL) {
        delete[] g->descs;
    }
    g->numDescs = 0;
    if (g->objects != NULL) {
        delete[] g->objects;
    }
    g->numObjects = 0;
}

// Frees the `count` groups func_800EFF20 made.
void func_800F0B7C(Unk_800F0CF8* groups, u32 count) {
    u32 i;

    if (groups != NULL) {
        for (i = 0; i < count; i++) {
            groupRelease(&groups[i]);
        }
        delete[] groups;
    }
}

void Unk_800F0CF8::func_800F0C34() {
    groupRelease(this);
}

void Unk_800F0CF8::func_800F0C80(u32 numObjects, u32 numDescs) {
    this->numDescs = numDescs;
    this->numObjects = numObjects;
    if (this->numDescs != 0) {
        descs = new s32[this->numDescs];
    }
    if (this->numObjects != 0) {
        objects = new Unk_800B8BC8*[this->numObjects];
    }
}

// The group's in-class destructor and constructor, out of line.
INCLUDE_ASM("src/seg2/tu_B8300", _._12Unk_800F0CF8);

INCLUDE_ASM("src/seg2/tu_B8300", __12Unk_800F0CF8);

// Frees what the record holds.
void Unk_800F1B78::func_800F0D10() {
    u32 i;

    if (props != NULL) {
        delete props;
    }
    if (items != NULL) {
        delete[] items;
    }
    if (spheres != NULL) {
        for (i = 0; i < numSpheres; i++) {
            spheres[i].func_80113960();
        }
        if (spheres != NULL) {
            delete[] spheres;
        }
    }
    for (i = 0; i < numBlobs; i++) {
        blobs[i].func_800F0920();
    }
    if (blobs != NULL) {
        delete[] blobs;
    }
    if (values != NULL) {
        delete[] values;
    }
}

// Makes a fresh properties block of type `type` (1-7).
#ifdef NON_MATCHING
void Unk_800F1B78::func_800F0EBC(s32 type) {  // differs: draft: the properties constructors' stores scheduled differently (0x410 vs 0x434)
    this->type = type;
    if (props != NULL) {
        delete props;
    }
    switch (type) {
        case 1:
            props = new Unk_800F1B78_Props1;
            propsSize = sizeof(Unk_800F1B78_Props1);
            break;
        case 2:
            props = new Unk_800F1B78_Props2;
            propsSize = sizeof(Unk_800F1B78_Props2);
            break;
        case 3:
            props = new Unk_800F1B78_Props3;
            propsSize = sizeof(Unk_800F1B78_Props3);
            break;
        case 4:
            props = new Unk_800F1B78_Props4;
            propsSize = sizeof(Unk_800F1B78_Props4);
            break;
        case 5:
            props = new Unk_800F1B78_Props5;
            propsSize = sizeof(Unk_800F1B78_Props5);
            break;
        case 6:
            props = new Unk_800F1B78_Props6;
            propsSize = sizeof(Unk_800F1B78_Props6);
            break;
        case 7:
            props = new Unk_800F1B78_Props7;
            propsSize = sizeof(Unk_800F1B78_Props7);
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B8300", func_800F0EBC);
#endif

// The arrays and the place are the object's once it exists.
s32* Unk_800F1B78::func_800F12F0() {
    if (!instanced) {
        return values;
    }
    return obj->values;
}

Unk_800F097C* Unk_800F1B78::func_800F1318() {
    if (!instanced) {
        return blobs;
    }
    return obj->blobs;
}

Unk_80113994* Unk_800F1B78::func_800F1340() {
    if (!instanced) {
        return spheres;
    }
    return obj->spheres;
}

Unk_80113180* Unk_800F1B78::func_800F1368() {
    if (!instanced) {
        return items;
    }
    return obj->items;
}

void Unk_800F1B78::func_800F1390(Vec3f* out) {
    *out = pos;
}

void Unk_800F1B78::func_800F13B0(Vec3f* v) {
    pos = *v;
    if (instanced) {
        obj->offset = *v;
    }
}

void Unk_800F1B78::func_800F13F8(Vec3f* v) {
    dir = *v;
    if (instanced) {
        obj->dir = *v;
    }
}

void Unk_800F1B78::func_800F1440(Vec3f* v) {
    up = *v;
    if (instanced) {
        obj->up = *v;
    }
}

void Unk_800F1B78::func_800F1488(Vec3f* dir, Vec3f* up) {
    *dir = this->dir;
    *up = this->up;
}

void Unk_800F1B78::func_800F14C0(Vec3f* dir, Vec3f* up) {
    this->dir = *dir;
    this->up = *up;
    if (instanced) {
        obj->dir = *dir;
        obj->up = *up;
    }
}

u32 Unk_800F1B78::func_800F153C() {
    return flags & GAMEOBJ_2000;
}

void Unk_800F1B78::func_800F1548(s32 on) {
    if (on) {
        flags |= GAMEOBJ_2000;
    } else {
        flags &= ~GAMEOBJ_2000;
    }
    if (instanced) {
        obj->func_800FA910(on);
    }
}

u32 Unk_800F1B78::func_800F15A4() {
    return flags & GAMEOBJ_COIN_DROPPED;
}

void Unk_800F1B78::func_800F15B0(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN_DROPPED;
    } else {
        flags &= ~GAMEOBJ_COIN_DROPPED;
    }
}

u32 Unk_800F1B78::func_800F15D8() {
    return flags & GAMEOBJ_COIN;
}

void Unk_800F1B78::func_800F15E4(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN;
    } else {
        flags &= ~GAMEOBJ_COIN;
    }
    if (instanced) {
        obj->func_800FA980(on);
    }
}

// The counts are the object's when it was made from this record.
u8 Unk_800F1B78::func_800F1640() {
    if (instanced) {
        if (!obj->func_800FAA1C()) {
            return 0;
        }
        return obj->func_800F9EB4();
    }
    return numValues;
}

void Unk_800F1B78::func_800F1694(u8 count) {
    numValues = count;
    if (values != NULL) {
        delete[] values;
        values = NULL;
    }
    if (count != 0) {
        values = new s32[count];
    }
}

u8 Unk_800F1B78::func_800F16F0() {
    if (instanced) {
        if (!obj->func_800FAA1C()) {
            return 0;
        }
        return obj->func_800F9EC0();
    }
    return numBlobs;
}

void Unk_800F1B78::func_800F1744(u8 count) {
    numBlobs = count;
    if (blobs != NULL) {
        delete[] blobs;
        blobs = NULL;
    }
    if (count != 0) {
        blobs = new Unk_800F097C[count];
    }
}

u8 Unk_800F1B78::func_800F182C() {
    if (instanced) {
        if (!obj->func_800FAA1C()) {
            return 0;
        }
        return obj->func_800F9ECC();
    }
    return numSpheres;
}

void Unk_800F1B78::func_800F1880(u8 count) {
    numSpheres = count;
    if (spheres != NULL) {
        delete[] spheres;
        spheres = NULL;
    }
    if (count != 0) {
        spheres = new Unk_80113994[count];
    }
}

u8 Unk_800F1B78::func_800F1968() {
    if (instanced) {
        if (!obj->func_800FAA1C()) {
            return 0;
        }
        return obj->func_800F9ED8();
    }
    return numItems;
}

void Unk_800F1B78::func_800F19BC(u8 count) {
    numItems = count;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (count != 0) {
        items = new Unk_80113180[count];
    }
}

void Unk_800F1B78::func_800F1AA4(const char* s) {
    func_8000D2FC(unk4E, s);
}

void Unk_800F1B78::func_800F1AC0(u8 v) {
    unk9 = v;
}

// Sets the variant once.
void Unk_800F1B78::func_800F1AC8(u8 v) {
    if (!(flags & 0x4000)) {
        variant = v;
        flags |= 0x4000;
    }
}

void Unk_800F1B78::func_800F1AF0(const char* s) {
    strcpy(name, s);
}

void Unk_800F1B78::func_800F1B0C(s32 i, s8 v) {
    values[i] = v;
}

s32 Unk_800F1B78::func_800F1B28(s32 i) {
    return values[i];
}

s32 Unk_800F1B78::func_800F1B40() {
    return *(s32*)((u8*)desc + 0x64) == 2;
}

Unk_800F1B78::~Unk_800F1B78() {
}

Unk_800F1B78::Unk_800F1B78() {
    unk9 = 0xFF;
    unk48 = 0x777;
    obj = NULL;
    desc = NULL;
    variant = 0;
    unkA = 0;
    unkC = 0;
    unkE = 0;
    unk44 = 0;
    unk4A = 0;
    unk4B = 0;
    unk4C = 0;
    unk4D = 0;
    flags = 0;
    numItems = 0;
    numSpheres = 0;
    numBlobs = 0;
    numValues = 0;
    items = NULL;
    spheres = NULL;
    blobs = NULL;
    values = NULL;
    unk70[0] = -1;
    unk70[1] = -1;
    unk70[2] = -1;
    unk70[3] = -1;
    type = 0;
    props = NULL;
    propsSize = 0;
    instanced = 0;
    name[0] = '\0';
    unk4E[0] = '\0';
    unk40 = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
}
