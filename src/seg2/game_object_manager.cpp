#include "common.h"
#include "types/track_obj.h"
#include "types/scripted_object.h"
#include "types/game_object_manager.h"
#include "types/game_object.h"
#include "types/object_behavior.h"
#include "types/game.h"
#include "types/world_object_factory.h"
#include "types/chase_camera.h"
#include "types/camera_input.h"
#include "types/unk_800B9720.h"
#include "types/unk_800B9900.h"
#include "types/newspaper.h"
#include "types/pulsing_object.h"
#include "types/unk_800BAE30.h"
#include "types/unk_800BAA70.h"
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
#include "ids/tokens/obb.h"

inline s32 GameObjectManager::index(const char* key) {
    char k[16];
    s32 v;
    s32 i;

    k[0] = '\0';
    Str_AppendBounded(k, key, 12);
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

// The render device (the app's unk78).
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

// ScriptedObject::isAwake, inlined.
static inline u32 awake(GameObject* obj) {
    return (obj->flags >> 2) & 1;
}

// vfunc4: while the round is paused for a cut scene (gRoundClock's unk38) only the player and
// unk4DC run; while it runs, record-made objects within the chase camera's far distance (on x
// and y) are woken, the others put to sleep, and every object in the world that plays sounds or
// is frozen advances (by 7/8 of the steps on the easy difficulty).
void GameObjectManager::update(s32 steps) {
    if (gRoundClock->unk38 != 0) {
        gPlayer->advance(steps);
        if (unk4DC != NULL) {
            if (!awake(unk4DC)) {
                ((ScriptedObject*)unk4DC)->wake();
            }
            unk4DC->advance(steps);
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
            if (o->canPlaySounds()) {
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

// vfunc5: draws the objects up to 128 units in front of the chase camera, fading out beyond 124;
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
        obj->allocRegions(obb->regionCount);
        mask = 0xFFFFFFFF;
    }
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getRegionCount(); i++) {
        if (flags.testFlag(flags.next++)) {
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
            obj->getRegion(r)->flags |= 2;
        }
    }
}

// initGroupDefs (inlined into makeObject): the object's data blocks from its holder, copied where
// `mask` has the bit, else only the group number (all copied when the count differs).
static inline void setupGroupDefs(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->groupCount;
    u32 i;

    if (obj->getGroupDefCount() != count) {
        obj->allocGroupDefs(obb->groupCount);
        mask = 0xFFFFFFFF;
    }
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getGroupDefCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->getGroupDef(i)->copyFrom(obb->getGroup(i));
        } else {
            obj->getGroupDef(i)->copyNumber(obb->getGroup(i));
        }
    }
}

// initValues (inlined into makeObject): the object's values from its holder's variables; a
// scripted object also takes each into its variables.
static inline void setupValues(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->varCount;
    u32 i;

    if (obj->getValueCount() != count) {
        obj->allocValues(obb->varCount);
        mask = 0xFFFFFFFF;
    }
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getValueCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->setValue(i, obb->getVariableKey(i));
        }
        if (obj->isInstanced()) {
            ((ScriptedObject*)obj)->setVarAt(i, obj->getValue(i));
        }
    }
}

// initPaths (inlined into makeObject): the object's paths from its holder.
static inline void setupPaths(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->pathCount;
    u32 i;

    if (obj->getPathCount() != count) {
        obj->allocPaths(obb->pathCount);
        mask = 0xFFFFFFFF;
    }
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getPathCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->getPath(i)->copy(obb->getPath(i));
        } else {
            obj->getPath(i)->func_80113060(obb->getPath(i));
        }
    }
}

// Makes the game object of an object-list record: the subscriber variant of a house, the object of
// the description's kind with its world object, its place, and for a record-made (scripted)
// object its .ODB parts, its .OBB holder ("OBF" directory) and the holder's data blocks, values,
// paths, motion states and spheres; then the description's parts as children, the extra
// instances of unk9E (made and removed), and the list entry. `arg` (unk4D4): the track objects'
// directories are pushed while loading.
#ifdef NON_MATCHING
ScriptedObject* GameObjectManager::makeObject(ObjectRecord* rec, s32 arg) {  // differs: saved-register numbering (the scripted-object copy takes s4, the ROM s7) and some scheduling
    char dirName[0x18];
    GameObject* obj = NULL;
    OdbFile* odb = NULL;
    ObjectDesc* desc;

    unk4D4 = arg;
    desc = rec->desc;
    House* house = gRoute->findHouse(desc->name, rec->id);
    if (house != NULL && house->subscriber != 0) {
        rec->setVariantOnce(1);
    }
    if (unk4D4 != 0) {
        u8 c = desc->name[0];
        const char* part = desc->names[rec->variant][0];
        if (part != NULL) {
            c = part[0];
        }
        DirectoryStack* ds = gDirectoryStack;
        dirName[0] = c;
        dirName[1] = '\0';
        ds->push("TrackObj");
        ds->push(dirName);
    }
    switch (desc->objectClass) {
        case 9:
            obj = makeBackdrop(rec);
            break;
        case 20:
            obj = makeCollideObject(rec);
            break;
        case 18:
            obj = makeScriptedObject(rec);
            break;
        case 13:
            obj = makeClass13Object(rec);
            break;
        case 15:
            obj = makeClass15Object(rec);
            break;
        case 4:
            obj = makePulsingObject(rec);
            break;
        case 14:
            obj = makeNewspaper(rec);
            break;
        case 10:
            obj = makeBrightObject(rec);
            break;
        case 6:
            obj = makeClass6Object(rec);
            break;
        case 12:
            obj = makeCollectable(rec);
            break;
        case 11:
            obj = makePlayer(rec);
            break;
        case 23:
            obj = makeCameraDriver(rec);
            break;
        case 24:
            obj = makeChaseCamera(rec);
            break;
    }
    if (desc->kind == 9) {
        unk4E0 = obj;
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
    if (desc->unk88 != 0) {
        obj->flags |= GAMEOBJ_SOUND_8;
    }
    if (obj->isInstanced()) {
        ScriptedObject* so = (ScriptedObject*)obj;

        so->reset();
        if (rec->desc->names[0][0][0] != '\0') {
            odb = getOdb(rec->desc->names[0][0]);
            so->odb = odb;
            if (odb != NULL) {
                rec->desc->partCount = odb->count;
                rec->desc->parts = (char(*)[0x30])odb->records;
            }
        }
        if (unk4D4 != 0) {
            DirectoryStack* ds = gDirectoryStack;
            ds->pop();
            ds->pop();
        }
        char path[0x18];
        char name[8] = "";
        if (rec->script[0] != '\0') {
            Name8_ToBaseName(name, rec->script);
        } else {
            Name8_ToBaseName(name, rec->desc->script);
        }
        if (name[0] != '\0') {
            Name8_MakeFileName(path, name, D_800B86C0);
            DirectoryStack* ds = gDirectoryStack;
            ds->push("OBF");
            if (GolStream::findFile(path) == 8) {
                so->setupScript();
            } else {
                ObjectBehavior* obb = getObb(name);
                so->script = obb;
                so->setupScript();
                setupGroupDefs(obj, rec->masks[2], obb);
                setupValues(obj, rec->masks[3], obb);
                obj->init();
                setupPaths(obj, rec->masks[0], obb);
                so->makeMotionStates(obb->motionStateCount, obb->motionStates);
                initRegions(obj, rec->masks[1], obb);
                if (so->hasVar(OBB_VAR_ALWAYSACTIVE)) {
                    so->flags |= GAMEOBJ_SOUND_8;
                }
                if (so->hasVar(OBB_VAR_BONUS) && so->getVar(OBB_VAR_BONUS) >= 0x33) {
                    unk4DC = so;
                }
            }
            ds->pop();
        } else {
            so->setupScript();
        }
    } else if (unk4D4 != 0) {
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
        OdbRecord* part = &odb->records[i];
        ObjectRecord* child = gObjectRecordList->add(gObjectDescDb->find(part->name));
        child->setPos(&part->pos);
        child->setOrientation(&part->forward, &part->up);
        GameObject* c = makeObject(child, unk4D4);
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
    if (desc->spawnName[0] != '\0') {
        ObjectDesc* extra = gObjectDescDb->find(desc->spawnName);
        for (s32 n = extra->count; n < desc->spawnCount; n++) {
            makeObject(gObjectRecordList->add(extra), unk4D4)->remove();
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
#else
INCLUDE_ASM("src/seg2/game_object_manager", makeObject__17GameObjectManagerP12ObjectRecordl);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86BC);
#endif

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C0);

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C4);

INCLUDE_RODATA("src/seg2/game_object_manager", jtbl_800B86C8);
#endif

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B871C);

// Kind 20: a collision object. Its collision part is the description's first model with the name
// "COLLIDE" (the name is swapped in while the part loads) when it has a BSP (unk90), else the
// static model's.
GameObject* GameObjectManager::makeCollideObject(ObjectRecord* rec) {
    char name[8];
    WorldObject* collider;
    CollideObject* obj = new CollideObject;

    if (rec->desc->unk90 != 0) {
        obj->GameObject::setWorldObject(unk18->createBsp(rec->desc, rec->variant));
        Name8_ToBaseName(name, rec->desc->names[0][0]);
        Name8_Copy(rec->desc->names[0][0], "COLLIDE");
        collider = unk18->createCollision(rec->desc, rec->variant);
        Name8_ToBaseName(rec->desc->names[0][0], name);
    } else {
        obj->GameObject::setWorldObject(unk18->createStatic(rec->desc, rec->variant));
        collider = unk18->createCollision(rec->desc, rec->variant);
    }
    obj->setCollider(collider);
    return obj;
}

// Runs every object's vfunc28; an object with a holder within 128 units of the player gets
// wake.
void GameObjectManager::startObjects() {
    GameObject* player = NULL;
    Vec3f playerPos;
    Vec3f* pp = &playerPos;
    pp->z = 0.0f;
    pp->y = 0.0f;
    playerPos.x = 0.0f;
    if (gPlayer != NULL) {
        // The player is a game object; game.h does not say so yet.
        player = (GameObject*)gPlayer;
        player->getObjectCenter(pp);
    }
    f32 limit = 16384.0f;
    u32 i = 0;
    Vec3f* cur = pp;
    for (; i < count; i++) {
        GameObject* obj = items[i];
        obj->startObject();
        if (!((obj->flags >> 5) & 1)) {
            continue;
        }
        if (player == NULL) {
            continue;
        }
        Vec3f pos = obj->pos;
        f32 dx = playerPos.x - pos.x;
        f32 dy = cur->y - pos.y;
        f32 dz = cur->z - pos.z;
        if (dx * dx + dy * dy + dz * dz < limit) {
            ((ScriptedObject*)obj)->wake();
        }
    }
}

// Whether the round's subscriber count passes obj's test (unkCC bits 0x1000: more than unkCE;
// 0x2000: fewer; neither: none). matchesSubscriberCount, inlined into isInGameMode.
static inline s32 subscribersMatch(GameObject* obj) {
    u16 flags = obj->useFlags;
    u8 n = obj->useSubscribers;

    if (!(flags & 0x7000)) {
        return 1;
    }
    Route* route = gRoute;
    route->updateStats();
    u8 count = route->subscribers;
    if ((flags & 0x1000) && n < count) {
        return 1;
    }
    if ((flags & 0x2000) && count < n) {
        return 1;
    }
    return 0;
}

static inline s32 difficulty() {
    return gGameSettings->difficulty;
}

// Whether obj is used at the difficulty being played (unkCC bits 0x100 easy, 0x200 medium,
// 0x400 hard). matchesDifficulty, inlined into isInGameMode.
static inline s32 difficultyMatches(GameObject* obj) {
    u16 flags = obj->useFlags;

    switch (difficulty()) {
        case 0:
            if (flags & 0x100) {
                return 1;
            }
            break;
        case 1:
            if (flags & 0x200) {
                return 1;
            }
            break;
        case 2:
            if (flags & 0x400) {
                return 1;
            }
            break;
    }
    return 0;
}

// Whether obj takes part in this round: the subscriber count and the difficulty both match.
s32 GameObjectManager::isInGameMode(GameObject* obj) {
    s32 r = 0;

    if (subscribersMatch(obj)) {
        if (difficultyMatches(obj)) {
            r = 1;
        }
    }
    return r;
}

// Sends message 0x2E from every round object within 50 units of obj to obj.
#ifdef NON_MATCHING
void GameObjectManager::slamNearby(GameObject* obj) {  // differs: msg takes its stack slot after a and b (the ROM's is first: a message declared at the top, which needs a default constructor)
    MessageDispatcher* dispatcher = gMessageDispatcher;

    for (u32 i = 0; i < count; i++) {
        GameObject* o = items[i];
        if (o->isInstanced()) {
            if (o->isRemoved()) {
                continue;
            }
            if (o == obj) {
                continue;
            }
            Vec3f a = o->pos;
            Vec3f b = obj->pos;
            f32 dx = a.x - b.x;
            f32 dy = a.y - b.y;
            f32 dz = a.z - b.z;
            if (dx * dx + dy * dy + dz * dz < 2500.0f) {
                DispatchMessage msg(o, obj, 0x2E);
                dispatcher->send(msg, 1);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/game_object_manager", slamNearby__17GameObjectManagerP10GameObject);
#endif

void GameObjectManager::setBrightness(s32 flags) {
    for (u32 i = 0; i < count; i++) {
        items[i]->setBrightness(flags);
    }
}

// The sum of getVar(OBB_VAR_BONUS) over the objects whose holder has value 0x41.
u32 GameObjectManager::sumBonus() {
    u32 total = 0;
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if (((obj->flags >> 5) & 1) && ((ScriptedObject*)obj)->hasVar(OBB_VAR_BONUS) != 0) {
            total += ((ScriptedObject*)obj)->getVar(OBB_VAR_BONUS);
        }
    }
    return total;
}

// Objects with a holder that isInGameMode rejects: disappear, setPassThrough, vfunc40.
void GameObjectManager::retireOutOfMode() {
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if (((obj->flags >> 5) & 1) && !isInGameMode(obj)) {
            obj->disappear();
            obj->setPassThrough();
            obj->retire();
        }
    }
}

s32 GameObjectManager::matchesDifficulty(GameObject* obj) {
    u16 flags = obj->useFlags;

    switch (difficulty()) {
        case 0:
            if (flags & 0x100) {
                return 1;
            }
            break;
        case 1:
            if (flags & 0x200) {
                return 1;
            }
            break;
        case 2:
            if (flags & 0x400) {
                return 1;
            }
            break;
    }
    return 0;
}

s32 GameObjectManager::matchesSubscriberCount(GameObject* obj) {
    u16 flags = obj->useFlags;
    u8 n = obj->useSubscribers;

    if (!(flags & 0x7000)) {
        return 1;
    }
    Route* route = gRoute;
    route->updateStats();
    u8 count = route->subscribers;
    if ((flags & 0x1000) && n < count) {
        return 1;
    }
    if ((flags & 0x2000) && count < n) {
        return 1;
    }
    return 0;
}

void GameObjectManager::broadcast(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if ((obj->flags >> 5) & 1) {
            ((ScriptedObject*)obj)->handleEvent(arg);
        }
    }
}

void GameObjectManager::makeAllGroups() {
    for (u32 i = 0; i < count;) {
        GameObject* obj = items[i];
        i++;
        if ((obj->flags >> 5) & 1) {
            ((ScriptedObject*)obj)->makeGroups();
        }
    }
}

// The factories of makeObject, one per description kind: each makes the game object and gives
// it its world object from the world-object factory.
GameObject* GameObjectManager::makeChaseCamera(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    ChaseCamera* obj = new ChaseCamera;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeCameraDriver(ObjectRecord* rec) {
    return new CameraDriver;
}

GameObject* GameObjectManager::makeClass6Object(ObjectRecord* rec) {
    WorldObject* wo = unk18->createStatic(rec->desc, rec->variant);
    Unk_800B9720* obj = new Unk_800B9720;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeBrightObject(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    Unk_800B9900* obj = new Unk_800B9900;

    obj->GameObject::setWorldObject(wo);
    obj->setBrightness(0x200);
    return obj;
}

GameObject* GameObjectManager::makeNewspaper(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    Newspaper* obj = new Newspaper;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makePulsingObject(ObjectRecord* rec) {
    WorldObject* wo = unk18->createStatic(rec->desc, rec->variant);
    PulsingObject* obj = new PulsingObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeClass15Object(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    Unk_800BAE30* obj = new Unk_800BAE30;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeClass13Object(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    Unk_800BAA70* obj = new Unk_800BAA70;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

// Made on the seg3 heap when there is one.
GameObject* GameObjectManager::makeScriptedObject(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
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

GameObject* GameObjectManager::makeBackdrop(ObjectRecord* rec) {
    WorldObject* wo = unk18->createStatic(rec->desc, rec->variant);
    GameObject* obj = new GameObject;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

GameObject* GameObjectManager::makeCollectable(ObjectRecord* rec) {
    WorldObject* wo = unk18->createAnim(rec->desc, rec->variant);
    Collectable* obj = new Collectable;

    obj->GameObject::setWorldObject(wo);
    return obj;
}

// The player uses variant 1 when the settings ask for it (gGameSettings->unk18).
GameObject* GameObjectManager::makePlayer(ObjectRecord* rec) {
    u8 variant = rec->variant;
    if (gGameSettings->unk18 == 1) {
        variant = 1;
    }
    WorldObject* wo = unk18->createPlayer(rec->desc, variant);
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

// Drops a reference to an `.ODB` database, freeing it with the last.
void GameObjectManager::releaseOdb(OdbFile* odb) {
    if (odb != NULL && odb->name[0] != '\0') {
        char path[0x18];
        Name8_MakeFileName(path, odb->name, D_800B871C);
        s32 i = index(path);
        if (--refs[i] == 0) {
            odb->release();
            delete odb;
        }
    }
}

// The `.ODB` database of a name, read with the first reference.
OdbFile* GameObjectManager::getOdb(const char* name) {
    char path[0x18];
    Name8_MakeFileName(path, name, D_800B871C);
    s32 i = index(path);
    if (refs[i] == 0) {
        OdbFile* odb = new OdbFile;
        odb->setName(name);
        Odb_Read(odb);
        shared[i] = odb;
    }
    refs[i]++;
    return (OdbFile*)shared[i];
}

#ifdef NON_MATCHING
// Drops a reference to an `.OBB` holder, freeing it with the last.
void GameObjectManager::releaseObb(ObjectBehavior* obb) {  // differs: path args set in the other order; needs _._14ObjectBehavior
    if (obb != NULL && obb->name[0] != '\0') {
        char path[0x18];
        Name8_MakeFileName(path, obb->name, D_800B86C0);
        s32 i = index(path);
        if (--refs[i] == 0) {
            obb->freeAll();
            delete obb;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/game_object_manager", releaseObb__17GameObjectManagerP14ObjectBehavior);
#endif

// The `.OBB` holder of a name, loaded with the first reference.
ObjectBehavior* GameObjectManager::getObb(const char* name) {
    char path[0x18];
    Name8_MakeFileName(path, name, D_800B86C0);
    s32 i = index(path);
    if (refs[i] == 0) {
        ObjectBehavior* obb = new ObjectBehavior;
        Obb_Load(obb, name);
        shared[i] = obb;
    }
    refs[i]++;
    return (ObjectBehavior*)shared[i];
}

s32 GameObjectManager::indexOf(const char* name) {
    return index(name);
}

void GameObjectManager::destroyObject(GameObject* obj) {
    obj->desc->removeObject(obj);
    obj->release();
    delete obj;
}

void GameObjectManager::func_800F40D4(s32 value) {
    unk4D8 = value;
}

void GameObjectManager::func_800F40DC() {
}

// The object's paths from its holder, as initRegions.
void GameObjectManager::initPaths(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->pathCount;
    u32 i;

    if (obj->getPathCount() != count) {
        obj->allocPaths(obb->pathCount);
        mask = 0xFFFFFFFF;
    }
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getPathCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->getPath(i)->copy(obb->getPath(i));
        } else {
            obj->getPath(i)->func_80113060(obb->getPath(i));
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
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getValueCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->setValue(i, obb->getVariableKey(i));
        }
        if (obj->isInstanced()) {
            ((ScriptedObject*)obj)->setVarAt(i, obj->getValue(i));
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
    GameObjectManager_FlagReader flags(&mask);
    for (i = 0; i < obj->getGroupDefCount(); i++) {
        if (flags.testFlag(flags.next++)) {
            obj->getGroupDef(i)->copyFrom(obb->getGroup(i));
        } else {
            obj->getGroupDef(i)->copyNumber(obb->getGroup(i));
        }
    }
}

#ifdef NON_MATCHING
// vfunc27 of every object with flags bits 0 and 8.
void GameObjectManager::drawFlagged() {  // differs: the ROM keeps flags in a1 and the test in a0 (vfunc27 takes no argument)
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        u32 flags = obj->flags;
        s32 on = FALSE;
        if (flags & 1) {
            on = (flags >> 8) & 1;
        }
        if (on) {
            obj->render();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/game_object_manager", drawFlagged__17GameObjectManager);
#endif

// Draws the kind-9 object (the backdrop) without the z-buffer.
s32 GameObjectManager::drawBackdrop() {
    if (unk4E0 != NULL) {
        renderDevice()->disableZBuffer(0);
        unk4E0->obj->draw();
        renderDevice()->enableZBuffer();
        return 1;
    }
    return 0;
}

void GameObjectManager::updateBackdrop(s32 steps) {
    if (unk4E0 != NULL) {
        unk4E0->advance(steps);
    }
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

void GameObjectManager::setup() {
    bindWorld();
    LongNameTable::init(UNK_800B8730_MAX_NAMES);
    used = 0;
}

#ifdef NON_MATCHING
GameObjectManager::~GameObjectManager() {  // differs: matches, but compiled here the key function makes the
    // compiler emit the vtable and an out-of-line copy of the inline index() the ROM lacks
    gGameObjectManager = NULL;
}
#else
INCLUDE_RODATA("src/seg2/game_object_manager", _vt.17GameObjectManager);

INCLUDE_ASM("src/seg2/game_object_manager", _._17GameObjectManager);
#endif

GameObjectManager::GameObjectManager() {
    gGameObjectManager = this;
    used = 0;
    unk4D4 = 0;
    unk4D8 = 1;
    unk4DC = NULL;
    unk4E0 = NULL;
}

GameObject* GameObjectManager::func_800F469C() {
    return unk4DC;
}

GameObjectManager* GameObjectManager_Get() {
    return gGameObjectManager;
}
