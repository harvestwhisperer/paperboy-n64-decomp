#include "common.h"
#include "types/unk_800029A8.h"
#include "src/main/tu_2CD50.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80072BD0 = -1;

void Unk_800029A8::vfunc4() {
    func_8004B3BC(D_80072BD0);
    this->fonts = new Unk_80002A08[this->count];
    if (!this->fonts)
        __assert("", NULL, 0, NULL);
    this->charSets = new GolString[this->count];
    if (!this->charSets)
        __assert("", NULL, 0, NULL);
    this->chars = new u16*[this->count];
    if (!this->chars)
        __assert("", NULL, 0, NULL);
    this->numChars = new u16[this->count];
    if (!this->numChars)
        __assert("", NULL, 0, NULL);
    func_8004B390();
}

void func_8002C2CC(s32 heap) {
    D_80072BD0 = heap;
}

GolFontBase* Unk_800029A8::vfunc10(s32 idx) {
    return &this->fonts[idx];
}

void Unk_800029A8::vfunc6() {
    if (this->charSets != NULL) {
        delete[] this->charSets;
        this->charSets = NULL;
    }
    if (this->chars != NULL) {
        for (u32 i = 0; i < this->count; i++) {
            if (this->chars[i] != NULL) {
                delete[] this->chars[i];
            }
            this->chars[i] = NULL;
        }
        if (this->chars != NULL) {
            delete[] this->chars;
        }
        this->chars = NULL;
    }
    if (this->numChars != NULL) {
        delete[] this->numChars;
        this->numChars = NULL;
    }
}

void Unk_800029A8::vfunc3() {
    if (this->fonts != NULL) {
        delete[] this->fonts;
        this->fonts = NULL;
    }
    this->vfunc6();
    this->Unk_80001498::vfunc3();
}

void Unk_800029A8::vfunc5(s32 idx) {
    func_8004B3BC(D_80072BD0);
    this->chars[idx] = new u16[this->numChars[idx] + 1];
    func_8004B390();
    if (!this->chars[idx])
        __assert("", NULL, 0, NULL);
}

Unk_800029A8::~Unk_800029A8() {
    this->vfunc3();
}

Unk_800029A8::Unk_800029A8() {
    this->fonts = NULL;
    this->charSets = NULL;
    this->chars = NULL;
    this->numChars = NULL;
}
