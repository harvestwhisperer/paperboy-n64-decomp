#include "common.h"
#include "types/unk_800B47B0.h"

void Unk_800B47B0::func_800CABF0() {
    delete[] unk4;
    delete[] unk8;
    delete[] unkC;
    delete[] unk10;
    delete[] unk14;
    unk0 = 0;
    unk4 = NULL;
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
    unk18 = NULL;
}

void Unk_800B47B0::func_800CAC90(const char* s) {
    unk18 = new char[strlen(s) + 1];
    strcpy(unk18, s);
}

void Unk_800B47B0::func_800CACDC(const char* s) {
    unk14 = new char[strlen(s) + 1];
    strcpy(unk14, s);
}

void Unk_800B47B0::func_800CAD28(const char* s) {
    unk10 = new char[strlen(s) + 1];
    strcpy(unk10, s);
}

void Unk_800B47B0::func_800CAD74(const char* s) {
    unkC = new char[strlen(s) + 1];
    strcpy(unkC, s);
}

void Unk_800B47B0::func_800CADC0(const char* s) {
    unk8 = new char[strlen(s) + 1];
    strcpy(unk8, s);
}

void Unk_800B47B0::func_800CAE0C(const char* s) {
    unk4 = new char[strlen(s) + 1];
    strcpy(unk4, s);
}

#ifdef NON_MATCHING
Unk_800B47B0::~Unk_800B47B0() {  // differs: matches; needs its atlas name (_._12Unk_800B47B0)
}
#else
INCLUDE_ASM("src/seg2/tu_92FD0", func_800CAE58);
// The compiler's names for the destructor and its local vtable copy until the atlas has them.
asm(".globl _._12Unk_800B47B0\n.set _._12Unk_800B47B0, func_800CAE58\n"
    ".set D_800B47B0, _vt.12Unk_800B47B0");
#endif

Unk_800B47B0::Unk_800B47B0() {
    unk0 = 0;
    unk4 = NULL;
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
    unk18 = NULL;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
}
