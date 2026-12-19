#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"

class GameObject;
class ScriptedObject;
class LevelSlotFlags;

// A key of a house (0xC bytes): the name of an object description and the unk64 of the object
// of it that belongs to the house.
struct HouseKey {
    /* 0x0 */ char name[8];
    /* 0x8 */ s32 value;
};
SIZE_ASSERT(HouseKey, 0xC);

// A 0x54-byte slot of route's owner (gRoute): a house of the route. Its round objects
// point at it (ScriptedObject::slot) and up to two more register in `objs`.
struct House {
    /* 0x00 */ s32 subscriber;
    /* 0x04 */ s32 delivered;
    /* 0x08 */ s32 bonus;        // the paper went in (house's perfect)
    /* 0x0C */ s32 damaged;
    /* 0x10 */ s32 inUse;
    /* 0x14 */ Vec3f unk14;
    /* 0x20 */ u32 objCountA;
    /* 0x24 */ u32 objCapA;      // grows by 20
    /* 0x28 */ ScriptedObject** objsA;
    /* 0x2C */ u32 objCountB;
    /* 0x30 */ u32 objCapB;
    /* 0x34 */ ScriptedObject** objsB;
    /* 0x38 */ u32 keyCount;
    /* 0x3C */ u32 keyCap;
    /* 0x40 */ HouseKey* keys;
    /* 0x44 */ char* name;
    /* 0x48 */ GameObject* objs[2];
    /* 0x50 */ u32 objCount;

    House();
    ~House();
    void addObject(ScriptedObject* obj);
    void addChild(ScriptedObject* obj);
    void deliver();
    void perfect(f32 dist);
    void hideNotToday();
    void playSound(s32 id);
    void playBankSound(s32 id);
    s32 hasKey(const char* name, s32 value);
    s32 isShownToday(s32 f);
    s32 isShownOnDay(s32 f);
    s32 isHouseObject(ScriptedObject* obj);
    void setName(const char* name);
    ScriptedObject* getObject(s32 i);
    void setSubscriber(u32 sub);
    void bigStunt();
    void stunt();
    void damage();
    void playPlayerSound();
    s32 getRank(s32 pct);
    void setObjectsVar(s32 key, s8 value);
    void sendEvent(s32 key);
    void applyMaterials();
    void clear();
    void removeChild(ScriptedObject* obj);
    void addKey(const char* name, s32 value);
    void removeObject(ScriptedObject* obj);
    void freeLists();
    void joinObjects();
    void func_800F6974() asm("func_800F6974");
};
SIZE_ASSERT(House, 0x54);

// The route (route; its one instance is gRoute): 32 houses, `count` of them on the
// route in `order`, and the counts and delivery percentages made from them.
struct Route {
    /* 0x000 */ u8 count;
    /* 0x004 */ House houses[32];
    /* 0xA84 */ House* order[32];
    /* 0xB04 */ u8 total;
    /* 0xB05 */ u8 subscribers;
    /* 0xB06 */ u8 delivered;
    /* 0xB07 */ u8 deliveredSubs;
    /* 0xB08 */ s8 thresholds[5]; // [0..3]: subscribers gained at the end for these percentages; [4] defaults to 1
    /* 0xB10 */ s32 mode;
    /* 0xB14 */ s32 subPct;       // delivered subscribers, percent
    /* 0xB18 */ s32 pct;          // subscribers, percent of the houses
    /* 0xB1C */ s32 damagedCount;
    /* 0xB20 */ s32 dirty;
    /* 0xB24 */ s32 finished;

    Route();
    ~Route();
    void updateStats();
    void restoreSaved(u8 n, LevelSlotFlags* save);
    void finish(s32 unused);
    void setThreshold(s32 i, u8 value) asm("setThreshold__5RoutelSc");
    s8 getThreshold(s32 i);
    u32 indexOf(House* house);
    House* findHouse(const char* name, s32 value);
    void addSubscriber();
    s32 hasSubscriber();
    void hideNotToday();
    void subscribeFirst(u8 n);
    void saveSubscriptions(LevelSlotFlags* save);
    void loadSubscriptions(LevelSlotFlags* save);
    void statsFromSave(s32 unused, LevelSlotFlags* save);
    void initFromSave(LevelSlotFlags* save, s32 level);
    void leaveHouse(ScriptedObject* obj);
    void attachChild(House* house, GameObject* obj);
    void attachObject(House* house, ScriptedObject* obj);
    House* addHouse();
    House* getHouse(u8 i);
    void removeHouse(House* house);
    u8 getCount();
    void clear();
    void joinAll();
    void load(const char* name);
};
SIZE_ASSERT(Route, 0xB28);

// A set of bytes (route; the `.OBB` holders' unk18, object_table).
struct ByteSet {
    /* 0x0 */ u8 count;
    /* 0x4 */ s8* items;

    ByteSet();
    ~ByteSet();
    void clear();
    s32 contains(s32 v); // object_table passes its s32 on unchanged
    s32 indexOf(s32 v);
    void setAt(s32 v, s8 i);
    void alloc(s32 n);
};
SIZE_ASSERT(ByteSet, 0x8);

#endif
