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

Route* gRoute = NULL;

static inline LevelSlotFlags_Slot* slotsOf(LevelSlotFlags* save) {
    return save->slots;
}

Route::Route() : count(0) {
    mode = 0;
    damagedCount = 0;
    dirty = 1;
    finished = 0;
    gRoute = this;
    thresholds[0] = 3;
    thresholds[1] = 2;
    thresholds[2] = 1;
    thresholds[3] = 0;
    thresholds[4] = 1;
}

Route::~Route() {
    gRoute = NULL;
}

// Reads the houses of the level `name` (`levels\<name>.scb`).
void Route::load(const char* name) {
    char base[0x10];
    for (u32 i = 0; i < 32; i++) {
        houses[i].init();
    }
    Name8_ToString(base, name);
    char path[0x20] = "levels\\";
    strcat(path, base);
    strcat(path, ".scb");
    Scb_Read(path);
}
#if defined(VERSION_US)
RODATA_JUNK("0x0F, 0x9A, 0x84");
#else
RODATA_JUNK("0x0F, 0xE2, 0xEB");
#endif

// Joins the houses' objects, then hides those not shown today.
void Route::joinAll() {
    for (u32 i = 0; i < count; i++) {
        House* h = getHouse(i);
        h->joinObjects();
    }
    hideNotToday();
}

void Route::clear() {
    for (u32 i = 0; i < 32; i++) {
        houses[i].freeLists();
    }
    count = 0;
}

u8 Route::getCount() {
    return count;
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

// House `i` of the route (the first if out of range).
House* Route::getHouse(u8 i) {
    if (i >= count) {
        i = 0;
    }
    return order[i];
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

void Route::initFromSave(LevelSlotFlags* save, s32 level) {
    if (save->saved == 0) {
        restoreSaved(gLevelTable->levels[level]->getStartSubscribers(), save);
    }
}

// Counts like updateStats from saved data.
void Route::statsFromSave(s32 unused, LevelSlotFlags* save) {
    delivered = 0;
    damagedCount = 0;
    subscribers = 0;
    deliveredSubs = 0;
    total = 0;
    if (save->saved != 0) {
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

// Counts the houses (subscribers, delivered, damaged) and the delivery percentages when
// anything changed, until the route is finished.
void Route::updateStats() {
    if (dirty != 0 && finished == 0) {
        u32 n = getCount();
        delivered = 0;
        damagedCount = 0;
        subscribers = 0;
        deliveredSubs = 0;
        total = 0;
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

// Counts like updateStats from saved data (`save[0]` set), then marks `n` saved houses
// subscribed in gRouteMap's table.
void Route::restoreSaved(u8 n, LevelSlotFlags* save) {
    statsFromSave(n, save);
    u32 i = 0;
    u32 m = gRouteMap->count;
    LevelSlotFlags_Slot* slot;
    LevelSlotFlags_Slot* slots = save->slots;
    for (; i < n && i < m; i++) {
        slot = &slots[i];
        slot->subscribed = 1;
    }
    gRouteMap->shownCount = n;
    for (i = 0; i < m; i++) {
        slot = &slots[i];
    }
}

// Loads the houses' subscriptions (none saved: the level's first ones).
void Route::loadSubscriptions(LevelSlotFlags* save) {
    updateStats();
    if (save->saved == 0) {
        subscribeFirst(gLevelTable->levels[gGameSubContext->levelIndex]->getStartSubscribers());
        return;
    }
    u32 i;
    LevelSlotFlags_Slot* slot;
    for (i = 0, slot = save->slots; i < count; i++) {
        s32 subscribed = slot++->subscribed;
        order[i]->setSubscriber(subscribed);
    }
}

// Saves the houses' subscriptions (save slot i's `subscribed`; `used` marks the slot).
void Route::saveSubscriptions(LevelSlotFlags* save) {
    updateStats();
    for (u32 i = 0; i < count; i++) {
        slotsOf(save)[i].subscribed = getHouse(i)->subscriber;
        slotsOf(save)[i].used = 1;
    }
    s32 r = gGameSubContext->getNextState();
    if (r == 1) {
        save->saved = r;
    }
}

// The end of the route: subscribers are added for good percentages (by the thresholds), and
// at least one house stays a subscriber's.
void Route::finish(s32 unused) {
    updateStats();
    finished = 1;
    gGameSubContext->subscribersGained = 0;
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

// Makes the first `n` houses subscribers'.
void Route::subscribeFirst(u8 n) {
    updateStats();
    u32 i;
    for (i = 0; i < n && i < count; i++) {
        getHouse(i)->setSubscriber(1);
    }
    for (i = 0; i < count; i++) {
        getHouse(i);
    }
}

// Hides the objects not shown today, house by house.
void Route::hideNotToday() {
    for (u32 i = 0; i < count; i++) {
        getHouse(i)->hideNotToday();
    }
}

// Whether any house is a subscriber's.
s32 Route::hasSubscriber() {
    for (u32 i = 0; i < count; i++) {
        if (getHouse(i)->subscriber != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Makes the first house that is not a subscriber's one.
void Route::addSubscriber() {
    GameSubContext* sub = gGameSubContext;
    for (u32 i = 0; i < count; i++) {
        House* h = getHouse(i);
        if (h->subscriber == 0) {
            h->setSubscriber(1);
            sub->subscribersGained++;
            return;
        }
    }
}

// The house with the key `name` = `value`.
House* Route::findHouse(const char* name, s32 value) {
    for (u32 i = 0; i < count; i++) {
        House* h = getHouse(i);
        if (h->hasKey(name, value) != 0) {
            return h;
        }
    }
    return NULL;
}

// The index of `house` on the route (-1 for none).
u32 Route::indexOf(House* house) {
    u32 i = -1;
    if (house != NULL) {
        for (i = 0; i < count; i++) {
            if (getHouse(i) == house) {
                return i;
            }
        }
    }
    return i;
}

s8 Route::getThreshold(s32 i) {
    return thresholds[i];
}

void Route::setThreshold(s32 i, u8 value) {
    thresholds[i] = value;
}
