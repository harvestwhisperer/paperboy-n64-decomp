#ifndef SRC_SEG2_UDB_READER_H
#define SRC_SEG2_UDB_READER_H

#include "common.h"

extern "C" {
void Udb_Read(const char* path, s32 create);
}

#endif
