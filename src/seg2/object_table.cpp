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

INCLUDE_RODATA("src/seg2/object_table", D_800B85A0);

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
    if (unk18 != NULL) {
        unk18->clear();
        delete unk18;
    }
    scriptsA = NULL;
    countA = 0;
    if (unk8 != NULL) {
        for (u32 i = 0; i < count8; i++) {
            unk8[i].release();
        }
        delete[] unk8;
    }
    unk8 = NULL;
    count8 = 0;
    if (unk2C != NULL) {
        delete[] unk2C;
    }
    unk2C = NULL;
    count2C = 0;
    scriptsB = NULL;
    countB = 0;
    if (unk54 != NULL) {
        delete[] unk54;
        unk54 = NULL;
    }
    if (count1C != 0) {
        if (unk1C != NULL) {
            delete[] unk1C;
        }
        if (unk20 != NULL) {
            delete[] unk20;
        }
        count1C = 0;
    }
    if (unk28 != NULL) {
        delete[] unk28;
    }
    unk28 = NULL;
    count28 = 0;
    for (u32 i = 0; i < countC; i++) {
        unkC[i].freeData();
    }
    if (unkC != NULL) {
        delete[] unkC;
    }
    unkC = NULL;
    countC = 0;
    if (unk10 != NULL) {
        delete[] unk10;
    }
    unk10 = NULL;
    count10 = 0;
    if (unk14 != NULL) {
        for (u32 i = 0; i < count14; i++) {
            unk14[i].release();
        }
        delete[] unk14;
    }
}

// The array setters below allocate from seg3's heap while it is free (gSeg3HeapId), else from
// the current heap.
void ObjectBehavior::allocRegions(u32 count) {
    count14 = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk14 = new Region[count];
            Heap_PopId();
        }
        if (unk14 == NULL) {
            unk14 = new Region[count];
        }
    }
}

void ObjectBehavior::makeVariableSet() {
    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        unk18 = new ByteSet;
        Heap_PopId();
    }
    if (unk18 == NULL) {
        unk18 = new ByteSet;
    }
}

void ObjectBehavior::allocTimers(u32 count) {
    count28 = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk28 = new TimedEvent[count];
            Heap_PopId();
        }
        if (unk28 == NULL) {
            unk28 = new TimedEvent[count];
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
    count10 = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk10 = new Path[count];
            Heap_PopId();
        }
        if (unk10 == NULL) {
            unk10 = new Path[count];
        }
    }
}

void ObjectBehavior::allocGroups(u32 count) {
    countC = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unkC = new GroupDef[count];
            Heap_PopId();
        }
        if (unkC == NULL) {
            unkC = new GroupDef[count];
        }
    }
}

void ObjectBehavior::allocMotionStates(u32 count) {
    count2C = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk2C = new u8[count];
            Heap_PopId();
        }
        if (unk2C == NULL) {
            unk2C = new u8[count];
        }
    }
}

void ObjectBehavior::allocBehaviorStates(u32 count) {
    count8 = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk8 = new BehaviorState[count];
            Heap_PopId();
        }
        if (unk8 == NULL) {
            unk8 = new BehaviorState[count];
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
    count1C = count;
    if (count != 0) {
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk20 = new s32[count];
            Heap_PopId();
        }
        if (unk20 == NULL) {
            unk20 = new s32[count];
        }
        if (gSeg3HeapId != 0) {
            Heap_PushId(gSeg3HeapId);
            unk1C = new s32[count];
            Heap_PopId();
        }
        if (unk1C == NULL) {
            unk1C = new s32[count];
        }
    }
}

GroupDef* ObjectBehavior::getGroup(s32 i) {
    return &unkC[i];
}

s32 ObjectBehavior::getVariableKey(s32 i) {
    return unk1C[i];
}

s32 ObjectBehavior::getVariableValue(s32 i) {
    return unk20[i];
}

Region* ObjectBehavior::getRegion(s32 i) {
    return &unk14[i];
}

Path* ObjectBehavior::getPath(s32 i) {
    return &unk10[i];
}

s32 ObjectBehavior::getBehaviorToken(s32 i) {
    if (unk8 != NULL) {
        return unk8[i].unk8;
    }
    return 0x27;
}

s32 ObjectBehavior::findVariable(s32 value) {
    return unk18->contains(value);
}

u8 ObjectBehavior::findVariableIndex(s32 value) {
    return (u8)unk18->indexOf(value); // the cast masks; a u8 return type alone does not
}

s32 ObjectBehavior::getBehaviorId(s32 i) {
    return unk8[i].unk0;
}

BehaviorState* ObjectBehavior::getBehaviorState(s32 i) {
    return &unk8[i];
}

CompiledScript* ObjectBehavior::getExpression(s32 i) {
    return &scriptsB[i];
}

// The script of a token, NULL if none.
CompiledScript* ObjectBehavior::findTriggerScript(s32 token) {
    CompiledScript* script = scriptsA;
    u32 i = 0;
    while (i < countA) {
        s32 t = script->unk0;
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
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
    unk18 = NULL;
    unk1C = NULL;
    unk20 = NULL;
    count28 = 0;
    unk28 = NULL;
    unk2C = NULL;
    countA = 0;
    countB = 0;
    count8 = 0;
    count1C = 0;
    count2C = 0;
    countC = 0;
    count10 = 0;
    count14 = 0;
    unk50 = 0;
    unk54 = NULL;
}

CompiledScript* ObjectBehavior::getTriggerScript(s32 i) {
    return &scriptsA[i];
}

void ObjectBehavior::setScripts(CompiledScript* a, BehaviorState* b, u32 countA, u32 count8) {
    scriptsA = a;
    unk8 = b;
    this->countA = countA;
    this->count8 = count8;
}

void ObjectBehavior::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}
