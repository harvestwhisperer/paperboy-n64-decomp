#ifndef GROUP_DEF_H
#define GROUP_DEF_H

#include "common.h"

// object_record: a named block of bytes, one of the arrays a game object and its record carry
// (GameObject::blobs, ObjectRecord::blobs). copyFrom copies another one.
class GroupDef {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ u32 size;
    /* 0x0C */ u8* data;
    /* 0x10 */ u8 unk10;

    void alloc(u32 size);
    void setName(const char* name);
    void copyFrom(GroupDef* src);
    void copyNumber(GroupDef* src);
    void freeData();
    ~GroupDef();
    GroupDef();
};
SIZE_ASSERT(GroupDef, 0x14);

#endif
