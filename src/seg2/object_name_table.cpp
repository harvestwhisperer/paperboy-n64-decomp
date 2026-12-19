#include "common.h"
#include "src/seg2/object_name_table.h"

ObjectNameTable* gObjectNameTable = NULL;
ObjectNameTable* gObjectNameTableAlt = NULL;

ObjectNameTable::ObjectNameTable() {
    gObjectNameTable = this;
    gObjectNameTableAlt = this;
    count = 0;
    capacity = 200;
    pairs = new ObjectNameTable_Pair*[200];
    add("NULL", NULL);
}

// The linker filled the rest of the word after the TU's one literal ("NULL") with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0x00, 0x00");
#else
RODATA_JUNK("0x6E, 0x00, 0x00");
#endif

ObjectNameTable::~ObjectNameTable() {
    for (s32 i = 0; i < count; i++) {
        delete pairs[i];
    }
    delete[] pairs;
    gObjectNameTable = NULL;
    gObjectNameTableAlt = NULL;
}

s32 ObjectNameTable::hash(const char* name) {
    s32 len = strlen(name);
    s32 hash = 0;
    for (s32 i = len - 1; i != -1; i--) {
        hash <<= 8;
        hash += (u8)name[i];
    }
    return hash;
}

void ObjectNameTable::grow() {
    s32 n = capacity;
    ObjectNameTable_Pair** old = pairs;
    capacity = n + 20;
    pairs = new ObjectNameTable_Pair*[n + 20];
    memcpy(pairs, old, n * sizeof(ObjectNameTable_Pair*));
    delete[] old;
}

GameObject* ObjectNameTable::findByHash(s32 hash) {
    return findPairByHash(hash)->value;
}

GameObject* ObjectNameTable::find(const char* name) {
    return findPairByHash(hash(name))->value;
}

// The pair whose hash is hash, else the last one the bisection looked at.
ObjectNameTable_Pair* ObjectNameTable::findPairByHash(s32 hash) {
    s32 lo = 0;
    s32 hi = count;
    s32 mid = hi >> 1;
    ObjectNameTable_Pair* pair = pairs[mid];
    while (lo < hi) {
        s32 d = pair->hash - hash;
        if (d > 0) {
            hi = mid - 1;
        } else {
            if (d == 0) {
                break;
            }
            lo = mid + 1;
        }
        mid = (lo + hi) >> 1;
        pair = pairs[mid];
    }
    return pair;
}

ObjectNameTable_Pair* ObjectNameTable::findPair(const char* name) {
    return findPairByHash(hash(name));
}

static inline s32 ObjectNameTable_compare(ObjectNameTable_Pair** a, ObjectNameTable_Pair** b) {
    return (*a)->hash - (*b)->hash;
}

// Inserts pair into the sorted array of count pairs (which has room for one more).
void ObjectNameTable::insertSorted(ObjectNameTable_Pair** pairs, ObjectNameTable_Pair* pair, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (ObjectNameTable_compare(&pairs[i], &pair) > 0) {
            break;
        }
    }
    ObjectNameTable_Pair* cur = pair;
    ObjectNameTable_Pair* next;
    for (; i <= count; i++) {
        next = pairs[i];
        pairs[i] = cur;
        cur = next;
    }
}

void ObjectNameTable::addHash(s32 hash, GameObject* value) {
    if (count == capacity) {
        grow();
    }
    ObjectNameTable_Pair* pair = new ObjectNameTable_Pair;
    pair->hash = hash;
    pair->value = value;
    insertSorted(pairs, pair, count);
    count++;
}

void ObjectNameTable::add(const char* name, GameObject* value) {
    s32 hash = this->hash(name);
    if (count == capacity) {
        grow();
    }
    ObjectNameTable_Pair* pair = new ObjectNameTable_Pair;
    pair->hash = hash;
    pair->value = value;
    insertSorted(pairs, pair, count);
    count++;
}
