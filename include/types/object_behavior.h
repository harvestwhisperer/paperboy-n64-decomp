#ifndef OBJECT_BEHAVIOR_H
#define OBJECT_BEHAVIOR_H

#include "common.h"
#include "types/compiled_script.h"

class BehaviorState;
class GroupDef;
class Path;
class Region;
struct ByteSet;
class TimedEvent;

// One 16-byte record the `.OBB` holder looks up by its first word (findTriggerScript): its scripts.
typedef CompiledScript ObjectBehavior_Script;

// object_table: what Obb_Load (obb_loader) loads a `<name>.OBB` file into, one per object
// definition (game_object_manager keeps them by name; a game object holds its own at 0xD8). The loader
// sizes each array through the setters below; both script arrays come from the script cache
// (gScriptCache) under the holder's name, so holders of one name share them.
class ObjectBehavior {
  public:
    /* 0x00 */ CompiledScript* scriptsA;    // count 0x30; looked up by token
    /* 0x04 */ CompiledScript* scriptsB;    // count 0x34
    /* 0x08 */ BehaviorState* behaviors;        // count 0x38
    /* 0x0C */ GroupDef* groups;        // count 0x44
    /* 0x10 */ Path* paths;       // count 0x48
    /* 0x14 */ Region* regions;       // count 0x4C
    /* 0x18 */ ByteSet* varIds;
    /* 0x1C */ s32* varValues;                // varCount values, of varNames
    /* 0x20 */ s32* varNames;
    /* 0x24 */ u32 timerCount;
    /* 0x28 */ TimedEvent* timers;
    /* 0x2C */ u8* motionStates;                 // count 0x40
    /* 0x30 */ u32 countA;
    /* 0x34 */ u32 countB;
    /* 0x38 */ u32 behaviorCount;
    /* 0x3C */ u32 varCount;
    /* 0x40 */ u32 motionStateCount;
    /* 0x44 */ u32 groupCount;
    /* 0x48 */ u32 pathCount;
    /* 0x4C */ u32 regionCount;
    /* 0x50 */ s32 effectCount;
    /* 0x54 */ char (*effectNames)[8]; // effectCount of them
    /* 0x58 */ char name[8];

    ObjectBehavior();
    ~ObjectBehavior();

    void freeAll();
    void allocRegions(u32 count);
    void makeVariableSet();
    void allocTimers(u32 count);
    void allocExpressions(u32 count);
    void allocPaths(u32 count);
    void allocGroups(u32 count);
    void allocMotionStates(u32 count);
    void allocBehaviorStates(u32 count);
    void allocTriggerScripts(u32 count);
    void allocVariables(u32 count);
    GroupDef* getGroup(s32 i);
    s32 getVariableKey(s32 i);
    s32 getVariableValue(s32 i);
    Region* getRegion(s32 i);
    Path* getPath(s32 i);
    s32 getBehaviorToken(s32 i);
    s32 findVariable(s32 value);
    u8 findVariableIndex(s32 value);
    s32 getBehaviorId(s32 i);
    BehaviorState* getBehaviorState(s32 i);
    CompiledScript* getExpression(s32 i);
    CompiledScript* findTriggerScript(s32 token);
    CompiledScript* getTriggerScript(s32 i);
    void setScripts(CompiledScript* a, BehaviorState* b, u32 countA, u32 behaviorCount);
    void setName(const char* name);
};
SIZE_ASSERT(ObjectBehavior, 0x60);

#endif
