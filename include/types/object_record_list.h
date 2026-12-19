#ifndef OBJECT_RECORD_LIST_H
#define OBJECT_RECORD_LIST_H

#include "common.h"

struct ObjectDesc;

class ObjectRecord;

// object_record_list: a growing list of object_record's 0x90-byte objects (ObjectRecord), each knowing its
// slot. One instance, gObjectRecordList, made by the game session (GameSession::records); the objects
// come from the heap gObjectRecordHeap (seg3's free heap first).
class ObjectRecordList {
  public:
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 capacity;
    /* 0x8 */ ObjectRecord** items;

    ObjectRecordList();
    ~ObjectRecordList();

    ObjectRecord* add(ObjectDesc* desc);
    u8 coinRank(ObjectRecord* obj);
    void remove(ObjectRecord* obj);
    void removeAll();
    void func_800F1F4C() asm("func_800F1F4C");
};
SIZE_ASSERT(ObjectRecordList, 0xC);

#endif
