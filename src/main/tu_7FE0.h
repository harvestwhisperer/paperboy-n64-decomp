#ifndef SRC_MAIN_TU_7FE0_H
#define SRC_MAIN_TU_7FE0_H

#include "common.h"
// Until their users include them directly: the TUs cut from this one.
#include "src/main/tu_8260.h"
#include "src/main/tu_8660.h"

#ifdef __cplusplus
extern "C" {
#endif
void Pak_NoteNameToAscii(const char* src, char* dest, s32 len);
void Pak_AsciiToNoteName(const char* src, char* dest, s32 len);
#ifdef __cplusplus
}
#endif

#endif
