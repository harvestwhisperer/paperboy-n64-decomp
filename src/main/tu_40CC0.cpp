#include "common.h"
#include "types/gol_file_parser.h"

/* Format of an error message (unused here; GolBinParser has its own, D_80076160). */
char* D_80076150 = "file %s\non line %d\n";

void Unk_800400C0::parseError(s32) {
}

s32 Unk_800400C0::vfunc21(char*, s32) {
    return 1;
}

s32 Unk_800400C0::nextToken() {
    return 1;
}

char* Unk_800400C0::getExtension() {
    return ".txt";
}

void Unk_800400C0::selectDriver(const char*) {
}
