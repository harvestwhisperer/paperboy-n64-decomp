#include "common.h"
#include "types/util/string_hash_table.h"
#include "src/main/string_hash_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gStringHashTableHeapId = -1;

u8 StringHashTable::isAllocated() {
    return this->allocated;
}

StringHashTable_Entry* StringHashTable::getCurrent() {
    return this->current;
}

void StringHashTable::internCurrent(const char* str) {
    this->current = this->intern(str);
}

void StringHashTable::setCurrent(StringHashTable_Entry* entry) {
    this->current = entry;
}

void StringHashTable::setHeapId(s32 heapId) {
    gStringHashTableHeapId = heapId;
}

StringHashTable::StringHashTable() {
    this->init();
}

StringHashTable::~StringHashTable() {
    this->release();
}

void StringHashTable::init() {
    this->allocated = 0;
    this->buckets = NULL;
    this->pool = NULL;
    this->poolEnd = NULL;
    this->bucketCount = 0;
    this->current = NULL;
    gStringHashTableHeapId = -1;
}

s32 StringHashTable::allocate(s32 bucketCount, u32 poolSize) {
    if (this->allocated) {
        this->release();
    }
    this->bucketCount = bucketCount;
    this->poolSize = poolSize;
    if (gStringHashTableHeapId == -1) {
        return 0;
    }
    Heap_PushId(gStringHashTableHeapId);
    this->buckets = new StringHashTable_Entry*[bucketCount];
    this->pool = new char[poolSize];
    Heap_PopId();
    if (this->buckets == NULL || this->pool == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->buckets, 0, bucketCount * sizeof(StringHashTable_Entry*));
    memset(this->pool, 0, poolSize);
    this->allocated = 1;
    this->poolEnd = this->pool;
    return 1;
}

s32 StringHashTable::release() {
    if (this->allocated) {
        if (this->buckets != NULL) {
            this->clear();
            if (this->buckets != NULL) {
                delete[] this->buckets;
            }
        }
        if (this->pool != NULL) {
            delete[] this->pool;
        }
        this->allocated = 0;
        this->buckets = NULL;
        this->pool = NULL;
        this->poolEnd = NULL;
        this->bucketCount = 0;
        this->current = NULL;
        gStringHashTableHeapId = -1;
    }
    return 0;
}

// Frees every entry (the pool stays).
void StringHashTable::clear() {
    s32 i;
    StringHashTable_Entry* e;
    StringHashTable_Entry* next;

    for (i = 0; i < this->bucketCount; i++) {
        e = this->buckets[i];
        if (e != NULL) {
            do {
                next = e->next;
                delete e;
                e = next;
            } while (e != NULL);
            this->buckets[i] = NULL;
        }
    }
}

// The bucket of `str` (ELF hash).
u32 StringHashTable::hash(const char* str) {
    u32 h = 0;
    u32 g;

    while (*str != '\0') {
        h = (h << 4) + *(u8*)str++;
        g = h & 0xF0000000;
        if (g != 0) {
            h ^= g >> 24;
        }
        h &= ~g;
    }
    return h % this->bucketCount;
}

StringHashTable_Entry* StringHashTable::find(const char* str) {
    StringHashTable_Entry* e;

    if (!this->allocated) {
        return NULL;
    }
    if (str == NULL) {
        return NULL;
    }
    if (*str == '\0') {
        return NULL;
    }
    for (e = this->buckets[this->hash(str)]; e != NULL; e = e->next) {
        if (strcmp(str, e->str) == 0) {
            break;
        }
    }
    return e;
}

// Adds `str` at the head of `bucket`, copying it into the pool.
StringHashTable_Entry* StringHashTable::addToBucket(StringHashTable_Entry** bucket, const char* str) {
    StringHashTable_Entry* e;

    Heap_PushId(gStringHashTableHeapId);
    e = new StringHashTable_Entry;
    Heap_PopId();
    if (e == NULL) {
        __assert("", 0, 0, 0);
    }
    e->str = this->poolEnd;
    if (*bucket != NULL) {
        e->next = *bucket;
    } else {
        e->next = NULL;
    }
    *bucket = e;
    strcpy(this->poolEnd, str);
    this->poolEnd += strlen(str) + 1;
    return e;
}

const char* StringHashTable::getEntryString(StringHashTable_Entry* entry) {
    if (entry != NULL) {
        return entry->str;
    }
    return "\\";
}

// The entry for `str`, added when missing.
StringHashTable_Entry* StringHashTable::intern(const char* str) {
    StringHashTable_Entry* e;

    if (!this->allocated) {
        return NULL;
    }
    if (str == NULL) {
        return NULL;
    }
    if (*str == '\0') {
        return NULL;
    }
    e = this->find(str);
    if (e == NULL) {
        e = this->addToBucket(&this->buckets[this->hash(str)], str);
    }
    return e;
}

// Bucket usage. It walks the first chain's entries as if they were buckets.
void StringHashTable::getStats(StringHashTable_Stats* stats) {
    StringHashTable_Entry* chain = *this->buckets;
    StringHashTable_Entry* e;
    s32 i;
    s32 n;

    memset(stats, 0, sizeof(*stats));
    for (i = 0; i < this->bucketCount; i++, chain++) {
        e = chain;
        if (e != NULL) {
            stats->usedBuckets++;
            for (n = 0; e != NULL; n++) {
                e = e->next;
            }
            if (stats->longestChain < n) {
                stats->longestChain = n;
            }
            stats->averageChain += n;
        }
    }
    stats->averageChain /= this->bucketCount;
    stats->poolUsed = this->poolEnd - this->pool;
}
