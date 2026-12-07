#include "common.h"
#include "types/object_record_list.h"
#include "types/object_record.h"
#include "src/main/operator_new.h"
#include "src/seg2/game_state.h"
#include "src/seg2/object_record_list.h"

// Makes an object in the next slot (growing the list by 20) and gives it `arg`.
ObjectRecord* ObjectRecordList::add(ObjectDesc* desc) {
    if (count >= capacity) {
        ObjectRecord** grown = new ObjectRecord*[capacity + 20];
        if (capacity != 0) {
            memcpy(grown, items, capacity * sizeof(ObjectRecord*));
            if (items != NULL) {
                delete[] items;
            }
        }
        items = grown;
        capacity += 20;
    }
    Heap_PushId(gObjectRecordHeap);
    ObjectRecord* obj = NULL;
    if (gSeg3HeapId != 0) {
        Heap_PushId(gSeg3HeapId);
        obj = new ObjectRecord;
        Heap_PopId();
    }
    if (obj == NULL) {
        obj = new ObjectRecord;
    }
    Heap_PopId();
    obj->index = count;
    items[count] = obj;
    items[count]->desc = desc;
    count++;
    return obj;
}

// The object's rank among those whose hasCoin is set (0xFF if absent).
u8 ObjectRecordList::coinRank(ObjectRecord* obj) {
    u8 rank = 0xFF;
    for (u32 i = 0; i < count; i++) {
        if (items[i]->hasCoin()) {
            rank++;
        }
        if (items[i] == obj) {
            return rank;
        }
    }
    return 0xFF;
}

#ifdef NON_MATCHING
// Frees an object and its slot; the count drops over free slots at the end.
void ObjectRecordList::remove(ObjectRecord* obj) {  // differs: matches; needs _._12ObjectRecord
    items[obj->index] = NULL;
    obj->freeArrays();
    delete obj;
    u32 n = count;
    while (n != 0 && items[n - 1] == NULL) {
        n--;
        count = n;
    }
}
#else
INCLUDE_ASM("src/seg2/object_record_list", remove__16ObjectRecordListP12ObjectRecord);
#endif

#ifdef NON_MATCHING
void ObjectRecordList::removeAll() {  // differs: matches; needs _._12ObjectRecord
    for (u32 i = 0; i < count; i++) {
        if (items[i] != NULL) {
            items[i]->freeArrays();
            delete items[i];
        }
    }
    if (capacity != 0 && items != NULL) {
        delete[] items;
    }
}
#else
INCLUDE_ASM("src/seg2/object_record_list", removeAll__16ObjectRecordList);
#endif

void ObjectRecordList::func_800F1F4C() {
}

ObjectRecordList::~ObjectRecordList() {
    gObjectRecordList = NULL;
}

ObjectRecordList::ObjectRecordList() {
    count = 0;
    capacity = 0;
    items = NULL;
    gObjectRecordList = this;
}
