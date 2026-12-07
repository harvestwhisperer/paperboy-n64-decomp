#ifndef SRC_SEG2_TU_8F080_H
#define SRC_SEG2_TU_8F080_H

#include "common.h"
#include "types/odb_file.h"

extern "C" {
struct OdbFile;
void Odb_Read(OdbFile* obj);
void* func_800C6F70(void* p);
}

#endif
