#ifndef SRC_SEG2_OBJECT_DESC_DB_H
#define SRC_SEG2_OBJECT_DESC_DB_H

#include "common.h"
#include "types/object_desc_db.h"

struct ObjectDesc;
class GameObject;
class GroupDef;

#ifdef __cplusplus
extern "C" {
#endif
void Str_CopyLower(char* dst, const char* src);
#ifdef __cplusplus
}
#endif

#endif
