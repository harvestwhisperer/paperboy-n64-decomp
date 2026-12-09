#ifndef SCRIPTED_OBJECT_H
#define SCRIPTED_OBJECT_H

// scripted_object holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/game_object.h"

class Region;
class ObjectBehavior;
class TimedEvent;
class MotionState;
struct OdbFile;
struct House;
class ObjectGroup;
struct CompiledScript;

// A round object driven by a script (scripted_object): the script (`script`) maps message keys to
// command lists run by interpret, per state (`state`); it can follow a target, keeps
// variables (`vars`), timers, groups of objects it reacts to and its actions (one per state).
// Subclasses: billboard_object, tu_C2E50, pulsing_object, tu_CA5E0, tu_CA700, tu_CA7B0, collectable, tu_D01A0,
// newspaper, tu_D03F0, collide_object.
class ScriptedObject : public GameObject {
  public:
    /* 0x0D4 */ u8 state;
    /* 0x0D5 */ u8 action;    // the entry of `actions` in use
    /* 0x0D6 */ u8 anim;      // 0xFF: none
    /* 0x0D7 */ u8 prevState;
    /* 0x0D8 */ ObjectBehavior* script;
    /* 0x0DC */ MotionState** actions;  // one per entry of the script
    /* 0x0E0 */ u32 actionCount;
    /* 0x0E4 */ u32 groupCount;
    /* 0x0E8 */ ObjectGroup* groups;
    /* 0x0EC */ s32 groupMask;  // groups whose objects get message 0x33 near this one
    /* 0x0F0 */ f32 nearDistSq; // 15 * 15
    /* 0x0F4 */ u32 timerCount;
    /* 0x0F8 */ TimedEvent* timers;
    /* 0x0FC */ u32 slowFrames;
    /* 0x100 */ f32 slowRate;   // 1/6
    /* 0x104 */ u32 varCount;
    /* 0x108 */ s32* vars;
    /* 0x10C */ s8 variantRegion;
    /* 0x10D */ s8 pathIndex;
    /* 0x10E */ u8 pad10E[2];
    /* 0x110 */ House* slot;
    /* 0x114 */ DispatchEntity* sender;   // the message being handled
    /* 0x118 */ ScriptedObject* other;
    /* 0x11C */ ScriptedObject* target;
    /* 0x120 */ Vec3f targetPos;
    /* 0x12C */ u32 sphere;     // the sphere last entered or left; 0xFF: none
    /* 0x130 */ Vec3f dir;
    /* 0x13C */ f32 speed;
    /* 0x140 */ f32 animDist;
    /* 0x144 */ f32 animSpeed;
    /* 0x148 */ OdbFile* odb;

    ScriptedObject();
    virtual void onMessage(DispatchMessage msg);
    virtual ~ScriptedObject();
    virtual void release();
    virtual void init();
    virtual void advance(s32 steps);
    virtual s32 render();
    virtual void startObject();
    virtual s32 getMass();
    virtual void getMotion(Vec3f* out, f32* speed);
    virtual void setMotion(Vec3f* dir, f32 speed);
    virtual void shoot(Vec3f* offset, Vec3f* part, const char* name);
    virtual void nextAnim();
    virtual void prevAnim();
    virtual void remove();
    virtual void freeze(s32 frames, f32 rate);
    virtual void unfreeze();
    virtual void addScore(s32 kind);
    virtual void scaleParts(f32 scale);
    virtual void reset();
    virtual void perform(s32 kind, u8 amount);
    virtual void custom(u8 kind);

    void setupScript();
    void checkRegions();
    void sendNear();
    void handleEvent(s32 key);
    void interpret(u8* code);
    void enterBehavior(u8 state);
    GameObject* nearestInGroupTo(u32 group, Vec3f point);
    GameObject* nearestInGroup(u32 group);
    GameObject* farthestInGroup(u32 group);
    Vec3f* farthestPathPoint(u32 i);
    Vec3f* nearestRegionPoint(u32 i);
    Vec3f* farthestRegionPoint(u32 i);
    Vec3f* randomRegionPoint(u32 i);
    void bounce(GameObject* other, f32 percent);
    void applyHouseMaterials();
    void setVarAt(u32 i, s32 value);
    void setPose(u8 anim, u8 seconds);
    ScriptedObject* getTargetObject();
    void setTargetObject(ScriptedObject* target);
    void setTargetPoint(Vec3f* pos);
    void getTargetCenter(Vec3f* out);
    void getTargetPos(Vec3f* out);
    s32 isInRegion(Region* sphere);
    House* getHouse();
    void setHouse(House* slot);
    void makeGroups();
    void setGroupCount(u32 n);
    void setGroups(ObjectGroup* groups);
    void freeGroups();
    Effect* findScriptEffect(s8 i);
    s8 getVar(s32 key);
    void setVar(s32 key, s32 value);
    s32 hasVar(s32 key);
    Vec3f* regionCenter(u32 i);
    u8 nearestPathPointIndex(u32 i, Vec3f* pos);
    Vec3f* nearestPathPoint(u32 i);
    Vec3f* randomPathPoint(u32 i);
    Vec3f* pathPoint(u32 i, u32 j);
    GameObject* randomInGroup(u32 group);
    GameObject* groupMember(u32 group, u32 i);
    char* readString(char** pc);
    s32 readArg(u8** pc, u8* index);
    void setAnimDelay(u32 frames);
    void runCommands(CompiledScript* cmd);
    s32 handlesEvent(s32 key, u8 st); // callers pass the state; it reads `state`
    void signal(s32 key);
    void deactivate();
    void sleep();
    void activate();
    void wake();
    void findNearGroups();
    void makeMotionStates(u32 count, u8* ids);
    void deleteScript();
    void newScript();
    void setAnimSpeed(f32 speed);
    f32 getAnimSpeed();
    u8 getState();
    s8 getPathIndex();
    s8 getRegionIndex();
    u32 getGroupCount();
    ObjectGroup* getGroups();
    ObjectBehavior* getScript();
    s32 isAwake();
    void setScript(ObjectBehavior* script);
    ScriptedObject* targetObject();
    void setOdb(OdbFile* odb);
};
SIZE_ASSERT(ScriptedObject, 0x14C);

#endif
