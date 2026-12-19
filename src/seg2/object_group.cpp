#include "common.h"
#include "types/scripted_object.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "types/group_def.h"
#include "types/object_group.h"
#include "types/object_group_iter.h"
#include "types/region.h"
#include "types/dispatch_message.h"
#include "src/seg2/object_group.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"

ObjectGroup::ObjectGroup() {
    descs = NULL;
    objects = NULL;
    numDescs = 0;
    numObjects = 0;
}

ObjectGroup::~ObjectGroup() {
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

// Frees the group's arrays.
void ObjectGroup::release() {
    if (descs != NULL) {
        delete[] descs;
    }
    numDescs = 0;
    if (objects != NULL) {
        delete[] objects;
    }
    numObjects = 0;
}

// Frees the `count` groups ObjectGroup_BuildAll made.
void ObjectGroup_FreeAll(ObjectGroup* groups, u32 count) {
    u32 i;

    if (groups != NULL) {
        for (i = 0; i < count; i++) {
            groups[i].release();
        }
        delete[] groups;
    }
}

ObjectGroupIter::ObjectGroupIter() {
}

ObjectGroupIter::~ObjectGroupIter() {
}

// Starts walking `g`: its objects, then the instances of its descriptions from the first one
// that has any; `total` counts them all.
void ObjectGroupIter::start(ObjectGroup* g) {
    ObjectDescDb* db = gObjectDescDb;
    u32 i;

    group = g;
    objectIndex = 0;
    base = 0;
    total = g->numObjects;
    cur = NULL;
    descIndex = 0;
    while (descIndex < group->numDescs) {
        ObjectDesc* desc = db->getAt(group->descs[descIndex]);
        count = desc->count;
        if (count != 0) {
            cur = desc->head;
            break;
        }
        descIndex++;
    }
    for (i = descIndex; i < group->numDescs; i++) {
        ObjectDesc* desc = db->getAt(group->descs[i]);
        total += desc->count;
    }
}

// Builds the object groups the named data blocks `blobs` describe: a block with no data names a
// description (all its instances), one with data lists instance numbers of the description it
// names; `index` is the group. `*outCount` gets the number of groups.
ObjectGroup* ObjectGroup_BuildAll(GroupDef* blobs, u32 count, u32* outCount) {
    ObjectDescDb* db = gObjectDescDb;
    ObjectGroup* groups = NULL;
    u32 i;
    u32 j;

    if (count == 0) {
        *outCount = 0;
        return groups;
    }
    u32 maxGroup = 0;
    for (i = 0; i < count; i++) {
        if (maxGroup < blobs[i].index) {
            maxGroup = blobs[i].index;
        }
    }
    *outCount = maxGroup + 1;
    groups = new ObjectGroup[maxGroup + 1];
    for (i = 0; i < count; i++) {
        u32 size = blobs[i].size;
        u8 g = blobs[i].index;
        if (size == 0) {
            groups[g].numDescs++;
        } else {
            groups[g].numObjects += size;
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
    for (i = 0; i < count; i++) {
        u8 g = blobs[i].index;
        if (blobs[i].size == 0) {
            if (db->contains(blobs[i].name)) {
                groups[g].descs[groups[g].numDescs++] = db->indexOf(blobs[i].name);
            }
        } else {
            for (j = 0; j < blobs[i].size; j++) {
                GameObject* o = db->findObject(blobs[i].name, blobs[i].data[j]);
                groups[g].objects[groups[g].numObjects++] = o;
            }
        }
    }
    return groups;
}

// Whether an object of the group (not removed from the world) stands inside `sphere`.
s32 ObjectGroup::anyInSphere(Region* sphere) {
    ObjectGroupIter it;
    GameObject* obj;

    if (sphere == NULL) {
        return 0;
    }
    it.start(this);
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

    it.start(this);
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

    it.start(this);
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
    index = obj->desc->index;
    for (; i < numDescs; i++) {
        s32 d = descs[i];
        if (d == index) {
            return 1;
        }
    }
    return 0;
}

// How many instances a description has.
static inline u32 instanceCount(ObjectDesc* desc) {
    return desc->count;
}

// The place after the last instance of the current description.
static inline u32 walked(ObjectGroupIter* it) {
    return it->base + it->count;
}

// The group's object number `index`.
GameObject* ObjectGroupIter::getAt(u32 index) {
    if (index < group->numObjects) {
        return group->objects[index];
    }
    if (cur == NULL) {
        return NULL;
    }
    ObjectDescDb* db = gObjectDescDb;
    ObjectDesc* desc = db->getAt(group->descs[descIndex]);
    while (walked(this) < index) {
        descIndex++;
        base += count;
        desc = db->getAt(group->descs[descIndex]);
        count = instanceCount(desc);
    }
    index -= base;
    cur = desc->head;
    for (u32 i = 0; i < index; i++) {
        cur = cur->GameObject_GetNext();
    }
    return cur;
}

// The next object still in the world.
GameObject* ObjectGroupIter::nextInWorld() {
    GameObject* obj;

    do {
        obj = next();
    } while (obj != NULL && obj->isRemoved());
    return obj;
}

// The next object of the group, NULL after the last.
GameObject* ObjectGroupIter::next() {
    if (objectIndex < group->numObjects) {
        ObjectGroup* g = group;
        u32 i = objectIndex;
        objectIndex++;
        return g->objects[i];
    }
    if (cur == NULL) {
        return NULL;
    }
    GameObject* obj = cur;
    objectIndex++;
    if (objectIndex < base + count) {
        cur = cur->GameObject_GetNext();
    } else {
        base += count;
        descIndex++;
        if (descIndex >= group->numDescs) {
            cur = NULL;
            return obj;
        }
        ObjectDescDb* db = gObjectDescDb;
        ObjectDesc* desc = db->getAt(group->descs[descIndex]);
        count = desc->count;
        while (1) {
            if (count != 0) {
                break;
            }
            descIndex++;
            if (descIndex >= group->numDescs) {
                cur = NULL;
                return obj;
            }
            desc = db->getAt(group->descs[descIndex]);
            count = desc->count;
        }
        cur = desc->head;
    }
    return obj;
}

GroupDef::GroupDef() {
    name[0] = '\0';
    size = 0;
    data = NULL;
    index = 0;
}

GroupDef::~GroupDef() {
}

void GroupDef::freeData() {
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}

void GroupDef::copyNumber(GroupDef* src) {
    this->index = src->index;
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

void GroupDef::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}

void GroupDef::alloc(u32 size) {
    this->size = size;
    data = new u8[size];
}
