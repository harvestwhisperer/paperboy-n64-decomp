#include "common.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/game_object.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "src/main/operator_new.h"
#include "ids/objects.h"

// Unused strings of a header's inline function: object names.
static inline s32 isKnownName(const char* name) {
    return strcmp(name, "x") == 0 || strcmp(name, "goPapr") == 0 || strcmp(name, "goAwn") == 0 ||
           strcmp(name, "goAwn2") == 0 || strcmp(name, "goAwn3") == 0 || strcmp(name, "goDor") == 0 ||
           strcmp(name, "goDor2") == 0 || strcmp(name, "goDor3") == 0 || strcmp(name, "goStep") == 0 ||
           strcmp(name, "goStep2") == 0 || strcmp(name, "goStep3") == 0 || strcmp(name, "goWnd") == 0 ||
           strcmp(name, "goWnd2") == 0 || strcmp(name, "soFlwr") == 0 || strcmp(name, "hoFBal") == 0 ||
           strcmp(name, "giQuak") == 0 || strcmp(name, "giTime") == 0 || strcmp(name, "giSpry") == 0 ||
           strcmp(name, "giHome") == 0 || strcmp(name, "giMnst") == 0 || strcmp(name, "giRokt") == 0 ||
           strcmp(name, "giJump") == 0 || strcmp(name, "giCoin") == 0 || strcmp(name, "giBndl") == 0 ||
           strcmp(name, "goMail") == 0 || strcmp(name, "goPorch") == 0 || strcmp(name, "goDor4") == 0 ||
           strcmp(name, "goTDor") == 0 || strcmp(name, "goTWdw") == 0 || strcmp(name, "SOwdwb") == 0 ||
           strcmp(name, "GOtstp") == 0 || strcmp(name, "GOmat") == 0 || strcmp(name, "gotprch") == 0 ||
           strcmp(name, "goEntry") == 0 || strcmp(name, "goEntry2") == 0 || strcmp(name, "goStep4") == 0 ||
           strcmp(name, "dcLife") == 0 || strcmp(name, "waMoos") == 0 || strcmp(name, "waBear") == 0 ||
           strcmp(name, "waRacn") == 0 || strcmp(name, "waFrog") == 0 || strcmp(name, "taChkn") == 0 ||
           strcmp(name, "daPlcn") == 0 || strcmp(name, "soTowl") == 0;
}

inline ObjectDesc_Names::ObjectDesc_Names() {
    for (s32 i = 1; i >= 0; i--) {
        name[i][0] = '\0';
    }
}

// Has the first part no name?
inline s32 ObjectDesc_Names::isEmpty() {
    return name[0][0] == '\0';
}

ObjectDesc::ObjectDesc()
    : unk18(NULL), unk1C(0), ownModel(0), unk24(0), marked(0), kind(0), unk60(0), objectClass(0), unk68(0), unk6C(0),
      mass(0), bumpSpeed(0), slamSpeed(0), unk7C(0), unk7D(0), movable(1), passThrough(0), alwaysActive(0), facePath(1), isTrack(0),
      spawnCount(0), count(0), made(0), partCount(0), flags(0), brightness(0), points(0), head(NULL), tail(NULL),
      cur(NULL), parts(NULL) {
    name[0] = '\0';
    script[0] = '\0';
    soundBank[0] = '\0';
    spawnName[0] = '\0';
}

ObjectDesc::~ObjectDesc() {
}

void ObjectDesc::init() {
}

void ObjectDesc::release() {
    if (unk18 != NULL) {
        delete[] unk18;
        unk1C = 0;
    }
}

// Names the description; resource names not given yet take the name.
void ObjectDesc::setName(const char* name) {
    if (this->name[0] == '\0') {
        Name8_Copy(this->name, name);
        for (s32 i = 0; i < 3; i++) {
            if (names[i].isEmpty()) {
                Name8_ToBaseName(names[i].name[0], this->name);
            }
        }
    }
}

void ObjectDesc::setScript(const char* s) {
    Name8_Copy(script, s);
}

void ObjectDesc::setSoundBank(const char* s) {
    Name8_Copy(soundBank, s);
}

void ObjectDesc::setSpawnName(const char* s) {
    Name8_Copy(spawnName, s);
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

void ObjectDesc::func_800F491C(u8 count) {
    if (count != 0) {
        unk1C = count;
        unk18 = new s32[count];
    }
}

void ObjectDesc::addObject(GameObject* obj) {
    if (head == NULL) {
        head = obj;
        tail = obj;
        if (objectClass == OBJCLASS_NEWSPAPER) {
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

OdbFile::OdbFile() {
    animStates = NULL;
    records = NULL;
    count = 0;
    name[0] = '\0';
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

void OdbFile::allocRecords(u32 count) {
    this->count = count;
    if (count != 0) {
        records = new OdbRecord[count];
    }
}

void OdbFile::allocTable() {
    animStates = new TokenList;
}

void OdbFile::setName(const char* name) {
    Name8_ToBaseName(this->name, name);
}

// The linker filled the rest of the word after the last literal.
#if defined(VERSION_US)
RODATA_JUNK("0x28");
#else
RODATA_JUNK("0x00");
#endif
