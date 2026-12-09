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

INCLUDE_ASM("src/seg2/game_object_manager", update__17GameObjectManagerl);

INCLUDE_ASM("src/seg2/game_object_manager", draw__17GameObjectManager);

// The object's collision spheres from its holder `obb`: copied where `mask` has the bit, else
// only the attachment (all copied when the object had another count). Spheres a trigger script
// names (unk5) get flag 2.
void GameObjectManager::initRegions(GameObject* obj, u32 mask, ObjectBehavior* obb) {
    u32 count = obb->count14;
    u32 i;

    if (obj->getRegionCount() != count) {
        obj->allocRegions(obb->count14);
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
        u8 r = obb->getTriggerScript(i)->unk5;
        if (r == 0xFF) {
            continue;
        }
        if (r < obj->getRegionCount()) {
            obj->getRegion(r)->flags |= 2;
        }
    }
}

INCLUDE_ASM("src/seg2/game_object_manager", makeObject__17GameObjectManagerP12ObjectRecordl);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86BC);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C0);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C4);

INCLUDE_RODATA("src/seg2/game_object_manager", jtbl_800B86C8);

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
    u16 flags = obj->unkCC;
    u8 n = obj->unkCE;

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
// 0x400 hard). matchesGameMode, inlined into isInGameMode.
static inline s32 difficultyMatches(GameObject* obj) {
    u16 flags = obj->unkCC;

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

// The sum of getVar(0x41) over the objects whose holder has value 0x41.
u32 GameObjectManager::sumBonus() {
    u32 total = 0;
    for (u32 i = 0; i < count; i++) {
        GameObject* obj = items[i];
        if (((obj->flags >> 5) & 1) && ((ScriptedObject*)obj)->hasVar(0x41) != 0) {
            total += ((ScriptedObject*)obj)->getVar(0x41);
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

s32 GameObjectManager::matchesGameMode(GameObject* obj) {
    u16 flags = obj->unkCC;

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
    u16 flags = obj->unkCC;
    u8 n = obj->unkCE;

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
    u32 count = obb->count10;
    u32 i;

    if (obj->getPathCount() != count) {
        obj->allocPaths(obb->count10);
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
    u32 count = obb->count1C;
    u32 i;

    if (obj->getValueCount() != count) {
        obj->allocValues(obb->count1C);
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
    u32 count = obb->countC;
    u32 i;

    if (obj->getGroupDefCount() != count) {
        obj->allocGroupDefs(obb->countC);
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

// The render device (the app's unk78).
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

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
