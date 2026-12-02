#include "common.h"
#include "types/util/unk_80004668.h"
#include "src/main/tu_43650.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

// ELF hash.
static inline u32 Unk_80004668_hash(const char* str) {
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
static inline Unk_80004668_Entry* Unk_80004668_newEntry() {
    Unk_80004668_Entry* e;

    func_8004B3BC(D_80076380);
    e = new Unk_80004668_Entry;
    func_8004B390();
    if (e == NULL) {
        __assert("", 0, 0, 0);
    }
    return e;
}

// The entry for a non-empty `str` in its chain, or NULL.
static inline Unk_80004668_Entry* Unk_80004668_lookup(Unk_80004668* t, const char* str) {
    Unk_80004668_Entry* e;

    for (e = t->buckets[Unk_80004668_hash(str) % t->bucketCount]; e != NULL; e = e->next) {
        if (strcmp(str, e->str) == 0) {
            break;
        }
    }
    return e;
}

// The entry for `str`, added when missing.
Unk_80004668_Entry* Unk_80004668::func_80042A50(const char* str) {
    Unk_80004668_Entry* e;

    if (!this->allocated) {
        return NULL;
    }
    if (str == NULL) {
        return NULL;
    }
    if (*str == '\0') {
        return NULL;
    }
    e = Unk_80004668_lookup(this, str);
    if (e == NULL) {
        e = this->vfunc2(&this->buckets[Unk_80004668_hash(str) % this->bucketCount], str);
    }
    return e;
}

#ifdef NON_MATCHING
// Bucket usage. It walks the first chain's entries as if they were buckets.
void Unk_80004668::func_80042BB8(Unk_80004668_Stats* stats) {  // differs: n = 0 scheduled after the counter load
    Unk_80004668_Entry* chain = *this->buckets;
    Unk_80004668_Entry* e;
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
INCLUDE_ASM("src/main/tu_43650", func_80042BB8);
#endif

const char* Unk_80004668::func_80042C90(Unk_80004668_Entry* entry) {
    if (entry != NULL) {
        return entry->str;
    }
    return "\\";
}

// Adds `str` at the head of `bucket`, copying it into the pool.
Unk_80004668_Entry* Unk_80004668::vfunc2(Unk_80004668_Entry** bucket, const char* str) {
    Unk_80004668_Entry* e = Unk_80004668_newEntry();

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

Unk_80004668_Entry* Unk_80004668::func_80042D68(const char* str) {
    Unk_80004668_Entry* e;

    if (!this->allocated) {
        return NULL;
    }
    if (str == NULL) {
        return NULL;
    }
    if (*str == '\0') {
        return NULL;
    }
    for (e = this->buckets[Unk_80004668_hash(str) % this->bucketCount]; e != NULL; e = e->next) {
        if (strcmp(str, e->str) == 0) {
            break;
        }
    }
    return e;
}

u32 Unk_80004668::func_80042E3C(const char* str) {
    return Unk_80004668_hash(str) % this->bucketCount;
}

// Frees every entry (the pool stays).
void Unk_80004668::vfunc1() {
    s32 i;
    Unk_80004668_Entry* e;
    Unk_80004668_Entry* next;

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

s32 Unk_80004668::vfunc4() {
    if (this->allocated) {
        if (this->buckets != NULL) {
            this->vfunc1();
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
        D_80076380 = -1;
    }
    return 0;
}

s32 Unk_80004668::vfunc3(s32 bucketCount, u32 poolSize) {
    if (this->allocated) {
        this->vfunc4();
    }
    this->bucketCount = bucketCount;
    this->poolSize = poolSize;
    if (D_80076380 == -1) {
        return 0;
    }
    func_8004B3BC(D_80076380);
    this->buckets = new Unk_80004668_Entry*[bucketCount];
    this->pool = new char[poolSize];
    func_8004B390();
    if (this->buckets == NULL || this->pool == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->buckets, 0, bucketCount * sizeof(Unk_80004668_Entry*));
    memset(this->pool, 0, poolSize);
    this->allocated = 1;
    this->poolEnd = this->pool;
    return 1;
}

void Unk_80004668::func_800430C8() {
    this->allocated = 0;
    this->buckets = NULL;
    this->pool = NULL;
    this->poolEnd = NULL;
    this->bucketCount = 0;
    this->unk14 = NULL;
    D_80076380 = -1;
}

Unk_80004668::~Unk_80004668() {
    this->vfunc4();
}

Unk_80004668::Unk_80004668() {
    this->func_800430C8();
}

void Unk_80004668::func_80043174(s32 heapId) {
    D_80076380 = heapId;
}

void Unk_80004668::func_80043180(Unk_80004668_Entry* entry) {
    this->unk14 = entry;
}

void Unk_80004668::func_80043188(const char* str) {
    this->unk14 = this->func_80042A50(str);
}

Unk_80004668_Entry* Unk_80004668::func_800431B0() {
    return this->unk14;
}

u8 Unk_80004668::func_800431BC() {
    return this->allocated;
}
