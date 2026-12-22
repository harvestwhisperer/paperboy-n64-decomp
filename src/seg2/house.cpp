#include "common.h"
#include "types/player.h"
#include "types/route.h"
#include "types/object_desc_db.h"
#include "types/scripted_object.h"
#include "types/round_clock.h"
#include "types/level_table.h"
#include "types/game.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "src/seg2/route.h"
#include "PR/os_libc.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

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

House::~House() {
    if (name != NULL) {
        delete[] name;
    }
}

void House::init() {
}

// Joins the objects its keys name (child objects, flag 0x20) and sets its objects up.
void House::joinObjects() {
    Route* route = gRoute;
    ObjectDescDb* db = gObjectDescDb;
    for (u32 i = 0; i < keyCount; i++) {
        HouseKey* key = &keys[i];
        GameObject* o = db->findObject(key->name, key->value);
        if (o != NULL && o->isInstanced()) {
            route->attachObject(this, (ScriptedObject*)o);
        }
    }
    setSubscriber(subscriber);
    setObjectsVar(0x2C, 0x4B);
    setObjectsVar(0x4B, 1);
}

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

// Takes `obj` out of the first list (after the house itself).
void House::removeObject(ScriptedObject* obj) {
    gRoute->dirty = 1;
    for (u32 i = 1; i < objCountA; i++) {
        if (objsA[i] == obj) {
            memcpy(&objsA[i], &objsA[i + 1], (objCountA - i - 1) * sizeof(ScriptedObject*));
            objCountA--;
            return;
        }
    }
}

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

// Takes `obj` out of the second list.
void House::removeChild(ScriptedObject* obj) {
    gRoute->dirty = 1;
    for (u32 i = 0; i < objCountB; i++) {
        if (objsB[i] == obj) {
            memcpy(&objsB[i], &objsB[i + 1], (objCountB - i - 1) * sizeof(ScriptedObject*));
            obj->setHouse(NULL);
            objCountB--;
            return;
        }
    }
}

// Adds `obj` to the slot's objects, taking it out of its previous slot's (after the first).
void House::addObject(ScriptedObject* obj) {
    gRoute->dirty = 1;
    House* prev = obj->getHouse();
    if (prev != NULL) {
        prev->removeObject(obj);
    }
    if (objCountA == objCapA) {
        ScriptedObject** old = objsA;
        objsA = new ScriptedObject*[objCountA + 20];
        if (old != NULL) {
            memcpy(objsA, old, objCapA * sizeof(ScriptedObject*));
            delete[] old;
        }
        objCapA += 20;
    }
    objsA[objCountA] = obj;
    objCountA++;
    obj->setHouse(this);
}

// Adds `obj` to the slot's second list, taking it out of its previous slot's.
void House::addChild(ScriptedObject* obj) {
    gRoute->dirty = 1;
    House* prev = obj->getHouse();
    if (prev != NULL) {
        prev->removeChild(obj);
    }
    if (objCountB == objCapB) {
        ScriptedObject** old = objsB;
        objsB = new ScriptedObject*[objCountB + 20];
        if (old != NULL) {
            memcpy(objsB, old, objCapB * sizeof(ScriptedObject*));
            delete[] old;
        }
        objCapB += 20;
    }
    objsB[objCountB] = obj;
    objCountB++;
    obj->setHouse(this);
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

void House::applyMaterials() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->applyHouseMaterials();
    }
}

// Message `key` to the house's objects.
void House::sendEvent(s32 key) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(key);
    }
}

// Sets variable `key` of the house's objects to `value`.
void House::setObjectsVar(s32 key, s8 value) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        if (o->script != NULL && o->hasVar(key) != 0) {
            o->setVar(key, value);
        }
    }
}

// The house's rank for a score of `pct` percent: 0..2 for a subscriber, 0..1 otherwise.
s32 House::getRank(s32 pct) {
    if (subscriber != 0) {
        pct = pct / 33;
        if (pct >= 3) {
            pct = 2;
        }
    } else {
        pct = pct >= 51;
    }
    return pct;
}

// The player's sound 0xF0.
void House::playPlayerSound() {
    gPlayer->playSound(0xF0);
}

// A subscriber's house damaged (once): the player's playBankSound 0x29, message 0x49.
void House::damage() {
    Route* route = gRoute;
    if (subscriber != 0 && damaged == 0) {
        gPlayer->playBankSound(0x29);
        route->dirty = 1;
        sendEvent(OBB_EV_Damage);
        damaged = 1;
    }
}

// Message 0x4C to the house's objects.
void House::stunt() {
    sendEvent(OBB_EV_Stunt);
}

// Message 0x4D to the house's objects.
void House::bigStunt() {
    sendEvent(OBB_EV_BigStunt);
}

// A paper delivered to a subscriber's house: "NICE" / "DELIVERY", 250 points, message
// 0x47 to the house's objects and the player, sound 0xAB.
void House::deliver() {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        gPlayer->showText("NICE");
        gLevelTable->score += 250;
        gLevelTable->deliveryScore += 250;
        gRoundClock->addSeconds(gDeliveryTimeBonus);
        gUiManager->setTimeValue(1);
        gPlayer->tricks.showAward("DELIVERY", 250, gDeliveryTimeBonus);
        sendEvent(OBB_EV_Delivery);
        gPlayer->handleEvent(OBB_EV_Delivery);
        gRoute->dirty = 1;
        delivered = 1;
        playSound(S_Delivery);
        applyMaterials();
        gRoundHud->flashCount();
    }
}

// A paper thrown `dist` feet into the house: the distance's text ("PERFECT" up to 30 feet),
// 500 points and the sound of its rank, message 0x48, sound 0xAC.
void House::perfect(f32 dist) {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        char text[24];
        s32 rank;
        if (dist > 30.0f) {
            gPlayer->playSound(0xF0);
        }
        rank = 0;
        if (dist > 90.0f) {
            sprintf(text, "PSYCHO! %d FT.", (s32)dist);
            rank = 10;
        } else if (dist > 80.0f) {
            sprintf(text, "GRAND! %d FT.", (s32)dist);
            rank = 6;
        } else if (dist > 70.0f) {
            sprintf(text, "MASSIVE! %d FT.", (s32)dist);
            rank = 5;
        } else if (dist > 60.0f) {
            sprintf(text, "HUGE! %d FT.", (s32)dist);
            rank = 4;
        } else if (dist > 50.0f) {
            sprintf(text, "WOW! %d FT.", (s32)dist);
            rank = 3;
        } else if (dist > 40.0f) {
            sprintf(text, "BIG! %d FT.", (s32)dist);
            rank = 2;
        } else if (dist > 30.0f) {
            sprintf(text, "LONG! %d FT", (s32)dist);
            rank = 1;
        } else {
            sprintf(text, "PERFECT");
        }
        gPlayer->showText(text);
        gLevelTable->score += 500;
        gLevelTable->deliveryScore += 500;
        gRoundClock->addSeconds(gPerfectTimeBonus + rank);
        gUiManager->setTimeValue(1);
        gPlayer->tricks.showAward("PERFECT", 500, gPerfectTimeBonus + rank);
        sendEvent(OBB_EV_Perfect);
        gPlayer->handleEvent(OBB_EV_Perfect);
        gRoute->dirty = 1;
        delivered = 1;
        bonus = 1;
        playSound(S_Perfect);
        applyMaterials();
        gRoundHud->flashCount();
    }
}

// Makes the house a subscriber's or not; its objects' variable 0x31 follows.
void House::setSubscriber(u32 sub) {
    subscriber = sub;
    setObjectsVar(OBB_VAR_SUBSCRIBING, sub != 0);
    gRoute->dirty = 1;
}

ScriptedObject* House::getObject(s32 i) {
    return objsA[i];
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

// Whether `obj` is the house's first object (the house itself).
s32 House::isHouseObject(ScriptedObject* obj) {
    return objsA[0] == obj;
}

s32 House::isShownOnDay(s32 f) {
    s32 sub = subscriber;
    s32 other = sub == 0;
    if (sub && (f & USE_SUBSCRIBER_1)) {
        return TRUE;
    }
    if (other && (f & USE_OTHER_10)) {
        return TRUE;
    }
    if (sub && (f & USE_SUBSCRIBER_2)) {
        return TRUE;
    }
    if (other && (f & USE_OTHER_20)) {
        return TRUE;
    }
    if (sub && (f & USE_SUBSCRIBER_4)) {
        return TRUE;
    }
    if (other && (f & USE_OTHER_20)) {
        return TRUE;
    }
    return FALSE;
}

// Whether an object with the day flags `f` is shown at this house: USE_SUBSCRIBER_* at a
// subscriber's, USE_OTHER_* at the others.
s32 House::isShownToday(s32 f) {
    s32 sub = subscriber;
    s32 other = sub == 0;
    s32 shown;
    if (sub && (f & USE_SUBSCRIBER_1)) {
        shown = TRUE;
    } else if (other && (f & USE_OTHER_10)) {
        shown = TRUE;
    } else if (sub && (f & USE_SUBSCRIBER_2)) {
        shown = TRUE;
    } else if (other && (f & USE_OTHER_20)) {
        shown = TRUE;
    } else if (sub && (f & USE_SUBSCRIBER_4)) {
        shown = TRUE;
    } else {
        shown = FALSE;
        if (other) {
            u32 bit = f & USE_OTHER_20;
            shown = bit != 0;
        }
    }
    return shown;
}

// Hides the house's objects not shown today: USE_SUBSCRIBER_* and USE_OTHER_* in each object's
// useFlags; the first object's USE_OTHER_* are ignored.
void House::hideNotToday() {
    s32 skip = gGameSubContext->showAllObjects;
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* obj = getObject(i);
        s32 f = obj->useFlags;
        if (i == 0) {
            f &= ~(USE_OTHER_10 | USE_OTHER_20);
        }
        if (skip == 0 && !isShownToday(f)) {
            obj->disappear();
            obj->setPassThrough();
            obj->retire();
        }
    }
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

// The index of `house` on the route.
u8 Route_HouseIndex(House* house) {
    return gRoute->indexOf(house) & 0xFF;
}

void House::playBankSound(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->playBankSound(id);
    }
}

// Plays sound `id` on the objects.
void House::playSound(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->playSound(id);
    }
}
