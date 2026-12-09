#ifndef GAME_OBJECT_MANAGER_H
#define GAME_OBJECT_MANAGER_H

#include "common.h"
#include "types/object_table.h"

class ScriptedObject;
class OdbFile;
class ObjectRecord;
class ObjectBehavior;

#define UNK_800B8730_MAX_NAMES 200

// The holder setup's flag reader (GameObjectManager::initRegions, initPaths, initValues,
// initGroupDefs): a flag word read bit by bit from `next`. It has LevelRecord's first words (the
// word's address at 4), and its test is LevelRecord::testFlag.
struct GameObjectManager_FlagReader {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u32* bits;
    /* 0x8 */ s32 next;
    /* 0xC */ s32 unkC;

    GameObjectManager_FlagReader(u32* word) {
        next = 0;
        unkC = 0;
        bits = word;
    }
    s32 testFlag(s32 bit) asm("testFlag__11LevelRecordl");
};
SIZE_ASSERT(GameObjectManager_FlagReader, 0x10);

// game_object_manager: the round's object manager (one instance, gGameObjectManager; the game session's unk34).
// It makes the game objects of the track objects (makeObject), keeps them in its list
// (ObjectTable) and runs them each frame, and shares the `.OBB` holders (ObjectBehavior) and
// `.ODB` databases (OdbFile) they use by name, counting references.
class GameObjectManager : public ObjectTable {
  public:
    /* 0x020 */ u32 used; // names in use
    /* 0x024 */ u16 refs[UNK_800B8730_MAX_NAMES];
    /* 0x1B4 */ void* shared[UNK_800B8730_MAX_NAMES]; // ObjectBehavior* or OdbFile*
    /* 0x4D4 */ s32 unk4D4;                           // set by makeObject's third argument
    /* 0x4D8 */ s32 unk4D8;
    /* 0x4DC */ GameObject* unk4DC;
    /* 0x4E0 */ GameObject* unk4E0; // the object of the kind-9 track object

    GameObjectManager();
    virtual ~GameObjectManager();
    virtual void update(s32 steps);
    virtual void draw();
    virtual void startObjects();

    inline s32 index(const char* key);

    void initRegions(GameObject* obj, u32 mask, ObjectBehavior* obb) asm("initRegions");
    ScriptedObject* makeObject(ObjectRecord* rec, s32 arg);
    GameObject* makeCollideObject(ObjectRecord* rec) asm("makeCollideObject");
    s32 isInGameMode(GameObject* obj);
    void slamNearby(GameObject* obj);
    void setBrightness(s32 flags);
    u32 sumBonus();
    void retireOutOfMode();
    s32 matchesGameMode(GameObject* obj) asm("matchesGameMode");
    s32 matchesSubscriberCount(GameObject* obj) asm("matchesSubscriberCount");
    void broadcast(s32 arg);
    void makeAllGroups();
    GameObject* makeChaseCamera(ObjectRecord* rec) asm("makeChaseCamera");
    GameObject* makeCameraDriver(ObjectRecord* rec) asm("makeCameraDriver");
    GameObject* makeClass6Object(ObjectRecord* rec) asm("makeClass6Object");
    GameObject* makeBrightObject(ObjectRecord* rec) asm("makeBrightObject");
    GameObject* makeNewspaper(ObjectRecord* rec) asm("makeNewspaper");
    GameObject* makePulsingObject(ObjectRecord* rec) asm("makePulsingObject");
    GameObject* makeClass15Object(ObjectRecord* rec) asm("makeClass15Object");
    GameObject* makeClass13Object(ObjectRecord* rec) asm("makeClass13Object");
    GameObject* makeScriptedObject(ObjectRecord* rec) asm("makeScriptedObject");
    GameObject* makeBackdrop(ObjectRecord* rec) asm("makeBackdrop");
    GameObject* makeCollectable(ObjectRecord* rec) asm("makeCollectable");
    GameObject* makePlayer(ObjectRecord* rec) asm("makePlayer");
    void releaseOdb(OdbFile* odb);
    OdbFile* getOdb(const char* name);
    void releaseObb(ObjectBehavior* obb);
    ObjectBehavior* getObb(const char* name);
    s32 indexOf(const char* name);
    void destroyObject(GameObject* obj);
    void func_800F40D4(s32 value) asm("func_800F40D4");
    void func_800F40DC() asm("func_800F40DC");
    void initPaths(GameObject* obj, u32 mask, ObjectBehavior* obb) asm("initPaths");
    void initValues(GameObject* obj, u32 mask, ObjectBehavior* obb) asm("initValues");
    void initGroupDefs(GameObject* obj, u32 mask, ObjectBehavior* obb) asm("initGroupDefs");
    void drawFlagged();
    s32 drawBackdrop();
    void updateBackdrop(s32 steps);
    void destroyAll();
    void setup();
    GameObject* func_800F469C() asm("func_800F469C");
};
SIZE_ASSERT(GameObjectManager, 0x4E4);

#endif
