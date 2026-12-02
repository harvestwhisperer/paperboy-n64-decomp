#ifndef SRC_MAIN_TU_7FE0_H
#define SRC_MAIN_TU_7FE0_H

#include "common.h"
// Until their users include them directly: the TUs cut from this one.
#include "src/main/tu_8260.h"
#include "src/main/tu_8660.h"

#ifdef __cplusplus
extern "C" {
#endif
void func_800073E0(const char* src, char* dest, s32 len);
void func_8000752C(const char* src, char* dest, s32 len);
#ifdef __cplusplus
}
#endif

#endif
