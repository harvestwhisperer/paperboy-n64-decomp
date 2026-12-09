#include "common.h"
#include "types/scripted_object.h"
#include "types/object_desc_db.h"
#include "types/object_record.h"
#include "types/group_def.h"
#include "types/object_group.h"
#include "types/object_group_iter.h"
#include "types/game_object.h"
#include "types/path.h"
#include "types/region.h"
#include "types/dispatch_message.h"
#include "types/unk_800F1B78_props.h"
#include "src/seg2/object_record.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"

// The properties blocks' constructors: defined here, the one user, so that only this TU
// emits their "NULL".
inline ObjectRecord_Props::ObjectRecord_Props() {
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

inline ObjectRecord_Props5::ObjectRecord_Props5() {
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

inline ObjectRecord_Props3::ObjectRecord_Props3() {
    rowSpacing = 0;
    rowsShown = 0;
}

inline ObjectRecord_Props4::ObjectRecord_Props4() {
    unkA0 = -1;
    unk64 = 0;
    unk68 = 0;
    unkA4 = 0;
    unkA8 = 0;
    unkAC = 0;
    mapEye.x = 0;
    mapEye.y = 0;
    mapEye.z = 0;
    unk88.x = 0;
    unk88.y = 0;
    unk88.z = 0;
    unk94.x = 0;
    unk94.y = 0;
    unk94.z = 0;
}

inline ObjectRecord_Props2::ObjectRecord_Props2() {
    count = 0;
    index = 0;
    for (s32 i = 0; i < 5; i++) {
        strcpy(options[i], "NULL");
    }
}

inline ObjectRecord_Props6::ObjectRecord_Props6() {
    lineCount = 0;
    for (u32 i = 0; i < 0x8C; i++) {
        entries[i].unk0 = 0;
    }
}

inline ObjectRecord_Props7::ObjectRecord_Props7() {
    color2[0] = 0xFF;
    color2[1] = 0xFF;
    color2[2] = 0xFF;
    color2[3] = 0xFF;
}

// Fields of the object descriptions (ObjectDesc) the groups read; reported, not in its
// header yet.
static inline u8 descInstanceCount(ObjectDesc* desc) {
    return *((u8*)desc + 0x95);
}

static inline GameObject* descFirstInstance(ObjectDesc* desc) {
    return *(GameObject**)((u8*)desc + 0xA8);
}

static inline s32 descIndex(ObjectDesc* desc) {
    return *(s32*)((u8*)desc + 0xB4);
}

// Builds the object groups the named data blocks `blobs` describe: a block with no data names a
// description (all its instances), one with data lists instance numbers of the description it
// names; unk10 is the group. `*outCount` gets the number of groups.
#ifdef NON_MATCHING
ObjectGroup* ObjectGroup_BuildAll(GroupDef* blobs, u32 count, u32* outCount) {  // differs: draft
    ObjectDescDb* db = gObjectDescDb;
    ObjectGroup* groups = NULL;
    u32 maxGroup;
    u32 i;
    u32 j;

    if (count == 0) {
        *outCount = 0;
        return groups;
    }
    maxGroup = 0;
    for (i = 0; i < count; i++) {
        if (maxGroup < blobs[i].index) {
            maxGroup = blobs[i].index;
        }
    }
    *outCount = maxGroup + 1;
    groups = new ObjectGroup[maxGroup + 1];
    for (i = 0; i < count; i++) {
        ObjectGroup* g = &groups[blobs[i].index];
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
            groups[i].objects = new GameObject*[groups[i].numObjects];
            groups[i].numObjects = 0;
        }
    }
    for (i = 0; i < count; i++, blobs++) {
        u8 g = blobs->index;
        if (blobs->size == 0) {
            if (db->contains(blobs->name)) {
                groups[g].descs[groups[g].numDescs++] = db->indexOf(blobs->name);
            }
        } else {
            for (j = 0; j < blobs->size; j++) {
                groups[g].objects[groups[g].numObjects++] = db->findObject(blobs->name, blobs->data[j]);
            }
        }
    }
    return groups;
}
#else
INCLUDE_ASM("src/seg2/object_record", ObjectGroup_BuildAll);
#endif

inline ObjectGroupIter::ObjectGroupIter() {
}

inline ObjectGroupIter::~ObjectGroupIter() {
}

// Starts walking `g`: its objects, then the instances of its descriptions from the first one
// that has any; `total` counts them all.
static inline void iterStart(ObjectGroupIter* it, ObjectGroup* g) {
    ObjectDescDb* db = gObjectDescDb;
    u32 i;

    it->group = g;
    it->objectIndex = 0;
    it->base = 0;
    it->total = g->numObjects;
    it->cur = NULL;
    it->descIndex = 0;
    while (it->descIndex < it->group->numDescs) {
        ObjectDesc* desc = db->getAt(it->group->descs[it->descIndex]);
        it->count = descInstanceCount(desc);
        if (it->count != 0) {
            it->cur = descFirstInstance(desc);
            break;
        }
        it->descIndex++;
    }
    for (i = it->descIndex; i < it->group->numDescs; i++) {
        it->total += descInstanceCount(db->getAt(it->group->descs[i]));
    }
}

// Whether an object of the group (not removed from the world) stands inside `sphere`.
s32 ObjectGroup::anyInSphere(Region* sphere) {
    ObjectGroupIter it;
    GameObject* obj;

    if (sphere == NULL) {
        return 0;
    }
    iterStart(&it, this);
    if (it.total == 0) {
        return 0;
    }
    while ((obj = it.nextInWorld()) != NULL) {
        Vec3f pos = obj->pos;
        if (sphere->contains(&pos)) {
            return 1;
        }
    }
    return 0;
}

// Calls handleEvent (scripted_object) with `arg` on the group's objects made from records (those
// of `parent` only, when given).
void ObjectGroup::runScriptKey(s32 arg, GameObject* parent) {
    ObjectGroupIter it;
    GameObject* obj;

    iterStart(&it, this);
    if (it.total == 0) {
        return;
    }
    while ((obj = it.nextInWorld()) != NULL) {
        if (parent != NULL && parent != obj->parent) {
            continue;
        }
        if (obj->isInstanced()) {
            ((ScriptedObject*)obj)->handleEvent(arg);
        }
    }
}

// Sends `msg` to the group's objects made from records (those of `parent` only, when given).
void ObjectGroup::sendMessage(DispatchMessage msg, GameObject* parent) {
    ObjectGroupIter it;
    GameObject* obj;

    iterStart(&it, this);
    if (it.total == 0) {
        return;
    }
    while ((obj = it.nextInWorld()) != NULL) {
        if (parent != NULL && parent != obj->parent) {
            continue;
        }
        if (obj->isInstanced()) {
            obj->onMessage(msg);
        }
    }
}

// The group's object number `index`.
#ifdef NON_MATCHING
GameObject* ObjectGroupIter::getAt(u32 index) {  // differs: draft: the description walk is shaped differently
    ObjectDescDb* db;
    ObjectDesc* desc;
    u32 i;

    if (index < group->numObjects) {
        return group->objects[index];
    }
    if (cur == NULL) {
        return NULL;
    }
    db = gObjectDescDb;
    desc = db->getAt(group->descs[descIndex]);
    while (base + count < index) {
        base += count;
        descIndex++;
        desc = db->getAt(group->descs[descIndex]);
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
INCLUDE_ASM("src/seg2/object_record", getAt__15ObjectGroupIterUl);
#endif

// The next object of the group, NULL after the last.
#ifdef NON_MATCHING
GameObject* ObjectGroupIter::next() {  // differs: first branch and the description search laid out differently; count is reloaded in the ROM
    GameObject* obj;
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
            ObjectDescDb* db = gObjectDescDb;
            ObjectDesc* desc;

            while (1) {
                desc = db->getAt(group->descs[descIndex]);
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
INCLUDE_ASM("src/seg2/object_record", next__15ObjectGroupIter);
#endif

void GroupDef::alloc(u32 size) {
    this->size = size;
    data = new u8[size];
}

void GroupDef::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}

// Copies `src` (its own copy of the data).
void GroupDef::copyFrom(GroupDef* src) {
    this->index = src->index;
    setName(src->name);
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

void GroupDef::copyNumber(GroupDef* src) {
    this->index = src->index;
}

void GroupDef::freeData() {
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

GroupDef::~GroupDef() {
}

GroupDef::GroupDef() {
    name[0] = '\0';
    size = 0;
    data = NULL;
    this->index = 0;
}

// The next object still in the world.
GameObject* ObjectGroupIter::nextInWorld() {
    GameObject* obj;

    do {
        obj = next();
    } while (obj != NULL && obj->isRemoved());
    return obj;
}

// Whether `obj` is in the group (named, or an instance of one of its descriptions).
s32 ObjectGroup::contains(GameObject* obj) {
    u32 i;
    s32 index;

    if (obj == NULL) {
        return 0;
    }
    i = 0;
    for (; i < numObjects; i++) {
        GameObject* o = objects[i];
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

void ObjectGroupIter::start(ObjectGroup* group) {
    iterStart(this, group);
}

#ifdef NON_MATCHING
// The iterator's destructor and constructor, out of line (both empty; defined inline above,
// before their users here, and called by other TUs).
// differs: -O2 inlines them into this TU's users and emits them, deferred, at the end of .text
// only if needed; the ROM has them here and inlined too, as -O3 would lay it out
#else
INCLUDE_ASM("src/seg2/object_record", _._15ObjectGroupIter);

INCLUDE_ASM("src/seg2/object_record", __15ObjectGroupIter);
#endif

// The group's arrays go (release, inlined here).
static inline void groupRelease(ObjectGroup* g) {
    if (g->descs != NULL) {
        delete[] g->descs;
    }
    g->numDescs = 0;
    if (g->objects != NULL) {
        delete[] g->objects;
    }
    g->numObjects = 0;
}

// Frees the `count` groups ObjectGroup_BuildAll made.
void ObjectGroup_FreeAll(ObjectGroup* groups, u32 count) {
    u32 i;

    if (groups != NULL) {
        for (i = 0; i < count; i++) {
            groupRelease(&groups[i]);
        }
        delete[] groups;
    }
}

void ObjectGroup::release() {
    groupRelease(this);
}

void ObjectGroup::setup(u32 numObjects, u32 numDescs) {
    this->numDescs = numDescs;
    this->numObjects = numObjects;
    if (this->numDescs != 0) {
        descs = new s32[this->numDescs];
    }
    if (this->numObjects != 0) {
        objects = new GameObject*[this->numObjects];
    }
}

#ifdef NON_MATCHING
// The group's destructor and constructor (in-class, types/object_group.h), out of line.
// differs: -O2 inlines them into this TU's users and emits no copy; the ROM has them here and
// inlined too, as -O3 would lay it out
#else
INCLUDE_ASM("src/seg2/object_record", _._11ObjectGroup);

INCLUDE_ASM("src/seg2/object_record", __11ObjectGroup);
#endif

// Frees what the record holds.
void ObjectRecord::freeArrays() {
    u32 i;

    if (props != NULL) {
        delete props;
    }
    if (items != NULL) {
        delete[] items;
    }
    if (spheres != NULL) {
        for (i = 0; i < numSpheres; i++) {
            spheres[i].release();
        }
        if (spheres != NULL) {
            delete[] spheres;
        }
    }
    for (i = 0; i < numBlobs; i++) {
        blobs[i].freeData();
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
void ObjectRecord::makeProps(s32 type) {  // differs: draft: the properties constructors' stores scheduled differently (0x410 vs 0x434)
    this->type = type;
    if (props != NULL) {
        delete props;
    }
    switch (type) {
        case 1:
            props = new ObjectRecord_Props1;
            propsSize = sizeof(ObjectRecord_Props1);
            break;
        case 2:
            props = new ObjectRecord_Props2;
            propsSize = sizeof(ObjectRecord_Props2);
            break;
        case 3:
            props = new ObjectRecord_Props3;
            propsSize = sizeof(ObjectRecord_Props3);
            break;
        case 4:
            props = new ObjectRecord_Props4;
            propsSize = sizeof(ObjectRecord_Props4);
            break;
        case 5:
            props = new ObjectRecord_Props5;
            propsSize = sizeof(ObjectRecord_Props5);
            break;
        case 6:
            props = new ObjectRecord_Props6;
            propsSize = sizeof(ObjectRecord_Props6);
            break;
        case 7:
            props = new ObjectRecord_Props7;
            propsSize = sizeof(ObjectRecord_Props7);
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/object_record", makeProps__12ObjectRecordl);
#endif

// The arrays and the place are the object's once it exists.
s32* ObjectRecord::getValues() {
    if (!instanced) {
        return values;
    }
    return obj->values;
}

GroupDef* ObjectRecord::getGroupDefs() {
    if (!instanced) {
        return blobs;
    }
    return obj->blobs;
}

Region* ObjectRecord::getSpheres() {
    if (!instanced) {
        return spheres;
    }
    return obj->spheres;
}

Path* ObjectRecord::getItems() {
    if (!instanced) {
        return items;
    }
    return obj->items;
}

void ObjectRecord::getPos(Vec3f* out) {
    *out = pos;
}

void ObjectRecord::setPos(Vec3f* v) {
    pos = *v;
    if (instanced) {
        obj->offset = *v;
    }
}

void ObjectRecord::setDir(Vec3f* v) {
    dir = *v;
    if (instanced) {
        obj->dir = *v;
    }
}

void ObjectRecord::setUp(Vec3f* v) {
    up = *v;
    if (instanced) {
        obj->up = *v;
    }
}

void ObjectRecord::getOrientation(Vec3f* dir, Vec3f* up) {
    *dir = this->dir;
    *up = this->up;
}

void ObjectRecord::setOrientation(Vec3f* dir, Vec3f* up) {
    this->dir = *dir;
    this->up = *up;
    if (instanced) {
        obj->dir = *dir;
        obj->up = *up;
    }
}

u32 ObjectRecord::func_800F153C() {
    return flags & GAMEOBJ_2000;
}

void ObjectRecord::func_800F1548(s32 on) {
    if (on) {
        flags |= GAMEOBJ_2000;
    } else {
        flags &= ~GAMEOBJ_2000;
    }
    if (instanced) {
        obj->func_800FA910(on);
    }
}

u32 ObjectRecord::isCoinDropped() {
    return flags & GAMEOBJ_COIN_DROPPED;
}

void ObjectRecord::setCoinDropped(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN_DROPPED;
    } else {
        flags &= ~GAMEOBJ_COIN_DROPPED;
    }
}

u32 ObjectRecord::hasCoin() {
    return flags & GAMEOBJ_COIN;
}

void ObjectRecord::setCoin(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN;
    } else {
        flags &= ~GAMEOBJ_COIN;
    }
    if (instanced) {
        obj->setCoin(on);
    }
}

// The counts are the object's when it was made from this record.
u8 ObjectRecord::getValueCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getValueCount();
    }
    return numValues;
}

void ObjectRecord::allocValues(u8 count) {
    numValues = count;
    if (values != NULL) {
        delete[] values;
        values = NULL;
    }
    if (count != 0) {
        values = new s32[count];
    }
}

u8 ObjectRecord::getGroupDefCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getGroupDefCount();
    }
    return numBlobs;
}

void ObjectRecord::allocGroupDefs(u8 count) {
    numBlobs = count;
    if (blobs != NULL) {
        delete[] blobs;
        blobs = NULL;
    }
    if (count != 0) {
        blobs = new GroupDef[count];
    }
}

u8 ObjectRecord::getSphereCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getRegionCount();
    }
    return numSpheres;
}

void ObjectRecord::allocSpheres(u8 count) {
    numSpheres = count;
    if (spheres != NULL) {
        delete[] spheres;
        spheres = NULL;
    }
    if (count != 0) {
        spheres = new Region[count];
    }
}

u8 ObjectRecord::getItemCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getPathCount();
    }
    return numItems;
}

void ObjectRecord::allocItems(u8 count) {
    numItems = count;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (count != 0) {
        items = new Path[count];
    }
}

void ObjectRecord::func_800F1AA4(const char* s) {
    Name8_ToBaseName(script, s);
}

void ObjectRecord::func_800F1AC0(u8 v) {
    id = v;
}

// Sets the variant once.
void ObjectRecord::setVariantOnce(u8 v) {
    if (!(flags & 0x4000)) {
        variant = v;
        flags |= 0x4000;
    }
}

void ObjectRecord::setName(const char* s) {
    strcpy(name, s);
}

void ObjectRecord::setValue(s32 i, s8 v) {
    values[i] = v;
}

s32 ObjectRecord::getValue(s32 i) {
    return values[i];
}

s32 ObjectRecord::func_800F1B40() {
    return *(s32*)((u8*)desc + 0x64) == 2;
}

ObjectRecord::~ObjectRecord() {
}

ObjectRecord::ObjectRecord() {
    id = 0xFF;
    useFlags = 0x777;
    obj = NULL;
    desc = NULL;
    variant = 0;
    unkA = 0;
    unkC = 0;
    unkE = 0;
    unk44 = 0;
    useSubscribers = 0;
    unk4B = 0;
    poseAnim = 0;
    poseTime = 0;
    flags = 0;
    numItems = 0;
    numSpheres = 0;
    numBlobs = 0;
    numValues = 0;
    items = NULL;
    spheres = NULL;
    blobs = NULL;
    values = NULL;
    masks[0] = -1;
    masks[1] = -1;
    masks[2] = -1;
    masks[3] = -1;
    type = 0;
    props = NULL;
    propsSize = 0;
    instanced = 0;
    name[0] = '\0';
    script[0] = '\0';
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
