#include "common.h"
#include "types/gol_stream.h"
#include "src/seg2/tu_93B60.h"

Unk_800CB930* D_801272F0 = NULL;

// Drops the last `\name` of the path.
void Unk_800CB930::func_800CB780() {
    char* p = path + strlen(path);
    while (*p != '\\') {
        p--;
    }
    *p = '\0';
    GolStream::setCurrentDir(path);
}

// Appends `\name` to the path.
void Unk_800CB930::func_800CB804(const char* name) {
    strcat(path, "\\");
    strcat(path, name);
    GolStream::setCurrentDir(path);
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x4E, 0x45");
#else
RODATA_JUNK("0x72, 0x6F");
#endif

void Unk_800CB930::func_800CB874() {
    GolStream::setCurrentDir(path);
}

void Unk_800CB930::func_800CB8BC() {
    path[0] = '\0';
    func_800CB874();
}

void Unk_800CB930::func_800CB8D8(const char* s) {
    strcpy(path, s);
    func_800CB874();
}

Unk_800CB930::~Unk_800CB930() {
    D_801272F0 = NULL;
}

Unk_800CB930::Unk_800CB930() {
    D_801272F0 = this;
    path[0] = '\0';
}
