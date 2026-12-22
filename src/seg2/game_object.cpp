#include "common.h"
#include "types/bbb_record.h"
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
#include "types/object_record_props.h"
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
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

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
// world objects when they have them (without the depth test when one keeps upright, see tiltsToGround,
// and the other does not move), else as plain world entities.
s32 GameObject::testCollision(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point) {
    s32 useZ;
    s32 flat;
    GameObject* myParent = getParent();
    GameObject* otherParent = other->getParent();

    if (myParent != NULL || otherParent != NULL) {
        if (other == myParent) {
            return 0;
        }
        if (this == otherParent) {
            return 0;
        }
        if (myParent == otherParent) {
            return 0;
        }
    }
    useZ = 1;
    flat = 0;
    if (!tiltsToGround()) {
        flat = !other->isMovable();
    }
    if (flat) {
        useZ = 0;
    }
    flat = 0;
    if (!other->tiltsToGround()) {
        flat = !isMovable();
    }
    if (flat) {
        useZ = 0;
    }
    flat = 0;
    if (!other->tiltsToGround()) {
        flat = !tiltsToGround();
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

static inline void vec3_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_scaleBy(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Makes the object `name` of the object list and attaches it to this one: placed at `local`
// (in this object's frame), turned like this object, with this object's getMotion vector plus
// its forward/side/up axes scaled by `axes`.
void GameObject::shoot(Vec3f* axes, Vec3f* local, const char* name) {
    char buf[8];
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
    if (child->isInstanced()) {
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
    vec3_add(&pos, &pos, &moved);
    fwdPart = fwd;
    upPart = up;
    sidePart = side;
    vec3_scaleBy(&fwdPart, axes->x);
    vec3_scaleBy(&sidePart, axes->y);
    vec3_scaleBy(&upPart, axes->z);
    vec3_add(&vec, &vec, &fwdPart);
    vec3_add(&vec, &vec, &upPart);
    vec3_add(&vec, &vec, &sidePart);
    child->parent = this;
    child->turnTo(&fwd, &up);
    child->moveTo(&pos, 1);
    child->setMotion(&vec, f);
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

// Drops a coin ("GIcoin") 20 units above the object, once per level (the level's list of
// objects that gave theirs) and once per object.
void GameObject::dropCoin() {
    if (!hasCoin()) {
        return;
    }
    if (!isCoinDropped()) {
        s8 index = gLevelTable->findCoinObject(this);
        if (!subContext()->isCoinFound(index)) {
            Vec3f dir;
            subContext()->setCoinFound(index);
            setCoinDropped(TRUE);
            memset(&dir, 0, sizeof(dir));
            Vec3f offset = { 0.0f, 20.0f, 0.0f };
            shoot(&offset, &dir, "GIcoin");
        }
    }
}

// Sets the debug sphere's size: its entity shows `scale` times its model.
static inline void setSphereScale(GameObject* sphere, f32 scale) {
    GolModelEntity* e = sphere->obj->obj->entity;
    e->halfExtent = -1.0f;
    e->scale = scale;
}

GameObject::GameObject() : obj(NULL), effects(NULL), props(NULL), desc(NULL), items(NULL), spheres(NULL), blobs(NULL), values(NULL), children(NULL), next(NULL), parent(NULL), numChildren(0), flags(GAMEOBJ_ACTIVE | GAMEOBJ_AWAKE | GAMEOBJ_PASS_THROUGH) {
    unkC8 = 0xA0;
    retired = 0;
}

GameObject::~GameObject() {
}

void GameObject::setWorldObject(WorldObject* obj) {
    this->obj = obj;
    if (obj != NULL) {
        setRadius(obj->obj->getRadius());
    }
}

void GameObject::allocChildren(u32 count) {
    numChildren = count;
    if (count != 0) {
        children = new GameObject*[count];
    } else {
        children = NULL;
    }
}

void GameObject::setChild(s32 i, GameObject* child) {
    children[i] = child;
}

void GameObject::advance(s32 steps) {
    if (effects != NULL) {
        effects->update(steps);
    }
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

void GameObject::appear() {
    flags |= GAMEOBJ_ACTIVE;
}

void GameObject::disappear() {
    flags &= ~GAMEOBJ_ACTIVE;
}

void GameObject::remove() {
    flags |= GAMEOBJ_REMOVED;
    disappear();
    setPassThrough();
}

// Puts the object back into the world.
void GameObject::restore() {
    flags &= ~GAMEOBJ_REMOVED;
    if (!GameObject_IsActive()) {
        appear();
    }
    if (isPassThrough()) {
        clearPassThrough();
    }
}

void GameObject::hide() {
    flags |= GAMEOBJ_HIDDEN;
    remove();
}

// Shows the object again (after hide), back in the world if it was removed.
void GameObject::unhide() {
    flags &= ~GAMEOBJ_HIDDEN;
    if (isRemoved()) {
        restore();
    }
}

void GameObject::setPassThrough() {
    gCollisionManager->table.remove(this);
    flags |= GAMEOBJ_PASS_THROUGH;
}

void GameObject::clearPassThrough() {
    if (isPassThrough() && desc->passThrough == 0) {
        gCollisionManager->table.insert(this);
        flags &= ~GAMEOBJ_PASS_THROUGH;
    }
}

s32 GameObject::collidesWith(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point) {
    if (isPassThrough() || other->isPassThrough()) {
        return 0;
    }
    return testCollision(other, depth, normal, point);
}

void GameObject::getObjectCenter(Vec3f* out) {
    obj->obj->getPos(out);
}

f32 GameObject::getBoundRadius() {
    return obj->obj->getRadius();
}

f32 GameObject::getLeft() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x - obj->obj->getRadius();
}

f32 GameObject::getRight() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.x + obj->obj->getRadius();
}

f32 GameObject::getBottom() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y - obj->obj->getRadius();
}

f32 GameObject::getTop() {
    Vec3f pos;
    obj->obj->getPos(&pos);
    return pos.y + obj->obj->getRadius();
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

void GameObject::turnTo(Vec3f* dir, Vec3f* up) {
    u32 i;

    obj->obj->world->setOrientation(dir, up);
    for (i = 0; i < numChildren; i++) {
        children[i]->followParent(this);
    }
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

void GameObject::getMotion(Vec3f* v, f32* f) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
    *f = 0.0f;
}

void GameObject::setMotion(Vec3f* v, f32 f) {
}

s32 GameObject::getMass() {
    return desc->mass;
}

f32 GameObject::getScale() {
    GolModelEntity* e = obj->obj->entity;
    f32 scale = 1.0f;

    if (e != NULL) {
        scale = e->scale;
    }
    return scale;
}

void GameObject::setScale(f32 scale) {
    setSphereScale(this, scale);
}

void GameObject::startObject() {
    checkCoin();
    openSounds();
}

// A coin object already given in this level (or with the level's coins off) drops none.
void GameObject::checkCoin() {
    if (hasCoin() && gLevelTable != NULL) {
        s32 given;
        GameSubContext* sub;

        gLevelTable->addCoinObject(this);
        s8 index = gLevelTable->findCoinObject(this);
        given = FALSE;
        sub = gGameSubContext;
        if (sub->isCoinFound(index) || sub->showAllObjects != 0) {
            given = TRUE;
        }
        if (given) {
            flags |= GAMEOBJ_COIN_DROPPED;
        }
    }
}

void GameObject::func_800F9EE4(ObjectRecord* rec) {
}

u8 GameObject::getPathCount() {
    return numItems;
}

u8 GameObject::getRegionCount() {
    return numSpheres;
}

u8 GameObject::getGroupDefCount() {
    return numBlobs;
}

u8 GameObject::getValueCount() {
    return numValues;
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

// Opens the sound bank its description names (else the one named like the description).
void GameObject::openSounds() {
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->close();
    }
    char name[8] = "";
    if (desc != NULL) {
        Name8_ToBaseName(name, (u8*)desc + 0x10);
        char* n = name;
        if (*n == '\0') {
            Name8_ToBaseName(n, desc->name);
        }
    }
    sounds.open(name, &pos);
}

void GameObject::closeSounds() {
    sounds.close();
}

void GameObject::playBankSound(s32 id) {
    char name[8];

    Name8_Copy(name, "SCRYU");
    Name8_ICompare((const char*)desc, name);
    SfxHandle* s = &sounds;
    if (s->bank != NULL) {
        s->play(this, id);
    }
}

// Takes its description, place, flags, arrays and properties from a record of the object list.
void GameObject::initFromRecord(ObjectRecord* rec) {
    u32 i;

    recordId = rec->id;
    this->useFlags = rec->useFlags;
    this->useSubscribers = rec->useSubscribers;
    s32 type = rec->type;
    propsType = type;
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
            if (sphere->flags & REGION_ATTACHED) {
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

// The sounds of a hit by `other`: its S_ClassA/S_ClassC for descriptions named "?a"/"?c", then
// this object's S_PAPHIT.
static inline void playHitSounds(GameObject* self, GameObject* other) {
    if (other != NULL && other->isPaper() && self->desc->name[0] != '\0') {
        char c = self->desc->name[1];
        if (c != '\0') {
            if (c == 'a' || c == 'A') {
                other->playSound(S_ClassA);
            } else if (c == 'c' || c == 'C') {
                other->playSound(S_ClassC);
            }
            self->playSound(S_PAPHIT);
        }
    }
}

void GameObject::crash(GameObject* other) {
    if (hasSound(S_Hit2)) {
        playSound(S_Hit2);
    } else {
        playSound(S_Hit1);
    }
    playHitSounds(this, other);
}

// Shows the debug box ("GBOX") at `pos` with half extents `extent`, turned by dir/up: its model's
// vertices are moved out to the extents (in model units) before it is drawn.
void GameObject::showDebugBox(Vec3f pos, Vec3f extent, Vec3f dir, Vec3f up) {
    GdbVertexArray* verts;
    GameObject* box = gObjectNameTable->find("GBOX");
    GolModelBase* model = box->obj->obj->entity->models[0];

    model->getVertexArray(&verts);
    u32 count = verts->numVertices;
    f32 scale = model->scale;
    if (scale <= 0.0f) {
        return;
    }
    extent.x /= scale;
    extent.y /= scale;
    extent.z /= scale;
    if (extent.x == 0.0f) {
        extent.x = 0.1f;
    }
    if (extent.y == 0.0f) {
        extent.y = 0.1f;
    }
    if (extent.z == 0.0f) {
        extent.z = 0.1f;
    }
    for (u32 i = 0; i < count; i++) {
        Vec3f v;
        verts->getPosition(i, &v);
        if (v.x > 0.0f && extent.x > 0.0f) {
            v.x = extent.x;
        }
        if (v.y > 0.0f && extent.y > 0.0f) {
            v.y = extent.y;
        }
        if (v.z > 0.0f && extent.z > 0.0f) {
            v.z = extent.z;
        }
        if (v.x < 0.0f && extent.x > 0.0f) {
            v.x = -extent.x;
        }
        if (v.y < 0.0f && extent.y > 0.0f) {
            v.y = -extent.y;
        }
        if (v.z < 0.0f && extent.z > 0.0f) {
            v.z = -extent.z;
        }
        verts->setPosition(i, &v);
    }
    model->markDirtyAndBound(1, 0);
    box->moveTo(&pos, 1);
    box->turnTo(&dir, &up);
    box->obj->draw();
}

static inline f32 modelScale(GolModelEntity* e) {
    return e->models[0]->scale;
}

// The entity's placement as an affine matrix, the axes times `scale`.
static inline void getAffine(GolModelEntity* e, f32 (*m)[3], f32 scale) {
    m[0][0] = e->rotation.m[0][0];
    m[1][0] = e->rotation.m[1][0];
    m[2][0] = e->rotation.m[2][0];
    m[0][1] = e->rotation.m[0][1];
    m[1][1] = e->rotation.m[1][1];
    m[2][1] = e->rotation.m[2][1];
    m[0][2] = e->rotation.m[0][2];
    m[1][2] = e->rotation.m[1][2];
    m[2][2] = e->rotation.m[2][2];
    m[3][0] = e->translation.x;
    m[3][1] = e->translation.y;
    m[3][2] = e->translation.z;
    m[0][0] *= scale;
    m[1][0] *= scale;
    m[2][0] *= scale;
    m[0][1] *= scale;
    m[1][1] *= scale;
    m[2][1] *= scale;
    m[0][2] *= scale;
    m[1][2] *= scale;
    m[2][2] *= scale;
}

// `v` turned by the axes of `m`.
static inline void rotate(Vec3f v, f32 (*m)[3], Vec3f* out) {
    out->x = v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0];
    out->y = v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1];
    out->z = v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2];
}

// The point `p` of the frame `m`.
static inline void transformPoint(Vec3f p, f32 (*m)[3], Vec3f* out) {
    rotate(p, m, out);
    out->x += m[3][0];
    out->y += m[3][1];
    out->z += m[3][2];
}

// Shows the object's bounding boxes: its world object's box, or with a BBB file one box per
// skeleton node (the file's min/max pairs, moved by the node's matrix).
void GameObject::showDebugBoxes() {
    Vec3f dir;
    Vec3f up;
    Vec3f extent;
    Vec3f center;
    Vec3f at;
    TrackObj* o = obj->obj;

    if (o->bbb == NULL) {
        o->getPos(&at);
        getOrientation(&dir, &up);
        obj->obj->getExtents(&extent);
        showDebugBox(at, extent, dir, up);
    } else {
        Vec3f pos;
        f32 root[4][3];
        f32 node[4][3];
        GolModelEntity* e = o->entity;

        e->poseSkeleton(0);
        getAffine(e, root, e->scale * e->models[0]->scale);
        GolSkeletonBase* skeleton = o->skeleton;
        skeleton->poseAffine(&root[0][0]);
        f32 scale = e->scale * modelScale(e);
        for (u32 i = 0; i < (u32)skeleton->count; i++) {
            skeleton->getNodeMatrix(i, &node[0][0]);
            BbbRecord* box = &o->bbb[i];
            extent.x = (box->max.x - box->min.x) * 0.5f;
            extent.y = (box->max.y - box->min.y) * 0.5f;
            extent.z = (box->max.z - box->min.z) * 0.5f;
            center.x = (box->max.x + box->min.x) * 0.5f;
            center.y = (box->max.y + box->min.y) * 0.5f;
            center.z = (box->max.z + box->min.z) * 0.5f;
            f32 s = o->entity->scale * modelScale(o->entity);
            extent.x *= s;
            extent.y *= s;
            extent.z *= s;
            transformPoint(center, node, &pos);
            f32 inv = 1.0f / scale;
            dir.x = node[0][0] * inv;
            up.x = node[2][0] * inv;
            dir.y = node[0][1] * inv;
            up.y = node[2][1] * inv;
            dir.z = node[0][2] * inv;
            up.z = node[2][2] * inv;
            showDebugBox(pos, extent, dir, up);
        }
    }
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

    if (obj != NULL && obj->obj != NULL && (model = obj->obj->model) != NULL && model->dirtyFlags == 0) {
        s32 count;
        s32 i;
        s16 r;
        s16 g;
        s16 b;

        model->getVertexArray(&verts);
        count = verts->numVertices;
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

void GameObject::playSound(s32 id) {
    playBankSound(id - S_Hit1);
}

s32 GameObject::isBankSoundPlaying(s32 id) {
    if (isRunning()) {
        SfxHandle* s = &sounds;

        if (s->bank == NULL) {
            return 0;
        }
        return s->isPlaying(this, id);
    }
    return 0;
}

s32 GameObject::isSoundPlaying(s32 id) {
    return isBankSoundPlaying(id - S_Hit1);
}

void GameObject::setBankSoundVolume(s32 id, f32 volume) {
    if (isRunning()) {
        SfxHandle* s = &sounds;

        if (s->bank != NULL) {
            s->setVolume(this, id, volume);
        }
    }
}

void GameObject::setSoundVolume(s32 id, f32 volume) {
    setBankSoundVolume(id - S_Hit1, volume);
}

void GameObject::stopSound() {
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->stop();
    }
}

void GameObject::stopLoops() {
    SfxHandle* s = &sounds;

    if (s->bank != NULL) {
        s->stopLooping();
    }
}

void GameObject::playClassSounds(GameObject* other) {
    playHitSounds(this, other);
}

void GameObject::bump(GameObject* other) {
    playSound(S_Hit1);
    playHitSounds(this, other);
}

u32 GameObject::followsGround() {
    return desc->flags & OBJDESC_FOLLOWS_GROUND;
}

u32 GameObject::tiltsToGround() {
    return !(desc->flags & OBJDESC_NO_GROUND_TILT);
}

u32 GameObject::staysUpright() {
    return !(desc->flags & OBJDESC_NOT_UPRIGHT);
}

void GameObject::addEffect(Effect* effect) {
    effect->next = effects;
    effects = effect;
}

// The effect made from the Master.EDB record `name`.
Effect* GameObject::findEffect(const char* name) {
    Effect* effect = effects;

    while (effect != NULL) {
        s32 differs = Name8_ICompare(name, effect->record->name);
        if (differs == 0) {
            return effect;
        }
        effect = effect->next;
    }
    return NULL;
}

s32 GameObject::func_800F97B0() {
    return 0;
}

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

// Adds the description's points to the level's score, half as much again for kind EV_Slam.
void GameObject::addScore(s32 kind) {
    s32 points = desc->points;

    if (kind == OBB_EV_Slam) {
        points += points >> 1;
    }
    gLevelTable->score += points;
    gLevelTable->objectScore += points;
}

void GameObject::scaleParts(f32 speed) {
}

void GameObject::retire() {
    retired = 1;
}

Path* GameObject::getPath(s32 i) {
    return &items[i];
}

Region* GameObject::getRegion(s32 i) {
    return &spheres[i];
}

GroupDef* GameObject::getGroupDef(s32 i) {
    return &blobs[i];
}

s32 GameObject::getValue(s32 i) {
    return values[i];
}

void GameObject::setValue(s32 i, s32 v) {
    values[i] = v;
}

s32 GameObject::hasBankSound(s32 id) {
    SfxHandle* s = &sounds;

    if (s->bank == NULL) {
        return 0;
    }
    return s->hasSound(id);
}

s32 GameObject::hasSound(s32 id) {
    return hasBankSound(id - S_Hit1);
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
