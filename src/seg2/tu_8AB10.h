#ifndef SRC_SEG2_TU_8AB10_H
#define SRC_SEG2_TU_8AB10_H

#include "common.h"
#include "types/bbb_record.h"

extern "C" {
BbbRecord* Bbb_Read(const char* name);
}

#endif
