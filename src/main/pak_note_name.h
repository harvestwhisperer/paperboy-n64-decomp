#ifndef SRC_MAIN_PAK_NOTE_NAME_H
#define SRC_MAIN_PAK_NOTE_NAME_H

#include "common.h"
// Until their users include them directly: the TUs cut from this one.
#include "src/main/game_main.h"
#include "src/main/game_context.h"

#ifdef __cplusplus
extern "C" {
#endif
void Pak_NoteNameToAscii(const char* src, char* dest, s32 len);
void Pak_AsciiToNoteName(const char* src, char* dest, s32 len);
#ifdef __cplusplus
}
#endif

#endif
