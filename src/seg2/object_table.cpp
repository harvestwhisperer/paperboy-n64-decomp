#include "common.h"
#include "types/object_table.h"
#include "types/game_object.h"
#include "types/object_behavior.h"
#include "types/behavior_state.h"
#include "types/script_cache.h"
#include "types/round_clock.h"
#include "types/group_def.h"
#include "types/path.h"
#include "types/region.h"
#include "types/route.h"
#include "types/gol_world_entity.h"
#include "types/game.h"
#include "src/main/operator_new.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_state.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/script_cache.h"
#include "src/seg2/player.h"
#include "src/seg2/world_object_factory.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Grows the object array by 20 slots.
void ObjectTable::growItems() {
    GameObject** grown = new GameObject*[capacity + 20];
    if (capacity != 0) {
        for (u32 i = 0; i < capacity; i++) {
            grown[i] = items[i];
        }
        if (items != NULL) {
            delete[] items;
        }
    }
    items = grown;
    capacity += 20;
}

// Every object but the first: vfunc37.
void ObjectTable::func_800EB57C() {
    for (u32 i = 1; i < count; i++) {
        items[i]->prevAnim();
    }
}

// Every object but the first: vfunc36.
void ObjectTable::func_800EB5F0() {
    for (u32 i = 1; i < count; i++) {
        items[i]->nextAnim();
    }
}

ObjectTable::~ObjectTable() {
}

ObjectTable::ObjectTable() {
    items = NULL;
    capacity = 0;
    count = 0;
    unk18 = NULL;
}

GameObject* ObjectTable::getItem(u32 i) {
    return items[i];
}

u32 ObjectTable::getCount() {
    return count;
}

void ObjectTable::clearItems() {
    unk18 = NULL;
    count = 0;
    capacity = 0;
}

void ObjectTable::draw() {
}

void ObjectTable::endSlowMotion() {
}

// Every object: vfunc41(arg, 1/6).
void ObjectTable::slowAll(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        items[i]->freeze(arg, 1.0f / 6.0f);
    }
}

// Whether a sphere at `pos` touches one of radius 75 around the player.
s32 ObjectTable::touchesPlayer(Vec3f* pos, f32 radius) {
    Vec3f playerPos;
    GolWorldEntity player;
    // The player (gPlayer) is a GolWorldEntity at offset 0; game.h does not say so yet.
    ((GolWorldEntity*)gPlayer)->getCenter(&playerPos);
    player.placeAt(&playerPos);
    player.setRadius(75.0f);
    GolWorldEntity sphere;
    sphere.placeAt(pos);
    sphere.setRadius(radius);
    return player.overlaps(&sphere);
}

void ObjectTable::func_800EB834() {
}

void ObjectTable::bindWorld() {
    unk18 = gWorldObjectFactory;
    unk1C = gCameraRig;
}

void ObjectTable::startObjects() {
}

// Frees every array (the script arrays belong to the cache) and zeroes the counts.
void ObjectBehavior::freeAll() {
    if (varIds != NULL) {
        varIds->clear();
        delete varIds;
    }
    scriptsA = NULL;
    countA = 0;
    if (behaviors != NULL) {
        for (u32 i = 0; i < behaviorCount; i++) {
            behaviors[i].release();
        }
        delete[] behaviors;
    }
    behaviors = NULL;
    behaviorCount = 0;
    if (motionStates != NULL) {
        delete[] motionStates;
    }
    motionStates = NULL;
    motionStateCount = 0;
    scriptsB = NULL;
    countB = 0;
    if (effectNames != NULL) {
        delete[] effectNames;
        effectNames = NULL;
    }
    if (varCount != 0) {
        if (varValues != NULL) {
            delete[] varValues;
        }
        if (varNames != NULL) {
            delete[] varNames;
        }
        varCount = 0;
    }
    if (timers != NULL) {
        delete[] timers;
    }
    timers = NULL;
    timerCount = 0;
    for (u32 i = 0; i < groupCount; i++) {
        groups[i].freeData();
    }
    if (groups != NULL) {
        delete[] groups;
    }
    groups = NULL;
    groupCount = 0;
    if (paths != NULL) {
        delete[] paths;
    }
    paths = NULL;
    pathCount = 0;
    if (regions != NULL) {
        for (u32 i = 0; i < regionCount; i++) {
            regions[i].release();
        }
        delete[] regions;
    }
}

// The array setters below allocate from seg3's heap while it is free (gSeg3HeapId), else from
// the current heap.
void ObjectBehavior::allocRegions(u32 count) {
    regionCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            regions = new Region[count];
            Heap_PopId();
        }
        if (regions == NULL) {
            regions = new Region[count];
        }
    }
}

void ObjectBehavior::makeVariableSet() {
    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        varIds = new ByteSet;
        Heap_PopId();
    }
    if (varIds == NULL) {
        varIds = new ByteSet;
    }
}

void ObjectBehavior::allocTimers(u32 count) {
    timerCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            timers = new TimedEvent[count];
            Heap_PopId();
        }
        if (timers == NULL) {
            timers = new TimedEvent[count];
        }
    }
}

void ObjectBehavior::allocExpressions(u32 count) {
    countB = count;
    if (count != 0) {
        scriptsB = gScriptCache->getExpressions(name, count);
    }
}

void ObjectBehavior::allocPaths(u32 count) {
    pathCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            paths = new Path[count];
            Heap_PopId();
        }
        if (paths == NULL) {
            paths = new Path[count];
        }
    }
}

void ObjectBehavior::allocGroups(u32 count) {
    groupCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            groups = new GroupDef[count];
            Heap_PopId();
        }
        if (groups == NULL) {
            groups = new GroupDef[count];
        }
    }
}

void ObjectBehavior::allocMotionStates(u32 count) {
    motionStateCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            motionStates = new u8[count];
            Heap_PopId();
        }
        if (motionStates == NULL) {
            motionStates = new u8[count];
        }
    }
}

void ObjectBehavior::allocBehaviorStates(u32 count) {
    behaviorCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            behaviors = new BehaviorState[count];
            Heap_PopId();
        }
        if (behaviors == NULL) {
            behaviors = new BehaviorState[count];
        }
    }
}

void ObjectBehavior::allocTriggerScripts(u32 count) {
    countA = count;
    if (count != 0) {
        scriptsA = gScriptCache->getTriggerScripts(name, count);
    }
}

void ObjectBehavior::allocVariables(u32 count) {
    varCount = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            varNames = new s32[count];
            Heap_PopId();
        }
        if (varNames == NULL) {
            varNames = new s32[count];
        }
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            varValues = new s32[count];
            Heap_PopId();
        }
        if (varValues == NULL) {
            varValues = new s32[count];
        }
    }
}

GroupDef* ObjectBehavior::getGroup(s32 i) {
    return &groups[i];
}

s32 ObjectBehavior::getVariableKey(s32 i) {
    return varValues[i];
}

s32 ObjectBehavior::getVariableValue(s32 i) {
    return varNames[i];
}

Region* ObjectBehavior::getRegion(s32 i) {
    return &regions[i];
}

Path* ObjectBehavior::getPath(s32 i) {
    return &paths[i];
}

s32 ObjectBehavior::getBehaviorToken(s32 i) {
    if (behaviors != NULL) {
        return behaviors[i].unk8;
    }
    return 0x27;
}

s32 ObjectBehavior::findVariable(s32 value) {
    return varIds->contains(value);
}

u8 ObjectBehavior::findVariableIndex(s32 value) {
    return (u8)varIds->indexOf(value); // the cast masks; a u8 return type alone does not
}

s32 ObjectBehavior::getBehaviorId(s32 i) {
    return behaviors[i].unk0;
}

BehaviorState* ObjectBehavior::getBehaviorState(s32 i) {
    return &behaviors[i];
}

CompiledScript* ObjectBehavior::getExpression(s32 i) {
    return &scriptsB[i];
}

// The script of a token, NULL if none.
CompiledScript* ObjectBehavior::findTriggerScript(s32 token) {
    CompiledScript* script = scriptsA;
    u32 i = 0;
    while (i < countA) {
        s32 t = script->event;
        i++;
        if (t == token) {
            return script;
        }
        script++;
    }
    return NULL;
}

ObjectBehavior::~ObjectBehavior() {
}

ObjectBehavior::ObjectBehavior() {
    scriptsA = NULL;
    scriptsB = NULL;
    behaviors = NULL;
    groups = NULL;
    paths = NULL;
    regions = NULL;
    varIds = NULL;
    varValues = NULL;
    varNames = NULL;
    timerCount = 0;
    timers = NULL;
    motionStates = NULL;
    countA = 0;
    countB = 0;
    behaviorCount = 0;
    varCount = 0;
    motionStateCount = 0;
    groupCount = 0;
    pathCount = 0;
    regionCount = 0;
    effectCount = 0;
    effectNames = NULL;
}

CompiledScript* ObjectBehavior::getTriggerScript(s32 i) {
    return &scriptsA[i];
}

void ObjectBehavior::setScripts(CompiledScript* a, BehaviorState* b, u32 countA, u32 count8) {
    scriptsA = a;
    behaviors = b;
    this->countA = countA;
    this->behaviorCount = count8;
}

void ObjectBehavior::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}
