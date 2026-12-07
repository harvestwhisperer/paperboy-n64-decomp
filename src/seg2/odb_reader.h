#ifndef SRC_SEG2_ODB_READER_H
#define SRC_SEG2_ODB_READER_H

#include "common.h"
#include "types/odb_file.h"

extern "C" {
struct OdbFile;
void Odb_Read(OdbFile* obj);
void* func_800C6F70(void* p);
}

#endif
