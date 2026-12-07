#ifndef SRC_SEG3_TU_103130_H
#define SRC_SEG3_TU_103130_H

#include "common.h"

extern "C" {
// Set by the level intro's action 0; its next draw then marks it started.
extern s32 D_80148210;
// The level intros' goal texts, one per level (raw words into the TU's .rodata).
extern const char* D_80148214[];
}

#endif
