#include "common.h"
#include "types/route.h"
#include "types/object_desc_db.h"
#include "types/scripted_object.h"
#include "types/level_table.h"
#include "types/game.h"
#include "src/main/name_utils.h"
#include "src/seg2/pgb_scb_reader.h"
#include "src/seg2/level_table.h"
#include "src/seg2/route_map.h"
#include "src/seg2/player.h"
#include "src/seg2/route.h"
#include "PR/os_libc.h"
#include "ids/tokens/obb.h"

// The index of `house` on the route.
u8 Route_HouseIndex(House* house) {
    return gRoute->indexOf(house) & 0xFF;
}

// Whether the house has the key `name` with value `value`.
s32 House::hasKey(const char* name, s32 value) {
    for (u32 i = 0; i < keyCount; i++) {
        HouseKey* key = &keys[i];
        if (key->value == value && Name8_ICompare(name, key->name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether an object with the day flags `f` is shown at this house: 1/2/4 at a subscriber's,
// 0x10/0x20 at the others.
#ifdef NON_MATCHING
s32 House::isShownToday(s32 f) {  // differs: the subscriber word's register
    s32 sub = subscriber;
    s32 other = sub == 0;
    s32 shown;
    if (sub && (f & 1)) {
        shown = TRUE;
    } else if (other && (f & 0x10)) {
        shown = TRUE;
    } else if (sub && (f & 2)) {
        shown = TRUE;
    } else if (other && (f & 0x20)) {
        shown = TRUE;
    } else if (sub && (f & 4)) {
        shown = TRUE;
    } else {
        shown = FALSE;
        if (other) {
            shown = (f & 0x20) != 0;
        }
    }
    return shown;
}
#else
INCLUDE_ASM("src/seg2/route", isShownToday__5Housel);
#endif

s32 House::isShownOnDay(s32 f) {
    s32 sub = subscriber;
    s32 other = sub == 0;
    if (sub && (f & 1)) {
        return TRUE;
    }
    if (other && (f & 0x10)) {
        return TRUE;
    }
    if (sub && (f & 2)) {
        return TRUE;
    }
    if (other && (f & 0x20)) {
        return TRUE;
    }
    if (sub && (f & 4)) {
        return TRUE;
    }
    if (other && (f & 0x20)) {
        return TRUE;
    }
    return FALSE;
}

// Whether `obj` is the house's first object (the house itself).
s32 House::isHouseObject(ScriptedObject* obj) {
    return objsA[0] == obj;
}

void House::setName(const char* name) {
    if (this->name != NULL) {
        delete[] this->name;
        this->name = NULL;
    }
    if (name != NULL && *name != '\0') {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
    }
}

ScriptedObject* House::getObject(s32 i) {
    return objsA[i];
}

// Makes the house a subscriber's or not; its objects' variable 0x31 follows.
#ifdef NON_MATCHING
void House::setSubscriber(u32 sub) {  // differs: the variable's value: the ROM keeps the s8 of sub != 0 differently
    subscriber = sub;
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        if (o->script != NULL && o->hasVar(OBB_VAR_SUBSCRIBING) != 0) {
            o->setVar(OBB_VAR_SUBSCRIBING, (s8)(sub != 0));
        }
    }
    gRoute->dirty = 1;
}
#else
INCLUDE_ASM("src/seg2/route", setSubscriber__5HouseUl);
#endif

// Message 0x4D to the house's objects.
void House::bigStunt() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(0x4D);
    }
}

// Message 0x4C to the house's objects.
void House::stunt() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(0x4C);
    }
}

// A subscriber's house damaged (once): the player's vfunc43 0x29, message 0x49.
void House::damage() {
    Route* route = gRoute;
    if (subscriber != 0 && damaged == 0) {
        gPlayer->playBankSound(0x29);
        route->dirty = 1;
        for (u32 i = 0; i < objCountA; i++) {
            ScriptedObject* o = objsA[i];
            o->signal(0x49);
        }
        damaged = 1;
    }
}

// The player's sound 0xF0.
void House::playPlayerSound() {
    gPlayer->playSound(0xF0);
}

// The house's rank for a score of `pct` percent: 0..2 for a subscriber, 0..1 otherwise.
#ifdef NON_MATCHING
s32 House::getRank(s32 pct) {  // differs: branch layout of the two ranks
    if (subscriber != 0) {
        s32 r = pct / 33;
        if (r >= 3) {
            r = 2;
        }
        return r;
    }
    return pct >= 51;
}
#else
INCLUDE_ASM("src/seg2/route", getRank__5Housel);
#endif

// Sets variable `key` of the house's objects to `value`.
void House::setObjectsVar(s32 key, s8 value) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        if (o->script != NULL && o->hasVar(key) != 0) {
            o->setVar(key, value);
        }
    }
}

// Message `key` to the house's objects.
void House::sendEvent(s32 key) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(key);
    }
}

void House::applyMaterials() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->applyHouseMaterials();
    }
}

// Empties the house: its objects leave it, its keys go.
void House::clear() {
    inUse = 0;
    gRoute->dirty = 1;
    for (u32 i = 0; i < objCountA; i++) {
        objsA[i]->setHouse(NULL);
    }
    objCountA = 0;
    for (u32 j = 0; j < objCountB; j++) {
        objsB[j]->setHouse(NULL);
    }
    objCountB = 0;
    keyCount = 0;
}

// Takes `obj` out of the second list.
#ifdef NON_MATCHING
void House::removeChild(ScriptedObject* obj) {  // differs: the search loop's layout (0x10 bytes shorter)
    gRoute->dirty = 1;
    for (u32 i = 0; i < objCountB; i++) {
        ScriptedObject** p = &objsB[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountB - i - 1) * sizeof(ScriptedObject*));
            obj->setHouse(NULL);
            objCountB--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route", removeChild__5HouseP14ScriptedObject);
#endif

// Adds the key `name` = `value` (grown by 20).
void House::addKey(const char* name, s32 value) {
    if (keyCount == keyCap) {
        HouseKey* grown = new HouseKey[keyCount + 20];
        if (keyCap != 0) {
            memcpy(grown, keys, keyCap);
            if (keys != NULL) {
                delete[] keys;
            }
        }
        keys = grown;
        keyCap += 20;
    }
    Name8_ToBaseName(keys[keyCount].name, name);
    keys[keyCount].value = value;
    keyCount++;
}

// Takes `obj` out of the first list (after the house itself).
#ifdef NON_MATCHING
void House::removeObject(ScriptedObject* obj) {  // differs: the search loop's layout (0x18 bytes shorter)
    gRoute->dirty = 1;
    for (u32 i = 1; i < objCountA; i++) {
        ScriptedObject** p = &objsA[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountA - i - 1) * sizeof(ScriptedObject*));
            objCountA--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route", removeObject__5HouseP14ScriptedObject);
#endif

void House::freeLists() {
    if (objCapA != 0) {
        ScriptedObject** p = objsA;
        objCountA = 0;
        objCapA = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (objCapB != 0) {
        ScriptedObject** p = objsB;
        objCountB = 0;
        objCapB = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (keyCap != 0) {
        HouseKey* p = keys;
        keyCount = 0;
        keyCap = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
}

// Joins the objects its keys name (child objects, flag 0x20) and sets its objects up.
#ifdef NON_MATCHING
void House::joinObjects() {  // differs: one instruction scheduled differently
    Route* route = gRoute;
    ObjectDescDb* db = gObjectDescDb;
    for (u32 i = 0; i < keyCount; i++) {
        HouseKey* key = &keys[i];
        GameObject* o = db->findObject(key->name, key->value);
        if (o != NULL && ((o->flags >> 5) & 1)) {
            route->attachObject(this, (ScriptedObject*)o);
        }
    }
    setSubscriber(subscriber);
    setObjectsVar(0x2C, 0x4B);
    setObjectsVar(0x4B, 1);
}
#else
INCLUDE_ASM("src/seg2/route", joinObjects__5House);
#endif

void House::func_800F6974() {
}

House::~House() {
    if (name != NULL) {
        delete[] name;
    }
}

House::House() {
    subscriber = 0;
    delivered = 0;
    bonus = 0;
    damaged = 0;
    inUse = 0;
    objCountA = 0;
    objCapA = 0;
    objsA = NULL;
    objCountB = 0;
    objCapB = 0;
    objsB = NULL;
    keyCount = 0;
    keyCap = 0;
    keys = NULL;
    name = NULL;
    objCount = 0;
    for (u32 i = 0; i < 2; i++) {
        objs[i] = NULL;
    }
}

// getHouse, inlined into the route's loops.
static inline House* houseAt(Route* route, u32 i) {
    u8 k = i;
    if (k >= route->count) {
        k = 0;
    }
    return route->order[k];
}

// Counts the houses (subscribers, delivered, damaged) and the delivery percentages when
// anything changed, until the route is finished.
#ifdef NON_MATCHING
void Route::updateStats() {  // differs: the order of the counters' stores
    if (dirty != 0 && finished == 0) {
        u32 n = count;
        damagedCount = 0;
        total = 0;
        subscribers = 0;
        delivered = 0;
        deliveredSubs = 0;
        for (u32 i = 0; i < n; i++) {
            House* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
        dirty = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/route", updateStats__5Route);
#endif

// Counts like updateStats from saved data (`save[0]` set), then marks `n` saved houses
// subscribed in gRouteMap's table.
#ifdef NON_MATCHING
void Route::restoreSaved(u8 n, LevelSlotFlags* save) {  // differs: the save-table loop and the empty count loop
    damagedCount = 0;
    total = 0;
    subscribers = 0;
    delivered = 0;
    deliveredSubs = 0;
    if (save->unk0 != 0) {
        u32 c = count;
        for (u32 i = 0; i < c; i++) {
            House* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
    }
    u32 m = gRouteMap->pad0[0x2C];
    for (u32 j = 0; j < n && j < m; j++) {
        save->slots[j].unkBit30 = 1;
    }
    *(s32*)&gRouteMap->pad64[0x63C - 0x64] = n;
    for (u32 k = 1; k < m; k++) {
    }
}
#else
INCLUDE_ASM("src/seg2/route", restoreSaved__5RouteUcP14LevelSlotFlags);
#endif

// The end of the route: subscribers are added for good percentages (by the thresholds), and
// at least one house stays a subscriber's.
void Route::finish() {
    updateStats();
    finished = 1;
    gGameSubContext->unkF4 = 0;
    if ((u32)pct < 100) {
        if (mode != 0) {
            s8 p = pct;
            if (p >= thresholds[0]) {
                addSubscriber();
                if (p >= thresholds[1]) {
                    addSubscriber();
                    if (p >= thresholds[2]) {
                        addSubscriber();
                        if (p >= thresholds[3]) {
                            addSubscriber();
                        }
                    }
                }
            }
        } else {
            updateStats();
            s32 subs = subscribers;
            updateStats();
            s8 lost = subs - deliveredSubs;
            if (thresholds[0] >= lost) {
                addSubscriber();
                if (thresholds[1] >= lost) {
                    addSubscriber();
                    if (thresholds[2] >= lost) {
                        addSubscriber();
                        if (thresholds[3] >= lost) {
                            addSubscriber();
                        }
                    }
                }
            }
        }
    }
    if (hasSubscriber() == 0) {
        addSubscriber();
    }
}

void Route::setThreshold(s32 i, s8 value) {
    thresholds[i] = value;
}

s8 Route::getThreshold(s32 i) {
    return thresholds[i];
}

// The index of `house` on the route (-1 for none).
#ifdef NON_MATCHING
u32 Route::indexOf(House* house) {  // differs: the index register at the return
    u32 i = -1;
    if (house != NULL) {
        for (i = 0; i < count; i++) {
            if (houseAt(this, i) == house) {
                break;
            }
        }
    }
    return i;
}
#else
INCLUDE_ASM("src/seg2/route", indexOf__5RouteP5House);
#endif

// The house with the key `name` = `value`.
House* Route::findHouse(const char* name, s32 value) {
    for (u32 i = 0; i < count; i++) {
        House* h = houseAt(this, i);
        if (h->hasKey(name, value) != 0) {
            return h;
        }
    }
    return NULL;
}

// Makes the first house that is not a subscriber's one.
void Route::addSubscriber() {
    GameSubContext* sub = gGameSubContext;
    for (u32 i = 0; i < count; i++) {
        House* h = houseAt(this, i);
        if (h->subscriber == 0) {
            h->setSubscriber(1);
            sub->unkF4++;
            return;
        }
    }
}

// Whether any house is a subscriber's.
s32 Route::hasSubscriber() {
    for (u32 i = 0; i < count; i++) {
        if (houseAt(this, i)->subscriber != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Hides the objects not shown today, house by house.
void Route::hideNotToday() {
    for (u32 i = 0; i < count; i++) {
        houseAt(this, i)->hideNotToday();
    }
}

// Makes the first `n` houses subscribers'.
#ifdef NON_MATCHING
void Route::subscribeFirst(u8 n) {  // differs: the empty loop after the subscriptions
    updateStats();
    for (u32 i = 0; i < n && i < count; i++) {
        houseAt(this, i)->setSubscriber(1);
    }
    for (u32 j = 0; j < count; j++) {
    }
}
#else
INCLUDE_ASM("src/seg2/route", subscribeFirst__5RouteUc);
#endif

// Saves the houses' subscriptions (save slot i's unkBit30; unkBit31 marks the slot).
#ifdef NON_MATCHING
void Route::saveSubscriptions(LevelSlotFlags* save) {  // differs: the save words' bit packing
    updateStats();
    for (u32 i = 0; i < count; i++) {
        save->slots[i].unkBit30 = getHouse(i)->subscriber;
        save->slots[i].unkBit31 = 1;
    }
    s32 r = gGameSubContext->getNextState();
    if (r == 1) {
        save->unk0 = r;
    }
}
#else
INCLUDE_ASM("src/seg2/route", saveSubscriptions__5RouteP14LevelSlotFlags);
#endif

// Loads the houses' subscriptions (none saved: the level's first ones).
#ifdef NON_MATCHING
void Route::loadSubscriptions(LevelSlotFlags* save) {  // differs: the load loop's pointers
    updateStats();
    if (save->unk0 == 0) {
        subscribeFirst(gLevelTable->levels[gGameSubContext->levelIndex]->getStartSubscribers());
        return;
    }
    LevelSlotFlags_Slot* p = save->slots;
    House** h = order;
    for (u32 i = 0; i < count; i++) {
        h[i]->setSubscriber(p++->unkBit30);
    }
}
#else
INCLUDE_ASM("src/seg2/route", loadSubscriptions__5RouteP14LevelSlotFlags);
#endif

// Counts like updateStats from saved data.
#ifdef NON_MATCHING
void Route::statsFromSave(s32 unused, LevelSlotFlags* save) {  // differs: the order of the counters' stores
    damagedCount = 0;
    total = 0;
    subscribers = 0;
    delivered = 0;
    deliveredSubs = 0;
    if (save->unk0 != 0) {
        u32 n = count;
        for (u32 i = 0; i < n; i++) {
            House* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route", statsFromSave__5RoutelP14LevelSlotFlags);
#endif

void Route::initFromSave(LevelSlotFlags* save, s32 level) {
    if (save->unk0 == 0) {
        restoreSaved(gLevelTable->levels[level]->getStartSubscribers(), save);
    }
}

// `obj` leaves its house; the house's own object takes the house off the route.
void Route::leaveHouse(ScriptedObject* obj) {
    House* h = obj->getHouse();
    if (h != NULL) {
        if (h->isHouseObject(obj) != 0) {
            h->clear();
            h->inUse = 0;
            s32 n = count;
            for (s32 i = 0; i < n; i++) {
                if (order[i] == h) {
                    memcpy(&order[i], &order[i + 1], (n - i - 1) * sizeof(House*));
                    break;
                }
            }
            dirty = 1;
            count--;
            return;
        }
        h->removeObject(obj);
    }
}

// Puts `obj` in `house`'s second list, or takes it out of its house's.
void Route::attachChild(House* house, GameObject* obj) {
    if (house != NULL) {
        house->addChild((ScriptedObject*)obj);
        return;
    }
    House* h = ((ScriptedObject*)obj)->getHouse();
    if (h != NULL) {
        h->removeChild((ScriptedObject*)obj);
    }
}

// Puts `obj` in `house`'s first list, or takes it out of its house's.
void Route::attachObject(House* house, ScriptedObject* obj) {
    if (house != NULL) {
        house->addObject(obj);
        return;
    }
    House* h = obj->getHouse();
    if (h != NULL) {
        h->removeObject(obj);
    }
}

// A free house, added to the route.
House* Route::addHouse() {
    dirty = 1;
    for (u32 i = 0; i < 32; i++) {
        if (houses[i].inUse == 0) {
            houses[i].inUse = 1;
            order[count] = &houses[i];
            count++;
            return &houses[i];
        }
    }
    return NULL;
}

// House `i` of the route (the first if out of range).
House* Route::getHouse(u8 i) {
    if (i >= count) {
        i = 0;
    }
    return order[i];
}

// Takes `house` off the route.
void Route::removeHouse(House* house) {
    house->clear();
    house->inUse = 0;
    for (s32 i = 0; i < count; i++) {
        if (order[i] == house) {
            memcpy(&order[i], &order[i + 1], (count - i - 1) * sizeof(House*));
            break;
        }
    }
    dirty = 1;
    count--;
}

u8 Route::getCount() {
    return count;
}

void Route::clear() {
    for (u32 i = 0; i < 32; i++) {
        houses[i].freeLists();
    }
    count = 0;
}

// Joins the houses' objects, then hides those not shown today.
void Route::joinAll() {
    for (u32 i = 0; i < count; i++) {
        House* h = getHouse(i);
        h->joinObjects();
    }
    hideNotToday();
}

// Reads the houses of the level `name` (`levels\<name>.scb`).
#ifdef NON_MATCHING
void Route::load(const char* name) {  // differs: the path buffer's initialisation
    char base[0x10];
    char path[0x20] = "levels\\";
    for (u32 i = 0; i < 32; i++) {
        houses[i].func_800F6974();
    }
    Name8_ToString(base, name);
    strcat(path, base);
    strcat(path, D_800B8B68);
    Scb_Read(path);
}
#else
INCLUDE_ASM("src/seg2/route", load__5RoutePCc);
#endif

INCLUDE_RODATA("src/seg2/route", D_800B8B68);

Route::~Route() {
    gRoute = NULL;
}

#ifdef NON_MATCHING
Route::Route() {  // differs: the houses' construction loop and the stores around it
    count = 0;
    gRoute = this;
    thresholds[0] = 3;
    mode = 0;
    damagedCount = 0;
    dirty = 1;
    finished = 0;
    thresholds[1] = 2;
    thresholds[2] = 1;
    thresholds[3] = 0;
    thresholds[4] = 1;
}
#else
INCLUDE_ASM("src/seg2/route", __5Route);
#endif

ByteSet::~ByteSet() {
}

ByteSet::ByteSet() {
    count = 0;
    items = NULL;
}

void ByteSet::clear() {
    count = 0;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
}

// Whether `v` is in the set.
#ifdef NON_MATCHING
s32 ByteSet::contains(s32 v) {  // differs: the search loop's layout
    for (s32 i = 0; i < count; i++) {
        if (items[i] == v) {
            return TRUE;
        }
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/route", contains__7ByteSetl);
#endif

// The index of `v` (count if absent).
#ifdef NON_MATCHING
s32 ByteSet::indexOf(s32 v) {  // differs: the search loop's layout
    s32 i;
    for (i = 0; i < count; i++) {
        if (items[i] == v) {
            break;
        }
    }
    return i;
}
#else
INCLUDE_ASM("src/seg2/route", indexOf__7ByteSetl);
#endif

void ByteSet::setAt(s8 v, s8 i) {
    items[i] = v;
}

#ifdef NON_MATCHING
void ByteSet::alloc(s32 n) {  // differs: the count's store and the size's mask
    count = n;
    items = new s8[(u8)n];
}
#else
INCLUDE_ASM("src/seg2/route", alloc__7ByteSetl);
#endif
