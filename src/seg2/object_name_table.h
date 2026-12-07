#ifndef SRC_SEG2_OBJECT_NAME_TABLE_H
#define SRC_SEG2_OBJECT_NAME_TABLE_H

#include "common.h"
#include "types/object_name_table.h"

// The name table (both set by its constructor, cleared by its destructor).
extern ObjectNameTable* gObjectNameTable;
extern ObjectNameTable* gObjectNameTableAlt;

#endif
