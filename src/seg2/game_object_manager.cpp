#include "common.h"
#include "types/track_obj.h"
#include "types/scripted_object.h"
#include "types/game_object_manager.h"
#include "types/flag_mask.h"
#include "types/game_object.h"
#include "types/object_behavior.h"
#include "types/game.h"
#include "types/world_object_factory.h"
#include "types/chase_camera.h"
#include "types/camera_input.h"
#include "types/house_object.h"
#include "types/bright_object.h"
#include "types/newspaper.h"
#include "types/pulsing_object.h"
#include "types/character_object.h"
#include "types/vehicle_object.h"
#include "types/collectable.h"
#include "types/collide_object.h"
#include "types/player.h"
#include "types/game_settings.h"
#include "types/object_record.h"
#include "types/route.h"
#include "types/region.h"
#include "types/path.h"
#include "types/group_def.h"
#include "types/compiled_script.h"
#include "types/world_object.h"
#include "types/app.h"
#include "types/round_clock.h"
#include "types/object_record_list.h"
#include "types/object_desc_db.h"
#include "types/gol_stream.h"
#include "types/render/gol_render_device.h"
#include "types/message_dispatcher.h"
#include "types/dispatch_message.h"
#include "src/main/name_utils.h"
#include "src/seg2/obb_loader.h"
#include "src/seg2/odb_reader.h"
#include "types/odb_file.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"
#include "src/seg2/game_state.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/game_settings.h"
#include "src/main/operator_new.h"
#include "src/main/game_context.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/object_record_list.h"
#include "ids/objects.h"
#include "ids/tokens/obb.h"

GameObjectManager* gGameObjectManager = NULL;

// The squared distance between two points.
static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline MessageDispatcher* messageDispatcher() {
    return gMessageDispatcher;
}

static inline GameObject* objectAt(ObjectTable* table, u32 i) {
    return table->items[i];
}

static inline ObjectDesc* recDesc(ObjectRecord* rec) {
    return rec->desc;
}

static inline u32 regionCount(ObjectBehavior* obb) {
    return obb->regionCount;
}

// The render device (GolApp::renderDevice).
static inline GolRenderDevice* renderDevice() {
    return gGameContextPtr->app->renderDevice;
}

// ScriptedObject::isAwake, inlined.
static inline u32 awake(GameObject* obj) {
    return GAMEOBJ_BITS(obj)->awake;
}

static inline s32 difficulty() {
    return gGameSettings->difficulty;
}

GameObjectManager* GameObjectManager_Get() {
    return gGameObjectManager;
}

GameObject* GameObjectManager::getBoss() {
    return boss;
}

GameObjectManager::GameObjectManager() {
    gGameObjectManager = this;
    used = 0;
    fromTrackObjDir = 0;
    unk4D8 = 1;
    boss = NULL;
    backdrop = NULL;
}

GameObjectManager::~GameObjectManager() {
    gGameObjectManager = NULL;
}

void GameObjectManager::setup() {
    bindWorld();
    LongNameTable::init(OBJECT_RESOURCES_MAX);
    used = 0;
}

// Frees every object and the list.
void GameObjectManager::destroyAll() {
    for (u32 i = 0; i < count; i++) {
        destroyObject(items[i]);
    }
    if (items != NULL) {
        delete[] items;
    }
    clear();
    clearItems();
}

void GameObjectManager::updateBackdrop(s32 steps) {
    if (backdrop != NULL) {
        backdrop->advance(steps);
    }
}

// Draws the kind-9 object (the backdrop) without the z-buffer.
s32 GameObjectManager::drawBackdrop() {
    if (backdrop != NULL) {
        renderDevice()->disableZBuffer(0);
        backdrop->obj->draw();
        renderDevice()->enableZBuffer();
        return 1;
    }
    return 0;
}

// render of every object with flags bits 0 and 8.
void GameObjectManager::drawFlagged() {
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        s32 on = FALSE;
        if (obj->GameObject_IsActive()) {
            on = obj->isCollideObject();
        }
        if (on) {
            obj->render();
        }
    }
}

// The object's data blocks from its holder, as initRegions (else only the group number).
void GameObjectManager::initGroupDefs(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->groupCount;
    u32 i;

    if (obj->getGroupDefCount() != count) {
        obj->allocGroupDefs(obb->groupCount);
        mask = 0xFFFFFFFF;
    }
    FlagMask flags;
    flags.start(&mask);
    for (i = 0; i < obj->getGroupDefCount(); i++) {
        if (flags.testNext()) {
            obj->getGroupDef(i)->copyFrom(obb->getGroup(i));
        } else {
            obj->getGroupDef(i)->copyNumber(obb->getGroup(i));
        }
    }
}

// The object's values from its holder's variables, as initRegions; a scripted object also
// takes each into its variables.
void GameObjectManager::initValues(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->varCount;
    u32 i;

    if (obj->getValueCount() != count) {
        obj->allocValues(obb->varCount);
        mask = 0xFFFFFFFF;
    }
    FlagMask flags;
    flags.start(&mask);
    for (i = 0; i < obj->getValueCount(); i++) {
        if (flags.testNext()) {
            obj->setValue(i, obb->getVariableKey(i));
        }
        if (obj->isInstanced()) {
            ((ScriptedObject*)obj)->setVarAt(i, obj->getValue(i));
        }
    }
}

// The object's paths from its holder, as initRegions.
void GameObjectManager::initPaths(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->pathCount;
    u32 i;

    if (obj->getPathCount() != count) {
        obj->allocPaths(obb->pathCount);
        mask = 0xFFFFFFFF;
    }
    FlagMask flags;
    flags.start(&mask);
    for (i = 0; i < obj->getPathCount(); i++) {
        if (flags.testNext()) {
            obj->getPath(i)->copy(obb->getPath(i));
        } else {
            obj->getPath(i)->func_80113060(obb->getPath(i));
        }
    }
}

// While the round has ended and its closing sequence runs (RoundClock::ending) only the player and
// boss run; while it runs, record-made objects within the chase camera's far distance (on x
// and y) are woken, the others put to sleep, and every object in the world that plays sounds or
// is frozen advances (by 7/8 of the steps on the easy difficulty).
void GameObjectManager::update(s32 steps) {
    if (gRoundClock->ending != 0) {
        gPlayer->advance(steps);
        if (boss != NULL) {
            if (!awake(boss)) {
                ((ScriptedObject*)boss)->wake();
            }
            boss->advance(steps);
        }
    } else if (gRoundClock->running != 0) {
        Vec3f far;
        f32 r = gChaseCamera->getFarPoint(&far);
        f32 r2 = r * r;

        if (gGameSettings->difficulty == 0) {
            steps -= steps >> 3;
        }
        for (u32 i = 0; i < count; i++) {
            GameObject* o = items[i];
            if (o->isRemoved()) {
                continue;
            }
            if (o->isInstanced()) {
                ScriptedObject* so = (ScriptedObject*)o;
                Vec3f p = o->pos;
                f32 dx = p.x - far.x;
                f32 dy = p.y - far.y;
                if (dx * dx + dy * dy < r2) {
                    if (!awake(o)) {
                        so->wake();
                    }
                } else if (awake(o)) {
                    so->sleep();
                }
            }
            s32 run = FALSE;
            if (o->isRunning()) {
                run = TRUE;
            } else if (o->isFrozen()) {
                run = TRUE;
            }
            if (run) {
                o->advance(steps);
            }
        }
    }
}

// Draws the objects up to 128 units in front of the chase camera, fading out beyond 124;
// the player (hidden meanwhile) last.
void GameObjectManager::draw() {
    Vec3f p;
    Vec3f cam;
    Vec3f dir;
    Vec3f up;
    Player* player = gPlayer;

    player->disappear();
    cam = gChaseCamera->pos;
    gChaseCamera->getOrientation(&dir, &up);
    GolRenderDevice* device = renderDevice();
    for (u32 i = 0; i < count;) {
        GameObject* o = items[i];
        p = o->pos;
        f32 d = (p.x - cam.x) * dir.x + (p.y - cam.y) * dir.y + (p.z - cam.z) * dir.z;
        i++;
        if (d < 128.0f) {
            if (d <= 124.0f) {
                o->render();
            } else {
                device->setAlphaOverride((s32)(255.0f - (d - 124.0f) * 63.75f), 1);
                o->render();
                device->clearAlphaOverride();
            }
        }
    }
    player->appear();
    player->render();
}

// The object's collision spheres from its holder `obb`: copied where `mask` has the bit, else
// only the attachment (all copied when the object had another count). Spheres a trigger script
// names (unk5) get flag 2.
void GameObjectManager::initRegions(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->regionCount;
    u32 i;

    if (obj->getRegionCount() != count) {
        obj->allocRegions(regionCount(obb));
        mask = 0xFFFFFFFF;
    }
    FlagMask flags;
    flags.start(&mask);
    for (i = 0; i < obj->getRegionCount(); i++) {
        if (flags.testNext()) {
            obj->getRegion(i)->copy(obb->getRegion(i));
        } else {
            obj->getRegion(i)->copyAttached(obb->getRegion(i));
        }
    }
    for (i = 0; i < obb->countA; i++) {
        u8 r = obb->getTriggerScript(i)->region;
        if (r == 0xFF) {
            continue;
        }
        if (r < obj->getRegionCount()) {
            obj->getRegion(r)->flags |= REGION_WATCHED;
        }
    }
}

void GameObjectManager::func_800F40DC() {
}

void GameObjectManager::func_800F40D4(s32 value) {
    unk4D8 = value;
}

// Makes the game object of an object-list record: the subscriber variant of a house, the object of
// the description's kind with its world object, its place, and for a record-made (scripted)
// object its .ODB parts, its .OBB holder ("OBF" directory) and the holder's data blocks, values,
// paths, motion states and spheres; then the description's parts as children, the extra
// instances of spawnName (made and removed), and the list entry. `arg` (fromTrackObjDir): the track objects'
// directories are pushed while loading.
ScriptedObject* GameObjectManager::makeObject(ObjectRecord* rec, s32 arg) {
    char dirName[24];
    OdbFile* odb = NULL;
    GameObject* obj = NULL;
    ObjectDesc* desc;

    fromTrackObjDir = arg;
    desc = rec->desc;
    House* house = gRoute->findHouse(desc->name, rec->id);
    if (house != NULL && house->subscriber != 0) {
        rec->setVariantOnce(1);
    }
    if (fromTrackObjDir != 0) {
        u8 c = desc->name[0];
        s32 variant = rec->variant;
        ObjectDesc_Names* names = desc->names;
        if (names[variant].name != NULL) {
            c = desc->names[(u8)variant].name[0][0];
        }
        DirectoryStack* ds = gDirectoryStack;
        dirName[0] = c;
        dirName[1] = '\0';
        ds->push("TrackObj");
        ds->push(dirName);
    }
    switch (desc->objectClass) {
        case OBJCLASS_BACKDROP:
            obj = makeBackdrop(rec);
            break;
        case OBJCLASS_COLLIDE:
            obj = makeCollideObject(rec);
            break;
        case OBJCLASS_SCRIPTED:
            obj = makeScriptedObject(rec);
            break;
        case OBJCLASS_VEHICLE:
            obj = makeVehicleObject(rec);
            break;
        case OBJCLASS_CHARACTER:
            obj = makeCharacterObject(rec);
            break;
        case OBJCLASS_PULSING:
            obj = makePulsingObject(rec);
            break;
        case OBJCLASS_NEWSPAPER:
            obj = makeNewspaper(rec);
            break;
        case OBJCLASS_BRIGHT:
            obj = makeBrightObject(rec);
            break;
        case OBJCLASS_HOUSE:
            obj = makeHouseObject(rec);
            break;
        case OBJCLASS_COLLECTABLE:
            obj = makeCollectable(rec);
            break;
        case OBJCLASS_PLAYER:
            obj = makePlayer(rec);
            break;
        case OBJCLASS_CAMERA_DRIVER:
            obj = makeCameraDriver(rec);
            break;
        case OBJCLASS_CHASE_CAMERA:
            obj = makeChaseCamera(rec);
            break;
    }
    if (desc->kind == OBJKIND_SKY) {
        backdrop = obj;
    }
    if (desc->brightness != 0) {
        obj->setBrightness(desc->brightness);
    }
    desc->addObject(obj);
    obj->initFromRecord(rec);
    rec->obj = obj;
    {
        Vec3f pos;
        Vec3f dir;
        Vec3f up;

        rec->getPos(&pos);
        rec->getOrientation(&dir, &up);
        obj->turnTo(&dir, &up);
        obj->moveTo(&pos, 0);
    }
    if (desc->alwaysActive != 0) {
        obj->flags |= GAMEOBJ_ALWAYS_ACTIVE;
    }
    if (obj->isInstanced()) {
        ScriptedObject* so = (ScriptedObject*)obj;

        so->reset();
        const char* odbName = rec->desc->names[0].name[0];
        if (odbName[0] != '\0') {
            odb = getOdb(odbName);
            so->odb = odb;
            if (odb != NULL) {
                rec->desc->partCount = odb->count;
                rec->desc->parts = odb->records;
            }
        }
        if (fromTrackObjDir != 0) {
            DirectoryStack* ds = gDirectoryStack;
            ds->pop();
            ds->pop();
        }
        char path[24];
        char name[8] = "";
        const char* script = rec->script;
        if (script[0] != '\0') {
            Name8_ToBaseName(name, script);
        } else {
            Name8_ToBaseName(name, rec->desc->script);
        }
        if (name[0] != '\0') {
            Name8_MakeFileName(path, name, "OBB");
            DirectoryStack* ds = gDirectoryStack;
            ds->push("OBF");
            if (GolStream::findFile(path) == IOERR_NOT_FOUND) {
                so->setupScript();
            } else {
                ObjectBehavior* obb = getObb(name);
                so->script = obb;
                so->setupScript();
                initGroupDefs(obj, rec->masks[2], obb);
                initValues(obj, rec->masks[3], obb);
                obj->init();
                initPaths(obj, rec->masks[0], obb);
                so->makeMotionStates(obb->motionStateCount, obb->motionStates);
                initRegions(obj, rec->masks[1], obb);
                if (so->hasVar(OBB_VAR_ALWAYSACTIVE)) {
                    so->flags |= GAMEOBJ_ALWAYS_ACTIVE;
                }
                if (so->hasVar(OBB_VAR_BONUS)) {
                    s32 bonus = so->getVar(OBB_VAR_BONUS);
                    if (bonus > 50) {
                        boss = so;
                    }
                }
            }
            ds->pop();
        } else {
            so->setupScript();
        }
    } else if (fromTrackObjDir != 0) {
        DirectoryStack* ds = gDirectoryStack;
        ds->pop();
        ds->pop();
    }
    if (count >= capacity) {
        growItems();
    }
    items[count] = obj;
    count++;
    obj->allocChildren(desc->partCount);
    for (u32 i = 0; i < desc->partCount; i++) {
        ObjectRecord* child = gObjectRecordList->add(gObjectDescDb->find(odb->records[i].name));
        child->setPos(&odb->records[i].pos);
        child->setOrientation(&odb->records[i].forward, &odb->records[i].up);
        GameObject* c = makeObject(child, fromTrackObjDir);
        obj->setChild(i, c);
        c->parent = obj;
    }
    {
        Vec3f pos;
        Vec3f dir;
        Vec3f up;

        obj->getOrientation(&dir, &up);
        pos = obj->pos;
        obj->turnTo(&dir, &up);
        obj->moveTo(&pos, 0);
    }
    const char* spawnName = desc->spawnName;
    if (spawnName[0] != '\0') {
        ObjectDesc* extra = gObjectDescDb->find(spawnName);
        for (s32 n = extra->count; n < desc->spawnCount; n++) {
            ScriptedObject* spare = makeObject(gObjectRecordList->add(extra), fromTrackObjDir);
            spare->remove();
        }
    }
    if (desc->passThrough == 0) {
        obj->clearPassThrough();
    }
    obj->func_800F9EE4(rec);
    rec->instanced = 1;
    gObjectRecordList->remove(rec);
    return (ScriptedObject*)obj;
}

void GameObjectManager::destroyObject(GameObject* obj) {
    obj->desc->removeObject(obj);
    obj->release();
    delete obj;
}

// The index of a file name (its first 12 characters) in refs/shared, added with no users when it
// is new.
s32 GameObjectManager::indexOf(const char* name) {
    char k[16];
    s32 v;
    s32 i;

    k[0] = '\0';
    Str_AppendBounded(k, name, 12);
    v = (s32)findByName(k);
    i = v - 1;
    if (v == 0) {
        i = used;
        refs[i] = 0;
        shared[i] = NULL;
        used++;
        addName(k, (void*)(i + 1));
    }
    return i;
}

// The `.OBB` holder of a name, loaded with the first reference.
ObjectBehavior* GameObjectManager::getObb(const char* name) {
    char path[24];
    Name8_MakeFileName(path, name, "OBB");
    s32 i = indexOf(path);
    if (refs[i] == 0) {
        ObjectBehavior* obb = new ObjectBehavior;
        Obb_Load(obb, name);
        shared[i] = obb;
    }
    refs[i]++;
    return (ObjectBehavior*)shared[i];
}

// Drops a reference to an `.OBB` holder, freeing it with the last.
void GameObjectManager::releaseObb(ObjectBehavior* obb) {
    if (obb != NULL) {
        const char* name = obb->name;
        if (name[0] != '\0') {
            char path[24];
            Name8_MakeFileName(path, name, "OBB");
            s32 i = indexOf(path);
            if (--refs[i] == 0) {
                obb->freeAll();
                delete obb;
            }
        }
    }
}

// The `.ODB` database of a name, read with the first reference.
OdbFile* GameObjectManager::getOdb(const char* name) {
    char path[24];
    Name8_MakeFileName(path, name, "ODB");
    s32 i = indexOf(path);
    if (refs[i] == 0) {
        OdbFile* odb = new OdbFile;
        odb->setName(name);
        Odb_Read(odb);
        shared[i] = odb;
    }
    refs[i]++;
    return (OdbFile*)shared[i];
}

// Drops a reference to an `.ODB` database, freeing it with the last.
void GameObjectManager::releaseOdb(OdbFile* odb) {
    if (odb != NULL && odb->name[0] != '\0') {
        char path[24];
        Name8_MakeFileName(path, odb->name, "ODB");
        s32 i = indexOf(path);
        if (--refs[i] == 0) {
            odb->release();
            delete odb;
        }
    }
}

// The factories of makeObject, one per description kind: each makes the game object and gives
// it its world object from the world-object factory.
// Kind 20: a collision object. Its collision part is the description's first model with the name
// "COLLIDE" (the name is swapped in while the part loads) when it has a BSP (ObjectDesc::isTrack), else the
// static model's.
GameObject* GameObjectManager::makeCollideObject(ObjectRecord* rec) {
    char name[8];
    WorldObject* collider;
    CollideObject* obj = new CollideObject;

    if (recDesc(rec)->isTrack != 0) {
        obj->GameObject::setWorldObject(factory->createBsp(recDesc(rec), rec->variant));
        Name8_ToBaseName(name, recDesc(rec)->names[0].name[0]);
        Name8_Copy(recDesc(rec)->names[0].name[0], "COLLIDE");
        collider = factory->createCollision(recDesc(rec), rec->variant);
        Name8_ToBaseName(recDesc(rec)->names[0].name[0], name);
    } else {
        obj->GameObject::setWorldObject(factory->createStatic(recDesc(rec), rec->variant));
        collider = factory->createCollision(recDesc(rec), rec->variant);
    }
    obj->setCollider(collider);
    return obj;
}

// The player uses variant 1 when the settings ask for it (gGameSettings->girl).
GameObject* GameObjectManager::makePlayer(ObjectRecord* rec) {
    u8 variant = rec->variant;
    if (gGameSettings->girl == 1) {
        variant = 1;
    }
    WorldObject* wo = factory->createPlayer(rec->desc, variant);
    Player* obj = NULL;

    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        obj = new Player;
        Heap_PopId();
    }
    if (obj == NULL) {
        obj = new Player;
    }
    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeCollectable(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    Collectable* obj = new Collectable;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeBackdrop(ObjectRecord* rec) {
    WorldObject* wo = factory->createStatic(rec->desc, rec->variant);
    GameObject* obj = new GameObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

// Made on the seg3 heap when there is one.
GameObject* GameObjectManager::makeScriptedObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    ScriptedObject* obj = NULL;

    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        obj = new ScriptedObject;
        Heap_PopId();
    }
    if (obj == NULL) {
        obj = new ScriptedObject;
    }
    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeVehicleObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    VehicleObject* obj = new VehicleObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeCharacterObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    CharacterObject* obj = new CharacterObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makePulsingObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createStatic(rec->desc, rec->variant);
    PulsingObject* obj = new PulsingObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeNewspaper(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    Newspaper* obj = new Newspaper;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeBrightObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    BrightObject* obj = new BrightObject;

    obj->GameObject::setWorldObject(wo);
    obj->setBrightness(512);
    return obj;
}

GameObject* GameObjectManager::makeHouseObject(ObjectRecord* rec) {
    WorldObject* wo = factory->createStatic(rec->desc, rec->variant);
    HouseObject* obj = new HouseObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeCameraDriver(ObjectRecord* rec) {
    return new CameraDriver;
}

GameObject* GameObjectManager::makeChaseCamera(ObjectRecord* rec) {
    WorldObject* wo = factory->createAnim(rec->desc, rec->variant);
    ChaseCamera* obj = new ChaseCamera;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

// Runs every object's startObject; an object with a holder within 128 units of the player gets
// wake.
void GameObjectManager::startObjects() {
    GameObject* player = NULL;
    Vec3f playerPos;
    playerPos.clear();
    if (gPlayer != NULL) {
        // The player is a game object; game.h does not say so yet.
        player = (GameObject*)gPlayer;
        player->getObjectCenter(&playerPos);
    }
    f32 limit = 16384.0f;
    u32 i = 0;
    for (; i < count; i++) {
        GameObject* obj = items[i];
        obj->startObject();
        if (!obj->isInstanced()) {
            continue;
        }
        if (player == NULL) {
            continue;
        }
        Vec3f pos;
        obj->copyPosition(&pos);
        if (vec3_distSq(&playerPos, &pos) < limit) {
            ((ScriptedObject*)obj)->wake();
        }
    }
}

void GameObjectManager::makeAllGroups() {
    for (u32 i = 0; i < count;) {
        GameObject* obj = items[i];
        i++;
        if ((obj->flags >> GAMEOBJ_INSTANCED_SHIFT) & 1) {
            ((ScriptedObject*)obj)->makeGroups();
        }
    }
}

void GameObjectManager::broadcast(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if ((obj->flags >> GAMEOBJ_INSTANCED_SHIFT) & 1) {
            ((ScriptedObject*)obj)->handleEvent(arg);
        }
    }
}

s32 GameObjectManager::matchesSubscriberCount(GameObject* obj) {
    u16 flags = obj->useFlags;
    u8 n = obj->useSubscribers;

    if (!(flags & (USE_MORE_SUBSCRIBERS | USE_FEWER_SUBSCRIBERS | USE_4000))) {
        return 1;
    }
    Route* route = gRoute;
    route->updateStats();
    u8 count = route->subscribers;
    if ((flags & USE_MORE_SUBSCRIBERS) && n < count) {
        return 1;
    }
    if ((flags & USE_FEWER_SUBSCRIBERS) && count < n) {
        return 1;
    }
    return 0;
}

s32 GameObjectManager::matchesDifficulty(GameObject* obj) {
    u16 flags = obj->useFlags;

    switch (difficulty()) {
        case 0:
            if (flags & USE_DIFFICULTY_0) {
                return 1;
            }
            break;
        case 1:
            if (flags & USE_DIFFICULTY_1) {
                return 1;
            }
            break;
        case 2:
            if (flags & USE_DIFFICULTY_2) {
                return 1;
            }
            break;
    }
    return 0;
}

// Whether obj takes part in this round: the subscriber count and the difficulty both match.
s32 GameObjectManager::isInGameMode(GameObject* obj) {
    if (matchesSubscriberCount(obj) && matchesDifficulty(obj)) {
        return 1;
    }
    return 0;
}

// Sends message 0x2E from every round object within 50 units of obj to obj.
void GameObjectManager::slamNearby(GameObject* obj) {
    MessageDispatcher* dispatcher = messageDispatcher();
    DispatchMessage msg;

    for (u32 i = 0; i < count; i++) {
        GameObject* o = objectAt(this, i);
        if (o->isInstanced()) {
            if (o->isRemoved()) {
                continue;
            }
            if (o == obj) {
                continue;
            }
            Vec3f a;
            Vec3f b;
            o->copyPosition(&a);
            obj->copyPosition(&b);
            if (vec3_distSq(&a, &b) < 2500.0f) {
                msg.set(o, obj, OBB_EV_Slam);
                dispatcher->send(msg, SEND_TO_FIRST);
            }
        }
    }
}

// Objects with a holder that isInGameMode rejects: disappear, setPassThrough, retire.
void GameObjectManager::retireOutOfMode() {
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if (((obj->flags >> GAMEOBJ_INSTANCED_SHIFT) & 1) && !isInGameMode(obj)) {
            obj->disappear();
            obj->setPassThrough();
            obj->retire();
        }
    }
}

// The sum of getVar(OBB_VAR_BONUS) over the objects whose holder has value 0x41.
u32 GameObjectManager::sumBonus() {
    u32 total = 0;
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if (((obj->flags >> GAMEOBJ_INSTANCED_SHIFT) & 1) && ((ScriptedObject*)obj)->hasVar(OBB_VAR_BONUS) != 0) {
            total += ((ScriptedObject*)obj)->getVar(OBB_VAR_BONUS);
        }
    }
    return total;
}

void GameObjectManager::setBrightness(s32 flags) {
    for (u32 i = 0; i < count; i++) {
        items[i]->setBrightness(flags);
    }
}
