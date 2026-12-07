#include "common.h"
#include "types/game_object.h"
#include "types/scripted_object.h"
#include "types/object_desc_db.h"
#include "types/world_object.h"
#include "types/effect.h"
#include "types/world_object_factory.h"
#include "types/track_obj.h"
#include "types/path.h"
#include "types/region.h"
#include "types/group_def.h"
#include "types/object_record.h"
#include "types/unk_800F1B78_props.h"
#include "types/object_record_list.h"
#include "types/effect_record.h"
#include "types/collision_manager.h"
#include "types/level_table.h"
#include "types/game_object_manager.h"
#include "types/n64_model.h"
#include "types/gol_skeleton_base.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "src/seg2/game_object.h"
#include "src/seg2/effect_master.h"
#include "src/seg2/world_object_factory.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_state.h"
#include "src/seg2/player.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/collision_manager.h"
#include "src/main/name_utils.h"
#include "src/main/operator_new.h"

// Releases everything the object holds: effects, children, world object, arrays, sounds.
void GameObject::release() {
    WorldObjectFactory* factory;

    while (effects != NULL) {
        Effect* next = effects->next;
        gEffectMaster->destroy(effects);
        effects = next;
    }
    factory = gWorldObjectFactory;
    if (children != NULL) {
        delete[] children;
        children = NULL;
    }
    if (obj != NULL) {
        obj->release();
        factory->destroy(obj);
        obj = NULL;
    }
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (spheres != NULL) {
        for (u32 i = 0; i < numSpheres; i++) {
            spheres[i].release();
        }
        delete[] spheres;
        spheres = NULL;
    }
    if (blobs != NULL) {
        for (u32 i = 0; i < numBlobs; i++) {
            blobs[i].freeData();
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
    closeSounds();
}

// Whether this object touches `other`: never its parent or child or a sibling; through their
// world objects when they have them (with the depth test unless either is GAMEOBJ_NO_Z and
// collides in 2D), else as plain world entities.
#ifdef NON_MATCHING
s32 GameObject::testCollision(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point) {  // differs: the parents are compared through a0/a1 copies in the ROM; branch layout
    s32 useZ;
    s32 flat;
    GameObject* myParent = parent;
    GameObject* otherParent = other->parent;

    if (myParent != NULL || otherParent != NULL) {
        if (other == myParent || this == otherParent || myParent == otherParent) {
            return 0;
        }
    }
    useZ = 1;
    flat = 0;
    if (!func_800F9838()) {
        flat = !other->isOnGround();
    }
    if (flat) {
        useZ = 0;
    }
    flat = 0;
    if (!other->func_800F9838()) {
        flat = !isOnGround();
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
            return obj->collide(other->obj, depth, normal, point, useZ);
        }
        return obj->collideSphere(other, depth, normal, point);
    }
    if (other->obj != NULL) {
        return other->obj->collideSphere(this, depth, normal, point);
    }
    *depth = 0.0f;
    normal->x = 0.0f;
    normal->y = 0.0f;
    normal->z = 0.0f;
    return overlaps(other);
}
#else
INCLUDE_ASM("src/seg2/game_object", testCollision__10GameObjectP10GameObjectPfP5Vec3fT3);
#endif

// Places this child where its offset and orientation put it in the parent's frame.
void GameObject::followParent(GameObject* parent) {
    Vec3f pos;
    Vec3f up;
    Vec3f dir;

    parent->obj->obj->entity->localToWorldDir(&this->dir, &dir);
    parent->obj->obj->entity->localToWorldDir(&this->up, &up);
    parent->obj->obj->entity->localToWorld(&offset, &pos);
    turnTo(&dir, &up);
    moveTo(&pos, 0);
}

#ifdef NON_MATCHING
// Makes the object `name` of the object list and attaches it to this one: placed at `local`
// (in this object's frame), turned like this object, with this object's vfunc33 vector plus
// its forward/side/up axes scaled by `axes`.
void GameObject::shoot(Vec3f* axes, Vec3f* local, const char* name) {  // differs: draft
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
    ScriptedObject* child;

    Name8_Copy(buf, name);
    child = gGameObjectManager->makeObject(gObjectRecordList->add(gObjectDescDb->find(buf)), 1);
    if (child->flags & GAMEOBJ_INSTANCED) {
        child->makeGroups();
        child->startObject();
    }
    getOrientation(&fwd, &up);
    pos = this->pos;
    getMotion(&vec, &f);
    side.x = fwd.y * up.z - fwd.z * up.y;
    side.y = fwd.z * up.x - fwd.x * up.z;
    side.z = fwd.x * up.y - fwd.y * up.x;
    localToWorldDir(local, &moved);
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
    child->turnTo(&fwd, &up);
    child->moveTo(&pos, 1);
    child->setMotion(&vec, f);
}
#else
INCLUDE_ASM("src/seg2/game_object", shoot__10GameObjectP5Vec3fT1PCc);
#endif

// Drops a coin ("GIcoin") 20 units above the object, once per level (the level's list of
// objects that gave theirs) and once per object.
void GameObject::dropCoin() {
    if (!hasCoin()) {
        return;
    }
    if (!isCoinDropped()) {
        s8 index = gLevelTable->findId((s32)this);
        if (!gGameSubContext->testLevelFlag(index)) {
            Vec3f dir;
            gGameSubContext->setLevelFlag(index);
            flags |= GAMEOBJ_COIN_DROPPED;
            memset(&dir, 0, sizeof(dir));
            Vec3f offset = { 0.0f, 20.0f, 0.0f };
            shoot(&offset, &dir, "GIcoin");
        }
    }
}

// The literals of vfunc22 and vfunc43, which the ROM has here, ahead of the functions'
// (word-aligned after "GIcoin").
__asm__(".pushsection .rodata\n    .align 2\n.popsection\n");
INCLUDE_RODATA("src/seg2/game_object", D_800B8B84);

INCLUDE_RODATA("src/seg2/game_object", D_800B8B88);

// Takes its description, place, flags, arrays and properties from a record of the object list.
void GameObject::initFromRecord(ObjectRecord* rec) {
    u32 i;

    unk64 = rec->unk9;
    unkCC = rec->unk48;
    unkCE = rec->unk4A;
    s32 type = rec->type;
    unk65 = type;
    u32 size = rec->propsSize;
    if (size != 0) {
        props = (ObjectRecord_Props*)new u8[size]; // the block of the record's type
        memcpy(props, rec->props, rec->propsSize);
    } else {
        props = NULL;
    }
    desc = rec->desc;
    rec->getPos(&offset);
    rec->getOrientation(&dir, &up);
    u32 recFlags = rec->flags;
    flags |= recFlags;
    numItems = rec->getItemCount();
    if (numItems != 0) {
        items = new Path[numItems];
        for (i = 0; i < numItems; i++) {
            items[i].copy(&rec->getItems()[i]);
        }
    }
    numSpheres = rec->getSphereCount();
    if (numSpheres != 0) {
        spheres = new Region[numSpheres];
        for (i = 0; i < numSpheres; i++) {
            spheres[i].copy(&rec->getSpheres()[i]);
            Region* sphere = (Region*)(i * sizeof(Region) + (u32)spheres);
            if (sphere->flags & 1) {
                sphere->attachTo(this);
            }
        }
    }
    numBlobs = rec->getGroupDefCount();
    if (numBlobs != 0) {
        blobs = new GroupDef[numBlobs];
        for (i = 0; i < numBlobs; i++) {
            blobs[i].copyFrom(&rec->getGroupDefs()[i]);
        }
    }
    numValues = rec->getValueCount();
    if (numValues != 0) {
        s32* v = new s32[numValues];
        values = v;
        memcpy(v, rec->getValues(), numValues * sizeof(s32));
    }
}

// Makes `count` new items, from the current heap (gSeg3HeapId) when one is set.
void GameObject::allocPaths(u8 count) {
    numItems = count;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
    if (count != 0) {
        items = NULL;
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            items = new Path[count];
            Heap_PopId();
        }
        if (items == NULL) {
            items = new Path[count];
        }
    }
}

// The sounds of a hit by `other`: its 0xD0/0xD1 for descriptions named "?a"/"?c", then this
// object's 0xDC.
static inline void playHitSounds(GameObject* self, GameObject* other) {
    if (other != NULL && other->func_800FA9E0() && self->desc->name[0] != '\0') {
        char c = self->desc->name[1];
        if (c != '\0') {
            if (c == 'a' || c == 'A') {
                other->playSound(0xD0);
            } else if (c == 'c' || c == 'C') {
                other->playSound(0xD1);
            }
            self->playSound(0xDC);
        }
    }
}

void GameObject::crash(GameObject* other) {
    if (hasSound(0xA2)) {
        playSound(0xA2);
    } else {
        playSound(0xA1);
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
void GameObject::showDebugBox(Vec3f pos, Vec3f extent, Vec3f dir, Vec3f up) {  // differs: draft: clamp loop and literal order differ
    Vec3f v;
    GdbVertexArray* verts;
    GameObject* box = gObjectNameTable->find("GBOX");
    GolModelBase* model = box->obj->obj->entity->anim[0];
    u16 count;
    f32 zero;
    u32 i;

    model->getVertexArray(&verts);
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
            verts->getPosition(i, &v);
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
            verts->setPosition(i, &v);
        }
        model->markDirtyAndBound(1, 0);
        box->moveTo(&pos, 1);
        box->turnTo(&dir, &up);
        box->obj->draw();
    }
}
#else
INCLUDE_ASM("src/seg2/game_object", showDebugBox__10GameObjectG5Vec3fN31);
#endif

#ifdef NON_MATCHING
// Shows the object's bounding boxes: its world object's box, or with a BBB file one box per
// skeleton node (the file's min/max pairs, moved by the node's matrix).
void GameObject::showDebugBoxes() {  // differs: draft
    TrackObj* o = obj->obj;
    Vec3f extent;
    Vec3f dir;
    Vec3f up;
    Vec3f center;
    Vec3f pos;
    f32 root[4][3];
    f32 node[4][3];
    GolModelEntity* e;
    GolSkeletonBase* skeleton;
    f32 scale;
    f32 inv;
    u32 i;

    if (o->bbb == NULL) {
        o->getPos(&pos);
        getOrientation(&dir, &up);
        obj->obj->getExtents(&extent);
        showDebugBox(pos, extent, dir, up);
        return;
    }
    e = o->entity;
    e->poseSkeleton(0);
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
    skeleton->poseAffine(&root[0][0]);
    scale = e->scale * e->anim[0]->unk40;
    for (i = 0; i < (u32)skeleton->count; i++) {
        Vec3f* box = (Vec3f*)((u8*)o->bbb + i * 0x18);
        f32 s;

        skeleton->getNodeMatrix(i, &node[0][0]);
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
        showDebugBox(pos, extent, dir, up);
    }
}
#else
INCLUDE_ASM("src/seg2/game_object", showDebugBoxes__10GameObject);
#endif

// Sets the debug sphere's size: its entity shows `scale` times its model.
static inline void setSphereScale(GameObject* sphere, f32 scale) {
    GolModelEntity* e = sphere->obj->obj->entity;
    e->halfExtent = -1.0f;
    e->scale = scale;
}

// Shows the debug sphere ("GSPH") around the object's world object.
void GameObject::showDebugSphere() {
    f32 radius = obj->obj->getRadius();
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    GameObject* sphere;
    Vec3f* p = &pos;

    obj->obj->getPos(p);
    getOrientation(&dir, &up);
    sphere = gObjectNameTable->find("GSPH");
    setSphereScale(sphere, radius * 0.1f);
    sphere->moveTo(p, 1);
    sphere->turnTo(&dir, &up);
    sphere->obj->draw();
}

// Scales the colours of the model's vertices by brightness/256 (blue +16), up to 255.
void GameObject::setBrightness(s32 brightness) {
    u8 color[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    GdbVertexArray* verts = NULL;
    N64Model* model;

    if (obj != NULL && obj->obj != NULL && (model = obj->obj->model) != NULL && model->unk44 == 0) {
        s32 count;
        s32 i;
        s16 r;
        s16 g;
        s16 b;

        model->getVertexArray(&verts);
        count = verts->unk0;
        for (i = 0; i < count; i++) {
            verts->getColor(i, color);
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
            verts->setColor(i, color);
        }
        model->markDirtyAndBound(1, 0);
    }
}

// Whether the description's name contains "BOSS".
s32 GameObject::isBoss() {
    char name[16];
    char* p;

    Name8_ToString(name, desc);
    for (p = name; *p != '\0'; p++) {
        *p += (u8)('A' - 'a');
    }
    return strstr(name, "BOSS") != NULL;
}

s32 GameObject::hasSound(s32 id) {
    return hasBankSound(id - 0xA1);
}

s32 GameObject::hasBankSound(s32 id) {
    SfxHandle* s = &sounds;

    if (s->bank == NULL) {
        return 0;
    }
    return s->hasSound(id);
}

void GameObject::setValue(s32 i, s32 v) {
    values[i] = v;
}

s32 GameObject::getValue(s32 i) {
    return values[i];
}

GroupDef* GameObject::getGroupDef(s32 i) {
    return &blobs[i];
}

Region* GameObject::getRegion(s32 i) {
    return &spheres[i];
}

Path* GameObject::getPath(s32 i) {
    return &items[i];
}

void GameObject::retire() {
    unkD0 = 1;
}

void GameObject::scaleParts(f32 speed) {
}

// Adds the description's points to the level's score, half as much again for kind 0x2E.
void GameObject::addScore(s32 kind) {
    s32 points = *(u16*)((u8*)desc + 0x9C);

    if (kind == 0x2E) {
        points += points >> 1;
    }
    gLevelTable->unk68 += points;
    gLevelTable->unk6C += points;
}

// Sets the vertex colours of the world object's model.
void GameObject::setVertexColors(ColorRGBA* colors, u32 count) {
    GdbVertexArray* verts = NULL;
    N64Model* model;

    if (obj != NULL && obj->obj != NULL && (model = obj->obj->model) != NULL) {
        u32 i;

        model->getVertexArray(&verts);
        for (i = 0; i < count; i++) {
            verts->setColor(i, (u8*)&colors[i]);
        }
        model->markDirtyAndBound(1, 0);
    }
}

INCLUDE_RODATA("src/seg2/game_object", _vt.10GameObject);

// Shows the debug sphere ("GSPH") of radius `radius` at `pos`.
void GameObject::showDebugSphereAt(Vec3f* pos, f32 radius) {
    Vec3f center;
    Vec3f dir;
    Vec3f up;
    GameObject* sphere;

    obj->obj->getPos(&center);
    getOrientation(&dir, &up);
    sphere = gObjectNameTable->find("GSPH");
    setSphereScale(sphere, radius * 0.1f);
    sphere->moveTo(pos, 1);
    sphere->turnTo(&dir, &up);
    sphere->obj->draw();
}

s32 GameObject::func_800F97B0() {
    return 0;
}

// The effect made from the Master.EDB record `name`.
Effect* GameObject::findEffect(const char* name) {
    Effect* effect = effects;

    while (effect != NULL) {
        s32 differs = Name8_ICompare(name, (const char*)&effect->record->unk14);
        if (differs == 0) {
            return effect;
        }
        effect = effect->next;
    }
    return NULL;
}

void GameObject::addEffect(Effect* effect) {
    effect->next = effects;
    effects = effect;
}

u32 GameObject::staysUpright() {
    return !((desc->flags >> 1) & 1);
}

u32 GameObject::func_800F9838() {
    return !((desc->flags >> 13) & 1);
}

u32 GameObject::followsGround() {
    return desc->flags & 1;
}

void GameObject::bump(GameObject* other) {
    playSound(0xA1);
    playHitSounds(this, other);
}

void GameObject::playClassSounds(GameObject* other) {
    playHitSounds(this, other);
}

void GameObject::stopLoops() {
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->stopLooping();
    }
}

void GameObject::stopSound() {
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->stop();
    }
}

void GameObject::setSoundVolume(s32 id, f32 volume) {
    setBankSoundVolume(id - 0xA1, volume);
}

void GameObject::setBankSoundVolume(s32 id, f32 volume) {
    if (canPlaySounds()) {
        SfxHandle* s = &sounds;

        if (s->bank != NULL) {
            s->setVolume(this, id, volume);
        }
    }
}

s32 GameObject::isSoundPlaying(s32 id) {
    return isBankSoundPlaying(id - 0xA1);
}

s32 GameObject::isBankSoundPlaying(s32 id) {
    if (canPlaySounds()) {
        SfxHandle* s = &sounds;

        if (s->bank == NULL) {
            return 0;
        }
        return s->isPlaying(this, id);
    }
    return 0;
}

void GameObject::playSound(s32 id) {
    playBankSound(id - 0xA1);
}

void GameObject::playBankSound(s32 id) {
    char name[8];

    Name8_Copy(name, D_800B8B88); // "SCRYU"
    Name8_ICompare((const char*)desc, name);
    SfxHandle* s = &sounds;
    if (s->bank != NULL) {
        s->play(this, id);
    }
}

void GameObject::closeSounds() {
    sounds.close();
}

// Opens the sound bank its description names (else the one named like the description).
#ifdef NON_MATCHING
void GameObject::openSounds() {  // differs: the second copy's arguments set in the other order (delay slots)
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->close();
    }
    char name[8] = "";
    if (desc != NULL) {
        Name8_ToBaseName(name, (u8*)desc + 0x10);
        if (name[0] == '\0') {
            Name8_ToBaseName(name, desc->name);
        }
    }
    sounds.open(name, &pos);
}
#else
INCLUDE_ASM("src/seg2/game_object", openSounds__10GameObject);
#endif

void GameObject::allocValues(u8 count) {
    numValues = count;
    if (values != NULL) {
        delete[] values;
        values = NULL;
    }
    if (count != 0) {
        values = new s32[count];
    }
}

void GameObject::allocGroupDefs(u8 count) {
    numBlobs = count;
    if (blobs != NULL) {
        delete[] blobs;
        blobs = NULL;
    }
    if (count != 0) {
        blobs = new GroupDef[count];
    }
}

void GameObject::allocRegions(u8 count) {
    numSpheres = count;
    if (spheres != NULL) {
        delete[] spheres;
        spheres = NULL;
    }
    if (count != 0) {
        spheres = new Region[count];
    }
}

u8 GameObject::getValueCount() {
    return numValues;
}

u8 GameObject::getGroupDefCount() {
    return numBlobs;
}

u8 GameObject::getRegionCount() {
    return numSpheres;
}

u8 GameObject::getPathCount() {
    return numItems;
}

void GameObject::func_800F9EE4() {
}

// A coin object already given in this level (or with the level's coins off) drops none.
#ifdef NON_MATCHING
void GameObject::checkCoin() {  // differs: given = FALSE scheduled one instruction early
    if (hasCoin() && gLevelTable != NULL) {
        s32 given;
        GameSubContext* sub;

        gLevelTable->addId((s32)this);
        LevelTable* levels = gLevelTable;
        given = FALSE;
        s8 index = levels->findId((s32)this);
        sub = gGameSubContext;
        if (sub->testLevelFlag(index)) {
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
INCLUDE_ASM("src/seg2/game_object", checkCoin__10GameObject);
#endif

void GameObject::startObject() {
    checkCoin();
    openSounds();
}

void GameObject::setScale(f32 scale) {
    setSphereScale(this, scale);
}

f32 GameObject::getScale() {
    GolModelEntity* e = obj->obj->entity;
    f32 scale = 1.0f;

    if (e != NULL) {
        scale = e->scale;
    }
    return scale;
}

s32 GameObject::getMass() {
    return *(s32*)((u8*)desc + 0x70);
}

void GameObject::setMotion(Vec3f* v, f32 f) {
}

void GameObject::getMotion(Vec3f* v, f32* f) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
    *f = 0.0f;
}

void GameObject::moveTo(Vec3f* pos, s32 arg) {
    u32 i;

    if (obj != NULL) {
        obj->obj->world->setPosition(pos);
    }
    this->pos = *pos;
    for (i = 0; i < numChildren; i++) {
        children[i]->followParent(this);
    }
    gCollisionManager->table.updateObject(this, arg);
}

void GameObject::turnTo(Vec3f* dir, Vec3f* up) {
    u32 i;

    obj->obj->world->setOrientation(dir, up);
    for (i = 0; i < numChildren; i++) {
        children[i]->followParent(this);
    }
}

void GameObject::getOrientation(Vec3f* dir, Vec3f* up) {
    GolOrientedEntity* world = (GolOrientedEntity*)obj->obj->world;
    dir->x = world->rotation.m[0][0];
    dir->y = world->rotation.m[0][1];
    dir->z = world->rotation.m[0][2];
    up->x = world->rotation.m[2][0];
    up->y = world->rotation.m[2][1];
    up->z = world->rotation.m[2][2];
}

f32 GameObject::getTop() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y + obj->obj->getRadius();
}

f32 GameObject::getBottom() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y - obj->obj->getRadius();
}

f32 GameObject::getRight() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x + obj->obj->getRadius();
}

f32 GameObject::getLeft() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x - obj->obj->getRadius();
}

f32 GameObject::getBoundRadius() {
    return obj->obj->getRadius();
}

void GameObject::getObjectCenter(Vec3f* out) {
    obj->obj->getPos(out);
}

s32 GameObject::collidesWith(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point) {
    if (isPassThrough() || other->isPassThrough()) {
        return 0;
    }
    return testCollision(other, depth, normal, point);
}

void GameObject::clearPassThrough() {
    if (isPassThrough() && *(s32*)((u8*)desc + 0x84) == 0) {
        gCollisionManager->table.insert(this);
        flags &= ~GAMEOBJ_LISTED;
    }
}

void GameObject::setPassThrough() {
    gCollisionManager->table.remove(this);
    flags |= GAMEOBJ_LISTED;
}

// appear, disappear and restore as the functions before them inline them.
static inline void activate(GameObject* self) {
    self->flags |= GAMEOBJ_ACTIVE;
}

static inline void deactivate(GameObject* self) {
    self->flags &= ~GAMEOBJ_ACTIVE;
}

// Puts the object back into the world.
static inline void putBack(GameObject* self) {
    self->flags &= ~GAMEOBJ_REMOVED;
    if (!self->GameObject_IsActive()) {
        ::activate(self);
    }
    if (self->isPassThrough()) {
        self->clearPassThrough();
    }
}

// Shows the object again (after vfunc39), back in the world if it was removed.
void GameObject::unhide() {
    flags &= ~GAMEOBJ_HIDDEN;
    if (isRemoved()) {
        putBack(this);
    }
}

void GameObject::hide() {
    flags |= GAMEOBJ_HIDDEN;
    remove();
}

void GameObject::restore() {
    putBack(this);
}

void GameObject::remove() {
    flags |= GAMEOBJ_REMOVED;
    ::deactivate(this);
    setPassThrough();
}

void GameObject::disappear() {
    ::deactivate(this);
}

void GameObject::appear() {
    ::activate(this);
}

s32 GameObject::render() {
    s32 r;

    if (!(flags & GAMEOBJ_ACTIVE)) {
        return 0;
    }
    r = obj->draw();
    if (effects != NULL) {
        effects->draw();
    }
    return r;
}

void GameObject::advance(s32 steps) {
    if (effects != NULL) {
        effects->update(steps);
    }
}

void GameObject::setChild(s32 i, GameObject* child) {
    children[i] = child;
}

void GameObject::allocChildren(u32 count) {
    numChildren = count;
    if (count != 0) {
        children = new GameObject*[count];
    } else {
        children = NULL;
    }
}

void GameObject::setWorldObject(WorldObject* obj) {
    this->obj = obj;
    if (obj != NULL) {
        setRadius(obj->obj->getRadius());
    }
}

GameObject::~GameObject() {
}

GameObject::GameObject() : obj(NULL), effects(NULL), props(NULL), desc(NULL), items(NULL), spheres(NULL), blobs(NULL), values(NULL), children(NULL), next(NULL), parent(NULL), numChildren(0), flags(GAMEOBJ_ACTIVE | GAMEOBJ_SOUND_4 | GAMEOBJ_LISTED) {
    unkC8 = 0xA0;
    unkD0 = 0;
}

// The in-class members of game_object.h (in reverse order of declaration: they come out after
// the vtable once game_object holds `#pragma implementation`; see research/decomp/seg2_tu_BFF50.md).
INCLUDE_ASM("src/seg2/game_object", getRecordId);

INCLUDE_ASM("src/seg2/game_object", clearOnGround);

INCLUDE_ASM("src/seg2/game_object", setOnGround);

INCLUDE_ASM("src/seg2/game_object", isOnGround);

INCLUDE_ASM("src/seg2/game_object", func_800FA7A8);

INCLUDE_ASM("src/seg2/game_object", func_800FA7BC);

INCLUDE_ASM("src/seg2/game_object", isFrozen);

INCLUDE_ASM("src/seg2/game_object", disableSounds);

INCLUDE_ASM("src/seg2/game_object", enableSounds);

INCLUDE_ASM("src/seg2/game_object", soundsEnabled);

INCLUDE_ASM("src/seg2/game_object", canPlaySounds);

INCLUDE_ASM("src/seg2/game_object", isRetired);

INCLUDE_ASM("src/seg2/game_object", isHidden);

INCLUDE_ASM("src/seg2/game_object", isRemoved);

INCLUDE_ASM("src/seg2/game_object", GameObject_IsActive);

INCLUDE_ASM("src/seg2/game_object", isPassThrough);

INCLUDE_ASM("src/seg2/game_object", func_800FA878);

INCLUDE_ASM("src/seg2/game_object", func_800FA880);

INCLUDE_ASM("src/seg2/game_object", copyPosition);

INCLUDE_ASM("src/seg2/game_object", getLink);

INCLUDE_ASM("src/seg2/game_object", getDesc);

INCLUDE_ASM("src/seg2/game_object", hasProps);

INCLUDE_ASM("src/seg2/game_object", getProps);

INCLUDE_ASM("src/seg2/game_object", getValues);

INCLUDE_ASM("src/seg2/game_object", getGroupDefs);

INCLUDE_ASM("src/seg2/game_object", getRegions);

INCLUDE_ASM("src/seg2/game_object", getPaths);

INCLUDE_ASM("src/seg2/game_object", func_800FA900);

INCLUDE_ASM("src/seg2/game_object", func_800FA910);

INCLUDE_ASM("src/seg2/game_object", isCoinDropped);

INCLUDE_ASM("src/seg2/game_object", setCoinDropped);

INCLUDE_ASM("src/seg2/game_object", hasCoin);

INCLUDE_ASM("src/seg2/game_object", setCoin);

INCLUDE_ASM("src/seg2/game_object", func_800FA9A8);

INCLUDE_ASM("src/seg2/game_object", func_800FA9BC);

INCLUDE_ASM("src/seg2/game_object", func_800FA9CC);

INCLUDE_ASM("src/seg2/game_object", func_800FA9E0);

INCLUDE_ASM("src/seg2/game_object", func_800FA9EC);

INCLUDE_ASM("src/seg2/game_object", func_800FA9FC);

INCLUDE_ASM("src/seg2/game_object", keepsSoundVolume);

INCLUDE_ASM("src/seg2/game_object", isInstanced);

INCLUDE_ASM("src/seg2/game_object", getWorldObject);

INCLUDE_ASM("src/seg2/game_object", GameObject_GetNext);

INCLUDE_ASM("src/seg2/game_object", GameObject_SetNext);

INCLUDE_ASM("src/seg2/game_object", setParent);

INCLUDE_ASM("src/seg2/game_object", getParent);

INCLUDE_ASM("src/seg2/game_object", func_800FAA60);

// The in-class virtuals' compiler names, for subclass vtables, until this TU emits them.
asm(".globl vfunc25__12Unk_800B8BC8\n.set vfunc25__12Unk_800B8BC8, func_800FAA60\n"
    ".globl vfunc36__12Unk_800B8BC8\n.set vfunc36__12Unk_800B8BC8, func_800FA880\n"
    ".globl vfunc37__12Unk_800B8BC8\n.set vfunc37__12Unk_800B8BC8, func_800FA878\n"
    ".globl vfunc41__12Unk_800B8BC8\n.set vfunc41__12Unk_800B8BC8, func_800FA7BC\n"
    ".globl vfunc42__12Unk_800B8BC8\n.set vfunc42__12Unk_800B8BC8, func_800FA7A8\n");
