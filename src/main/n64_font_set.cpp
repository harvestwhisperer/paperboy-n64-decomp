#include "common.h"
#include "types/n64_font_set.h"
#include "src/main/n64_font_set.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gFontSetHeapId = -1;

void N64FontSet::allocArrays() {
    Heap_PushId(gFontSetHeapId);
    this->fonts = new N64Font[this->count];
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
    Heap_PopId();
}

void N64FontSet_SetHeapId(s32 heap) {
    gFontSetHeapId = heap;
}

GolFontBase* N64FontSet::getFont(s32 idx) {
    return &this->fonts[idx];
}

void N64FontSet::freeArrays() {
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

void N64FontSet::clear() {
    if (this->fonts != NULL) {
        delete[] this->fonts;
        this->fonts = NULL;
    }
    this->freeArrays();
    this->GolFontTable::clear();
}

void N64FontSet::allocCharSet(s32 idx) {
    Heap_PushId(gFontSetHeapId);
    this->chars[idx] = new u16[this->numChars[idx] + 1];
    Heap_PopId();
    if (!this->chars[idx])
        __assert("", NULL, 0, NULL);
}

N64FontSet::~N64FontSet() {
    this->clear();
}

N64FontSet::N64FontSet() {
    this->fonts = NULL;
    this->charSets = NULL;
    this->chars = NULL;
    this->numChars = NULL;
}
