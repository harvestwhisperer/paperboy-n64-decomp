#include "common.h"
#include "types/util/string_hash_table.h"
#include "src/main/string_hash_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// ELF hash.
static inline u32 StringHashTable_hash(const char* str) {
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
    return h;
}

// Allocates an entry from the table's heap (its "" is the first literal of the TU).
static inline StringHashTable_Entry* StringHashTable_newEntry() {
    StringHashTable_Entry* e;

    Heap_PushId(gStringHashTableHeapId);
    e = new StringHashTable_Entry;
    Heap_PopId();
    if (e == NULL) {
        __assert("", 0, 0, 0);
    }
    return e;
}

// The entry for a non-empty `str` in its chain, or NULL.
static inline StringHashTable_Entry* StringHashTable_lookup(StringHashTable* t, const char* str) {
    StringHashTable_Entry* e;

    for (e = t->buckets[StringHashTable_hash(str) % t->bucketCount]; e != NULL; e = e->next) {
        if (strcmp(str, e->str) == 0) {
            break;
        }
    }
    return e;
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
    e = StringHashTable_lookup(this, str);
    if (e == NULL) {
        e = this->addToBucket(&this->buckets[StringHashTable_hash(str) % this->bucketCount], str);
    }
    return e;
}

#ifdef NON_MATCHING
// Bucket usage. It walks the first chain's entries as if they were buckets.
void StringHashTable::getStats(StringHashTable_Stats* stats) {  // differs: n = 0 scheduled after the counter load
    StringHashTable_Entry* chain = *this->buckets;
    StringHashTable_Entry* e;
    s32 i;
    s32 n;

    memset(stats, 0, sizeof(*stats));
    for (i = 0; i < this->bucketCount; i++, chain++) {
        if (chain != NULL) {
            stats->usedBuckets++;
            n = 0;
            for (e = chain; e != NULL; e = e->next) {
                n++;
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
#else
INCLUDE_ASM("src/main/string_hash_table", getStats__15StringHashTableP21StringHashTable_Stats);
#endif

const char* StringHashTable::getEntryString(StringHashTable_Entry* entry) {
    if (entry != NULL) {
        return entry->str;
    }
    return "\\";
}

// Adds `str` at the head of `bucket`, copying it into the pool.
StringHashTable_Entry* StringHashTable::addToBucket(StringHashTable_Entry** bucket, const char* str) {
    StringHashTable_Entry* e = StringHashTable_newEntry();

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
    for (e = this->buckets[StringHashTable_hash(str) % this->bucketCount]; e != NULL; e = e->next) {
        if (strcmp(str, e->str) == 0) {
            break;
        }
    }
    return e;
}

u32 StringHashTable::hash(const char* str) {
    return StringHashTable_hash(str) % this->bucketCount;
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
        this->unk14 = NULL;
        gStringHashTableHeapId = -1;
    }
    return 0;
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

void StringHashTable::init() {
    this->allocated = 0;
    this->buckets = NULL;
    this->pool = NULL;
    this->poolEnd = NULL;
    this->bucketCount = 0;
    this->unk14 = NULL;
    gStringHashTableHeapId = -1;
}

StringHashTable::~StringHashTable() {
    this->release();
}

StringHashTable::StringHashTable() {
    this->init();
}

void StringHashTable::setHeapId(s32 heapId) {
    gStringHashTableHeapId = heapId;
}

void StringHashTable::setCurrent(StringHashTable_Entry* entry) {
    this->unk14 = entry;
}

void StringHashTable::internCurrent(const char* str) {
    this->unk14 = this->intern(str);
}

StringHashTable_Entry* StringHashTable::getCurrent() {
    return this->unk14;
}

u8 StringHashTable::isAllocated() {
    return this->allocated;
}
