#ifndef GAME_OBJECT_MANAGER_H
#define GAME_OBJECT_MANAGER_H

#include "common.h"
#include "types/object_table.h"

class ScriptedObject;
class OdbFile;
class ObjectRecord;
class ObjectBehavior;

#define OBJECT_RESOURCES_MAX 200

// game_object_manager: the round's object manager (one instance, gGameObjectManager; GameSession::objects).
// It makes the game objects of the track objects (makeObject), keeps them in its list
// (ObjectTable) and runs them each frame, and shares the `.OBB` holders (ObjectBehavior) and
// `.ODB` databases (OdbFile) they use by name, counting references.
class GameObjectManager : public ObjectTable {
  public:
    /* 0x020 */ u32 used; // names in use
    /* 0x024 */ u16 refs[OBJECT_RESOURCES_MAX];
    /* 0x1B4 */ void* shared[OBJECT_RESOURCES_MAX]; // ObjectBehavior* or OdbFile*
    /* 0x4D4 */ s32 fromTrackObjDir;                           // set by makeObject's third argument
    /* 0x4D8 */ s32 unk4D8;
    /* 0x4DC */ GameObject* boss;
    /* 0x4E0 */ GameObject* backdrop; // the object of the kind-9 track object

    GameObjectManager();
    virtual ~GameObjectManager();
    virtual void update(s32 steps);
    virtual void draw();
    virtual void startObjects();

    void initRegions(GameObject* obj, u32 mask, ObjectBehavior* obb);
    ScriptedObject* makeObject(ObjectRecord* rec, s32 arg);
    GameObject* makeCollideObject(ObjectRecord* rec);
    s32 isInGameMode(GameObject* obj);
    void slamNearby(GameObject* obj);
    void setBrightness(s32 flags);
    u32 sumBonus();
    void retireOutOfMode();
    s32 matchesDifficulty(GameObject* obj);
    s32 matchesSubscriberCount(GameObject* obj);
    void broadcast(s32 arg);
    void makeAllGroups();
    GameObject* makeChaseCamera(ObjectRecord* rec);
    GameObject* makeCameraDriver(ObjectRecord* rec);
    GameObject* makeHouseObject(ObjectRecord* rec);
    GameObject* makeBrightObject(ObjectRecord* rec);
    GameObject* makeNewspaper(ObjectRecord* rec);
    GameObject* makePulsingObject(ObjectRecord* rec);
    GameObject* makeCharacterObject(ObjectRecord* rec);
    GameObject* makeVehicleObject(ObjectRecord* rec);
    GameObject* makeScriptedObject(ObjectRecord* rec);
    GameObject* makeBackdrop(ObjectRecord* rec);
    GameObject* makeCollectable(ObjectRecord* rec);
    GameObject* makePlayer(ObjectRecord* rec);
    void releaseOdb(OdbFile* odb);
    OdbFile* getOdb(const char* name);
    void releaseObb(ObjectBehavior* obb);
    ObjectBehavior* getObb(const char* name);
    s32 indexOf(const char* name);
    void destroyObject(GameObject* obj);
    void func_800F40D4(s32 value) asm("func_800F40D4");
    void func_800F40DC() asm("func_800F40DC");
    void initPaths(GameObject* obj, u32 mask, ObjectBehavior* obb);
    void initValues(GameObject* obj, u32 mask, ObjectBehavior* obb);
    void initGroupDefs(GameObject* obj, u32 mask, ObjectBehavior* obb);
    void drawFlagged();
    s32 drawBackdrop();
    void updateBackdrop(s32 steps);
    void destroyAll();
    void setup();
    GameObject* getBoss();
};
SIZE_ASSERT(GameObjectManager, 0x4E4);

#endif
