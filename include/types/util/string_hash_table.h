#ifndef STRING_HASH_TABLE_H
#define STRING_HASH_TABLE_H

#include "common.h"

// One interned string: its copy in the pool and the next entry of its bucket.
struct StringHashTable_Entry {
    /* 0x00 */ char* str;
    /* 0x04 */ StringHashTable_Entry* next;
};

// What getStats reports.
struct StringHashTable_Stats {
    /* 0x00 */ s32 usedBuckets;
    /* 0x04 */ s32 longestChain;
    /* 0x08 */ f32 averageChain;
    /* 0x0C */ s32 poolUsed;
};

// A string intern table: an ELF-hash table of `bucketCount` chains whose strings are copied
// into one pool of `poolSize` bytes, allocated from the heap gStringHashTableHeapId.
class StringHashTable {
  public:
    /* 0x00 */ StringHashTable_Entry** buckets;
    /* 0x04 */ char* pool;
    /* 0x08 */ char* poolEnd;
    /* 0x0C */ s32 bucketCount;
    /* 0x10 */ u32 poolSize;
    /* 0x14 */ StringHashTable_Entry* current;
    /* 0x18 */ u8 allocated;
    /* 0x1C */ // vtable

    virtual void clear();
    virtual StringHashTable_Entry* addToBucket(StringHashTable_Entry** bucket, const char* str);
    virtual s32 allocate(s32 bucketCount, u32 poolSize);
    virtual s32 release();

    StringHashTable();
    ~StringHashTable();
    StringHashTable_Entry* intern(const char* str);
    void getStats(StringHashTable_Stats* stats);
    const char* getEntryString(StringHashTable_Entry* entry);
    StringHashTable_Entry* find(const char* str);
    u32 hash(const char* str);
    void init();
    static void setHeapId(s32 heapId);
    void setCurrent(StringHashTable_Entry* entry);
    void internCurrent(const char* str);
    StringHashTable_Entry* getCurrent();
    u8 isAllocated();
};
SIZE_ASSERT(StringHashTable, 0x20);

#endif
