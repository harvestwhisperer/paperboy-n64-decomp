#ifndef SRC_SEG2_LDB_READER_H
#define SRC_SEG2_LDB_READER_H

#include "common.h"

extern "C" {
class LevelDb;
void Ldb_Read(const char* path, LevelDb* section, s32 a2, s32 a3);
}

#endif
