#ifndef SRC_SEG2_BBB_READER_H
#define SRC_SEG2_BBB_READER_H

#include "common.h"
#include "types/bbb_record.h"

extern "C" {
BbbRecord* Bbb_Read(const char* name);
}

#endif
