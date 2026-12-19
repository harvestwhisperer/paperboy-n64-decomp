#include "common.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "types/game_object.h"
#include "types/game.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/ocb_reader.h"
#include "src/seg2/game_state.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "src/main/operator_new.h"

ObjectDescDb* gObjectDescDb = NULL;

// Adds an empty description (in the heap gSeg3HeapId when there is one) and returns it.
ObjectDesc* ObjectDescDb::add() {
    if (count + 1 >= capacity) {
        ObjectDesc** grown = new ObjectDesc*[capacity + 20];
        if (capacity != 0) {
            memcpy(grown, descs, capacity * sizeof(ObjectDesc*));
            if (descs != NULL) {
                delete[] descs;
            }
        }
        memset(&grown[capacity], 0, 20 * sizeof(ObjectDesc*));
        descs = grown;
        capacity += 20;
    }
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] == NULL) {
            break;
        }
    }
    descs[i] = NULL;
    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        descs[i] = new ObjectDesc;
        Heap_PopId();
    }
    if (descs[i] == NULL) {
        descs[i] = new ObjectDesc;
    }
    descs[i]->index = i;
    count++;
    descs[i]->func_800F4AC4();
    return descs[i];
}

ObjectDescDb::ObjectDescDb() {
    gObjectDescDb = this;
    count = 0;
    capacity = 0;
    descs = NULL;
}

ObjectDescDb::~ObjectDescDb() {
    gObjectDescDb = NULL;
}

// Reads the descriptions `name` from the directory `dir`.
void ObjectDescDb::loadFromDir(const char* dir, const char* name, s32 arg) {
    DirectoryStack* cwd = gDirectoryStack;
    cwd->push(dir);
    Ocb_Read(name, arg);
    cwd->pop();
}

void ObjectDescDb::load(const char* name, s32 arg) {
    Ocb_Read(name, arg);
}

void ObjectDescDb::removeAll() {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL) {
            remove(descs[i]);
        }
    }
    if (descs != NULL) {
        delete[] descs;
    }
    descs = NULL;
    capacity = 0;
}

static inline char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

// Copies `src` to `dst` in lower case.
void Str_CopyLower(char* dst, const char* src) {
    while (*src != '\0') {
        *dst++ = to_lower(*src++);
    }
    *dst = '\0';
}

ObjectDesc* ObjectDescDb::findByClass(s32 unk64) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && descs[i]->objectClass == unk64) {
            break;
        }
    }
    return descs[i];
}

// The description `name`; the last one if there is none.
ObjectDesc* ObjectDescDb::find(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            break;
        }
    }
    if (i >= capacity) {
        i = capacity - 1;
    }
    return descs[i];
}

ObjectDesc* ObjectDescDb::getAt(s32 i) {
    return descs[i];
}

// The `n`th description (from 0).
ObjectDesc* ObjectDescDb::getNth(s32 n) {
    s32 k = 0;
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL) {
            if (k == n) {
                break;
            }
            k++;
        }
    }
    return descs[i];
}

u32 ObjectDescDb::indexOf(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            break;
        }
    }
    return i;
}

s32 ObjectDescDb::contains(const char* name) {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

s32 ObjectDescDb::getKind(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            break;
        }
    }
    return descs[i]->kind;
}

// The `n`th object of the description `name`.
GameObject* ObjectDescDb::getObject(const char* name, s32 n) {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            GameObject* obj = descs[i]->head;
            while (1) {
                s32 left = n--;
                if (left == 0) {
                    break;
                }
                obj = obj->next;
            }
            return obj;
        }
    }
    return NULL;
}

// The object of the description `name` whose unk64 is `key`.
GameObject* ObjectDescDb::findObject(const char* name, s32 key) {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && Name8_ICompare(descs[i]->name, name) == 0) {
            GameObject* obj = descs[i]->head;
            while (1) {
                if (obj == NULL) {
                    break;
                }
                if (obj->unk64 == (s8)key) {
                    return obj;
                }
                obj = obj->next;
            }
        }
    }
    return NULL;
}

void ObjectDescDb::remove(ObjectDesc* desc) {
    desc->func_800F4A8C();
    descs[desc->index] = NULL;
    delete desc;
    count--;
}

// Does nothing. Its frame is left from code that was compiled out; the original's is unknown, and this
// stands for it.
void ObjectDescDb::func_800F4D48() {
    char name[8];
    if (0) {
        for (u32 i = 0; i < count; i++) {
            Name8_Copy(name, descs[i]->name);
        }
    }
}
