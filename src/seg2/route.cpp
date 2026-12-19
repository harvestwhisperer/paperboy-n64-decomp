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
