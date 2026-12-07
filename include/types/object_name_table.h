#ifndef OBJECT_NAME_TABLE_H
#define OBJECT_NAME_TABLE_H

// The inline members are emitted (global) in object_name_table only.
#pragma interface

#include "common.h"

class GameObject;

// A name's hash and its object.
struct ObjectNameTable_Pair {
    /* 0x0 */ s32 hash;
    /* 0x4 */ GameObject* value;
};
SIZE_ASSERT(ObjectNameTable_Pair, 0x8);

// object_name_table: a table of game objects (UI elements among them) by name, kept sorted by the name's hash (the name's bytes, last
// first, shifted in a byte at a time) and searched by bisection; grows by 20. Built with
// ("NULL", 0); its instance is D_80127310.
class ObjectNameTable {
  public:
    /* 0x0 */ ObjectNameTable_Pair** pairs;
    /* 0x4 */ s32 count;
    /* 0x8 */ s32 capacity;

    void add(const char* name, GameObject* value);
    void addHash(s32 hash, GameObject* value);
    static void insertSorted(ObjectNameTable_Pair** pairs, ObjectNameTable_Pair* pair, s32 count);
    ObjectNameTable_Pair* findPair(const char* name);
    ObjectNameTable_Pair* findPairByHash(s32 hash);
    GameObject* find(const char* name);
    GameObject* findByHash(s32 hash);
    void grow();
    s32 hash(const char* name);
    ~ObjectNameTable();
    ObjectNameTable();
};
SIZE_ASSERT(ObjectNameTable, 0xC);

#endif
