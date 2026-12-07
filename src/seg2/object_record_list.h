#ifndef SRC_SEG2_OBJECT_RECORD_LIST_H
#define SRC_SEG2_OBJECT_RECORD_LIST_H

#include "common.h"

class ObjectRecordList;
class ObjectRecord;
struct ObjectDesc;

#ifdef __cplusplus
extern "C" {
#endif
extern ObjectRecordList* gObjectRecordList;
extern s32 gObjectRecordHeap;
#ifdef __cplusplus
}
#endif

#endif
