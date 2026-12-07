#ifndef SRC_SEG2_TU_B8300_H
#define SRC_SEG2_TU_B8300_H

#include "common.h"

class ObjectGroup;
class GroupDef;

extern "C" {
ObjectGroup* ObjectGroup_BuildAll(GroupDef* blobs, u32 count, u32* outCount);
void ObjectGroup_FreeAll(ObjectGroup* groups, u32 count);
}

#endif
