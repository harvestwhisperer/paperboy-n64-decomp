#include "common.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/game_object.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "src/main/operator_new.h"

INCLUDE_RODATA("src/seg2/object_desc", D_800B8770);

void OdbFile::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}

void OdbFile::allocTable() {
    animStates = new TokenList;
}

void OdbFile::allocRecords(u32 count) {
    this->count = count;
    if (count != 0) {
        records = new OdbRecord[count];
    }
}

void OdbFile::release() {
    if (animStates != NULL) {
        animStates->clear();
        delete animStates;
        animStates = NULL;
    }
    if (records != NULL) {
        delete[] records;
        records = NULL;
    }
    count = 0;
}

OdbFile::OdbFile() {
    animStates = NULL;
    records = NULL;
    count = 0;
    name[0] = '\0';
}

// Marks this description and, recursively, the ones it uses.
void ObjectDesc::mark() {
    u32 i = 0;
    if (marked == 0) {
        ObjectDescDb* db = gObjectDescDb;
        marked = 1;
        for (; i < partCount; i++) {
            ObjectDesc* d = db->find(parts[i].name);
            d->mark();
        }
    }
}

// The next object of the list, in turn.
GameObject* ObjectDesc::nextObject() {
    GameObject* obj = NULL;
    if (cur != NULL) {
        obj = cur;
        if (obj->next != NULL) {
            cur = obj->next;
        } else {
            cur = head;
        }
    }
    return obj;
}

void ObjectDesc::removeObject(GameObject* obj) {
    GameObject* prev = NULL;
    if (head != obj) {
        GameObject* p = head;
        do {
            prev = p;
            p = prev->next;
        } while (p != obj);
        prev->next = obj->next;
    } else {
        head = obj->next;
    }
    if (tail == obj) {
        tail = prev;
    }
    count--;
}

void ObjectDesc::addObject(GameObject* obj) {
    if (head == NULL) {
        head = obj;
        tail = obj;
        if (objectClass == 0xE) {
            cur = obj;
        }
    } else {
        tail->next = obj;
        tail = obj;
    }
    obj->next = NULL;
    count++;
    made++;
}

void ObjectDesc::func_800F491C(u8 count) {
    if (count != 0) {
        unk1C = count;
        unk18 = new s32[count];
    }
}

void ObjectDesc::allocParts(s32 count) {
    if (partCount != 0) {
        delete[] parts;
        parts = NULL;
    }
    partCount = count;
    if (count != 0) {
        parts = new OdbRecord[count];
    }
}

void ObjectDesc::setSpawnName(const char* s) {
    Name8_Copy(spawnName, s);
}

void ObjectDesc::setSoundBank(const char* s) {
    Name8_Copy(soundBank, s);
}

void ObjectDesc::setScript(const char* s) {
    Name8_Copy(script, s);
}

// Names the description; resource names not given yet take the name.
#ifdef NON_MATCHING
void ObjectDesc::setName(const char* name) {  // differs: the loop is rotated and its index strength-reduced; the ROM keeps the test at the top
    if (this->name[0] == '\0') {
        Name8_Copy(this->name, name);
        for (s32 i = 0; i < 3; i++) {
            if (names[i][0][0] == '\0') {
                Name8_ToBaseName(names[i][0], this->name);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/object_desc", setName__10ObjectDescPCc);
#endif

void ObjectDesc::func_800F4A8C() {
    if (unk18 != NULL) {
        delete[] unk18;
        unk1C = 0;
    }
}

void ObjectDesc::func_800F4AC4() {
}

ObjectDesc::~ObjectDesc() {
}

#ifdef NON_MATCHING
ObjectDesc::ObjectDesc() {  // differs: the names[] clearing loop: the ROM walks the rows up with a down-counter and each row down
    unk18 = NULL;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    marked = 0;
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 1; j >= 0; j--) {
            names[i][j][0] = '\0';
        }
    }
    unk80 = 1;
    unk8C = 1;
    kind = 0;
    unk60 = 0;
    objectClass = 0;
    unk68 = 0;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk7D = 0;
    passThrough = 0;
    unk88 = 0;
    unk90 = 0;
    spawnCount = 0;
    count = 0;
    made = 0;
    partCount = 0;
    flags = 0;
    brightness = 0;
    points = 0;
    head = NULL;
    tail = NULL;
    cur = NULL;
    parts = NULL;
    name[0] = '\0';
    script[0] = '\0';
    soundBank[0] = '\0';
    spawnName[0] = '\0';
}
#else
INCLUDE_ASM("src/seg2/object_desc", __10ObjectDesc);
#endif
