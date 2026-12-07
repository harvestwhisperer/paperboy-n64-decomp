#ifndef SRC_SEG2_PGB_SCB_READER_H
#define SRC_SEG2_PGB_SCB_READER_H

#include "common.h"

extern "C" {
void Pgb_Read(const char* path);
void Scb_Read(const char* path);
}

#endif
