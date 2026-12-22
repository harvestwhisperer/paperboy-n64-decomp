#include "common.h"
#include "types/object_record.h"
#include "types/group_def.h"
#include "types/game_object.h"
#include "types/path.h"
#include "types/region.h"
#include "types/track_obj.h"
#include "types/object_record_props.h"
#include "src/main/name_utils.h"
#include "ids/objects.h"

s32 gObjectAxisDepth = 0;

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
    mapScreenEye.x = 0;
    mapScreenEye.y = 0;
    mapScreenEye.z = 0;
    mapEye.x = 0;
    mapEye.y = 0;
    mapEye.z = 0;
    mapAngle = 0;
    mapOffset.x = 0;
    mapOffset.y = 0;
    miniMapOffset.x = 0;
    miniMapOffset.y = 0;
    miniMapOffset.z = 0;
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
    for (u32 i = 0; i < 140; i++) {
        lines[i][0] = 0;
    }
}

inline ObjectRecord_Props7::ObjectRecord_Props7() {
    clearColor.r = 0xFF;
    clearColor.g = 0xFF;
    clearColor.b = 0xFF;
    clearColor.a = 0xFF;
}

ObjectRecord::ObjectRecord()
    : obj(NULL), desc(NULL), variant(0), id(0xFF), unkA(0), unkC(0), unkE(0), unk44(0),
      useFlags(USE_ALWAYS), useSubscribers(0),
      unk4B(0), poseAnim(0), poseTime(0), flags(0), numItems(0), numSpheres(0), numBlobs(0), numValues(0), items(NULL),
      spheres(NULL), blobs(NULL), values(NULL) {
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
    scale = 1.0f;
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

ObjectRecord::~ObjectRecord() {
}

s32 ObjectRecord::isCommandItem() {
    return desc->objectClass == OBJCLASS_UI_COMMAND;
}

s32 ObjectRecord::getValue(s32 i) {
    return values[i];
}

void ObjectRecord::setValue(s32 i, s8 v) {
    values[i] = v;
}

void ObjectRecord::setName(const char* s) {
    strcpy(name, s);
}

// Sets the variant once.
void ObjectRecord::setVariantOnce(u8 v) {
    if (!(flags & GAMEOBJ_VARIANT_SET)) {
        variant = v;
        flags |= GAMEOBJ_VARIANT_SET;
    }
}

void ObjectRecord::setId(s32 v) {
    id = v;
}

void ObjectRecord::setScript(const char* s) {
    Name8_ToBaseName(script, s);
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

u8 ObjectRecord::getItemCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getPathCount();
    }
    return numItems;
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

u8 ObjectRecord::getSphereCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getRegionCount();
    }
    return numSpheres;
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

u8 ObjectRecord::getGroupDefCount() {
    if (instanced) {
        if (!obj->isInstanced()) {
            return 0;
        }
        return obj->getGroupDefCount();
    }
    return numBlobs;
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

u32 ObjectRecord::hasCoin() {
    return flags & GAMEOBJ_COIN;
}

void ObjectRecord::setCoinDropped(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN_DROPPED;
    } else {
        flags &= ~GAMEOBJ_COIN_DROPPED;
    }
}

u32 ObjectRecord::isCoinDropped() {
    return flags & GAMEOBJ_COIN_DROPPED;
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

u32 ObjectRecord::func_800F153C() {
    return flags & GAMEOBJ_2000;
}

void ObjectRecord::setOrientation(Vec3f* dir, Vec3f* up) {
    this->dir = *dir;
    this->up = *up;
    if (instanced) {
        obj->dir = *dir;
        obj->up = *up;
    }
}

void ObjectRecord::getOrientation(Vec3f* dir, Vec3f* up) {
    *dir = this->dir;
    *up = this->up;
}

void ObjectRecord::setUp(Vec3f* v) {
    up = *v;
    if (instanced) {
        obj->up = *v;
    }
}

void ObjectRecord::setDir(Vec3f* v) {
    dir = *v;
    if (instanced) {
        obj->dir = *v;
    }
}

void ObjectRecord::setPos(Vec3f* v) {
    pos = *v;
    if (instanced) {
        obj->offset = *v;
    }
}

void ObjectRecord::getPos(Vec3f* out) {
    *out = pos;
}

Path* ObjectRecord::getItems() {
    if (!instanced) {
        return items;
    }
    return obj->items;
}

Region* ObjectRecord::getSpheres() {
    if (!instanced) {
        return spheres;
    }
    return obj->spheres;
}

GroupDef* ObjectRecord::getGroupDefs() {
    if (!instanced) {
        return blobs;
    }
    return obj->blobs;
}

// The arrays and the place are the object's once it exists.
s32* ObjectRecord::getValues() {
    if (!instanced) {
        return values;
    }
    return obj->values;
}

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
void ObjectRecord::makeProps(s32 type) {
    this->type = type;
    if (props != NULL) {
        delete props;
    }
    switch (type) {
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
        case 1:
            props = new ObjectRecord_Props1;
            propsSize = sizeof(ObjectRecord_Props1);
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
