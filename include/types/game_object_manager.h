#ifndef GAME_OBJECT_MANAGER_H
#define GAME_OBJECT_MANAGER_H

#include "common.h"
#include "types/object_table.h"

class ScriptedObject;
class OdbFile;
class ObjectRecord;
class ObjectBehavior;

#define UNK_800B8730_MAX_NAMES 200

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
    GameObject* makeClass6Object(ObjectRecord* rec);
    GameObject* makeBrightObject(ObjectRecord* rec);
    GameObject* makeNewspaper(ObjectRecord* rec);
    GameObject* makePulsingObject(ObjectRecord* rec);
    GameObject* makeClass15Object(ObjectRecord* rec);
    GameObject* makeClass13Object(ObjectRecord* rec);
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
    GameObject* func_800F469C() asm("func_800F469C");
};
SIZE_ASSERT(GameObjectManager, 0x4E4);

#endif
