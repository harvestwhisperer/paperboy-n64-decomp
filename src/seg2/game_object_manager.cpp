#include "common.h"
#include "types/track_obj.h"
#include "types/scripted_object.h"
#include "types/game_object_manager.h"
#include "types/game_object.h"
#include "types/object_behavior.h"
#include "types/game.h"
#include "src/main/name_utils.h"
#include "src/seg2/obb_loader.h"
#include "src/seg2/odb_reader.h"
#include "types/odb_file.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"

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

INCLUDE_ASM("src/seg2/game_object_manager", initRegions);

INCLUDE_ASM("src/seg2/game_object_manager", makeObject__17GameObjectManagerP12ObjectRecordl);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86BC);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C0);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B86C4);

INCLUDE_RODATA("src/seg2/game_object_manager", jtbl_800B86C8);

INCLUDE_RODATA("src/seg2/game_object_manager", D_800B871C);

INCLUDE_ASM("src/seg2/game_object_manager", makeCollideObject);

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

INCLUDE_ASM("src/seg2/game_object_manager", isInGameMode__17GameObjectManagerP10GameObject);

INCLUDE_ASM("src/seg2/game_object_manager", slamNearby__17GameObjectManagerP10GameObject);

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

INCLUDE_ASM("src/seg2/game_object_manager", matchesGameMode);

INCLUDE_ASM("src/seg2/game_object_manager", matchesSubscriberCount);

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

INCLUDE_ASM("src/seg2/game_object_manager", makeChaseCamera);

INCLUDE_ASM("src/seg2/game_object_manager", makeCameraDriver);

INCLUDE_ASM("src/seg2/game_object_manager", makeClass6Object);

INCLUDE_ASM("src/seg2/game_object_manager", makeBrightObject);

INCLUDE_ASM("src/seg2/game_object_manager", makeNewspaper);

INCLUDE_ASM("src/seg2/game_object_manager", makePulsingObject);

INCLUDE_ASM("src/seg2/game_object_manager", makeClass15Object);

INCLUDE_ASM("src/seg2/game_object_manager", makeClass13Object);

INCLUDE_ASM("src/seg2/game_object_manager", makeScriptedObject);

INCLUDE_ASM("src/seg2/game_object_manager", makeBackdrop);

INCLUDE_ASM("src/seg2/game_object_manager", makeCollectable);

INCLUDE_ASM("src/seg2/game_object_manager", makePlayer);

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

INCLUDE_ASM("src/seg2/game_object_manager", getOdb__17GameObjectManagerPCc);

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

INCLUDE_ASM("src/seg2/game_object_manager", initPaths);

INCLUDE_ASM("src/seg2/game_object_manager", initValues);

INCLUDE_ASM("src/seg2/game_object_manager", initGroupDefs);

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

INCLUDE_ASM("src/seg2/game_object_manager", drawBackdrop__17GameObjectManager);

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
