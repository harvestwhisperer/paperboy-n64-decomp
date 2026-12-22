#include "common.h"
#include "types/gol_string.h"
#include "src/main/gol_string.h"

static inline s32 wideLength(const u16* str) {
    s32 length = 0;
    while (*str++ != 0) {
        length++;
    }
    return length;
}

static inline u16* wideAt(GolString* str, s32 index) {
    return str->data + str->start + index;
}

s32 WStr_Length(u16* s) {
    return wideLength(s);
}

s32 WStr_Equals(u16* a0, u16* a1) {
    do {
        if (*a0 != *a1) {
            return 0;
        }

        a1++;
    } while (*(a0++) != 0);

    return 1;
}

void WStr_FromInt(s32 n, u16* dst) {
    s32 place = 10;
    while (n / place != 0) {
        place *= 10;
    }
    place /= 10;
    if (n != 0) {
        do {
            *dst++ = n / place + '0';
            n %= place;
            place /= 10;
        } while (n != 0);
    }
    *dst = 0;
}

void WStr_FromAscii(u8* src, u16* dst) {
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
}

void WStr_ToAscii(u16* a, u8* b) {
    while (*(volatile u16*)a != 0) {
        (void)*(volatile u8*)b;
        b += 2;
    }
    *b = 0;
}

GolString::GolString() {
    this->data = NULL;
    this->length = 0;
    this->start = 0;
    this->capacity = 0;
}

GolString::~GolString() {
    this->data = NULL;
    this->length = 0;
    this->start = 0;
    this->capacity = 0;
}

u16* GolString::charAt(s32 index) {
    return wideAt(this, index);
}

s32 GolString::attachBuffer(u16* d, u16 cap) {
    this->data = NULL;
    this->length = 0;
    this->start = 0;
    this->capacity = 0;
    this->data = d;
    this->selectAll();
    if (cap != 0) {
        if (size() >= cap) {
            this->data = NULL;
            this->length = 0;
            this->start = 0;
            this->capacity = 0;
            return 0;
        }
    } else {
        s32 required = size() + 1;
        cap = required;
    }
    this->capacity = cap;
    return 1;
}

s32 GolString::attach(GolString* src) {
    this->data = NULL;
    this->length = 0;
    this->start = 0;
    this->capacity = 0;
    this->data = src->data;
    this->capacity = src->capacity;
    this->selectAll();
    return 1;
}

void GolString::selectAll() {
    this->length = 0;
    this->start = 0;
    while (this->data[this->length] != 0) {
        this->length++;
    }
}

void GolString::firstLine() {
    this->length = 0;
    this->start = 0;
    while (this->data[this->length] != 0 && this->data[this->length] != '\n') {
        this->length++;
    }
}

void GolString::nextLine() {
    if (this->data[this->length] == 0) {
        return;
    }
    this->length++;
    this->start = this->length;
    while (this->data[this->length] != 0 && this->data[this->length] != '\n') {
        this->length++;
    }
}

s32 GolString::appendString(GolString* src) {
    s32 newSize = size() + src->size();
    if (newSize >= this->capacity) {
        return 0;
    }
    memcpy(&this->data[this->length], &src->data[src->start], src->size() * 2);
    this->length = newSize;
    this->data[this->length] = 0;
    return 1;
}

s32 GolString::append(u16* src) {
    s32 newSize = size() + wideLength(src);
    if (newSize >= this->capacity) {
        return 0;
    }
    memcpy(&this->data[this->length], src, wideLength(src) * 2);
    this->length = newSize;
    this->data[this->length] = 0;
    return 1;
}

s32 GolString::equalsString(GolString* src) {
    s32 i = size();
    if (i != src->size()) {
        return 0;
    }
    for (i--; i >= 0; i--) {
        if (this->data[i] != *wideAt(src, i)) {
            return 0;
        }
    }
    return 1;
}

s32 GolString::equals(u16* src) {
    s32 i = size();
    if (i != wideLength(src)) {
        return 0;
    }
    for (i--; i >= 0; i--) {
        if (this->data[i] != src[i]) {
            return 0;
        }
    }
    return 1;
}

s32 GolString::copyFromString(GolString* src) {
    s32 srcLen = wideLength(src->data);
    if (srcLen >= this->capacity) {
        return 0;
    }
    memcpy(this->data, src->data, srcLen * 2);
    this->start = src->start;
    this->length = src->length;
    return 1;
}

s32 GolString::copyFrom(u16* src) {
    s32 srcLen = wideLength(src);
    if (srcLen >= this->capacity) {
        return 0;
    }
    memcpy(this->data, src, srcLen * 2);
    this->data[srcLen] = 0;
    this->length = srcLen;
    return 1;
}

void GolString::func_800101F0() {
}

void GolString::copyLineToAscii(u8* dst) {
    s32 n = size();
    dst[n] = 0;
    for (n--; n >= 0; n--) {
        dst[n] = this->data[n];
    }
}

void GolString::copyLineToName8(u8* dst) {
    s32 strlen;
    u8* s = dst;

    strlen = size();
    memset(dst, 0, 8);

    if ((strlen < 0) || (strlen >= 9)) {
        strlen = 8;
    }

    for (strlen--; strlen >= 0; strlen--) {
        s[strlen] = this->data[strlen];
    }
}

s32 GolString::countLines() {
    s32 i = wideLength(this->data);
    s32 lines = 1;
    for (i--; i >= 0; i--) {
        if (this->data[i] == '\n') {
            lines++;
        }
    }
    return lines;
}
