#include "common.h"
#include "types/gol_file_parser.h"

static s32 GolKeywordParser_CompareEntries(GolKeywordParser_Entry* a, GolKeywordParser_Entry* b);

void GolKeywordParser::prepare() {
    s32 i;
    s32 entryOffset;

    this->lastMatch = NULL;

    if (*this->readyFlag != 0) {
        return;
    }

    i = 0;
    entryOffset = 0;
    qsort(this->entries, this->count, sizeof(GolKeywordParser_Entry),
          (int (*)(const void*, const void*))GolKeywordParser_CompareEntries);

    for (; i < this->count; i++) {
        GolKeywordParser_Entry* e = (GolKeywordParser_Entry*)(entryOffset + (s32)this->entries);
        e->length = strlen(e->name);
        entryOffset += sizeof(GolKeywordParser_Entry);
    }

    for (i = 0; i < 26; i++) {
        this->alphaIndex[i] = 0xFFFF;
    }

    this->alphaIndex[26] = this->count;

    for (i = 0; i < this->count; i++) {
        s32 c = toupper(this->entries[i].name[0]);
        s32 idx = c - 'A';
        if (this->alphaIndex[idx] == 0xFFFF) {
            this->alphaIndex[idx] = i;
        }
    }

    for (i = 25; i >= 0; i--) {
        if (this->alphaIndex[i] == 0xFFFF) {
            this->alphaIndex[i] = this->alphaIndex[i + 1];
        }
    }

    *this->readyFlag = 1;
}

s32 GolKeywordParser::isReady() {
    return *this->readyFlag;
}

char* GolKeywordParser::getLastMatch() {
    return this->lastMatch;
}

GolKeywordParser::GolKeywordParser() {
    alphaIndex = NULL;
    entries = NULL;
    count = 0;
}

/* qsort comparator: orders entries by the upper-cased first letter of their names. */
static s32 GolKeywordParser_CompareEntries(GolKeywordParser_Entry* a, GolKeywordParser_Entry* b) {
    u8 ca = toupper(a->name[0]);
    u8 cb = toupper(b->name[0]);
    if (ca < cb) {
        return -1;
    }
    return ca != cb;
}

s32 GolKeywordParser::lookupKeyword(char* name, s32 len) {
    s32 c = (u8)name[0] - 'A';
    u32 start = this->alphaIndex[c];
    u32 end = this->alphaIndex[c + 1];
    GolKeywordParser_Entry* p = &this->entries[start];

    while (1) {
        if (start >= end) {
            break;
        }
        if (len == p->length) {
            if (strnicmp(name, p->name, len) == 0) {
                this->lastMatch = p->name;
                return p->value;
            }
        }
        p++;
        start++;
    }

    this->parseError(PARSEERR_INVALID_KEYWORD);
    return 1;
}
