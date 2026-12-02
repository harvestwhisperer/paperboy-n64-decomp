#ifndef UNK_800400C0_H
#define UNK_800400C0_H

#include "common.h"
#include "types/gol_file_parser.h"

// paperboy-n64 OtherBird: a GolFileParser with concrete driver hooks (tu_40CC0).
struct Unk_800400C0 : public GolFileParser {
    /* 0x650 */ u8 pad650[8];

    void selectDriver(const char* path);
    char* getExtension();
    void parseError(s32 code);
    s32 nextToken();
    s32 vfunc21(char* name, s32 len) asm("func_800400C8");
};

// The concrete text parser the loaders construct; known only from the local vtable copies
// (and implicit destructor copies) in each TU that does (paperboy-n64 Lorikeet, Rosella,
// Corella, JabiruParrot).
struct Unk_80001910 : public Unk_800400C0 {};

#endif
