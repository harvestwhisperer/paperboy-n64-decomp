#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/headline_list.h"
#include "src/main/headline_lists.h"
#include "src/main/name_utils.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_list.h"
#include "src/seg2/headline_db.h"

#ifdef NON_MATCHING
// Reads a name token into an 8-character name.
static inline void readName(GolFileParser* file, char* name) {
    file->nextToken();
    Name8_Copy(name, (char*)file->stringValue);
}

// Maps the key tokens 0x31..0x3A to 1..10 and 0x3C to 0; whether 0x3B (11) is accepted depends
// on the entry kind. Returns -1 for any other token.
static inline s32 keyIndex(s32 tok, s32 with11) {
    if (tok >= 0x31 && tok <= 0x3A) {
        return tok - 0x30;
    }
    if (tok == 0x3B && with11) {
        return 11;
    }
    if (tok == 0x3C) {
        return 0;
    }
    return -1;
}

// One list entry: a kind token, then its operands.
static inline void readEntry(GolBinParser* file, HeadlineEntry* e) {
    s32 key;
    e->kind = file->GolBinParser::nextToken();
    switch (e->kind) {
        case 0x101:
        case 0x102:
        case 0x104:
        case 0x105:
        case 0x106:
            e->value = file->readInt();
            key = keyIndex(file->GolBinParser::nextToken(), FALSE);
            if (key >= 0) {
                e->key = key;
            }
            break;
        case 0x103:
            key = keyIndex(file->GolBinParser::nextToken(), TRUE);
            if (key >= 0) {
                e->key = key;
                e->value = file->readInt();
            }
            e->value2 = file->readInt();
            break;
    }
}

// One named list: name, entry count, the entries.
static inline void readList(GolBinParser* file, char* name) {
    ::readName(file, name);
    file->GolBinParser::nextToken();
    s32 n = file->readInt();
    HeadlineList* list = gHeadlineDb->addList(name, n & 0xFF);
    for (u8 j = 0; j < (u8)n; j++) {
        readEntry(file, list->getEntry(j));
    }
}

// Loads a file of named lists into gHeadlineDb's table: token 0x27 starts a counted block of
// "{ 0x28 list }" items; a bare 0x28 reads one list, entering the block's loop body.
void Headline_LoadLists(const char* path) {  // differs: draft; the key switches and loop layout
    GolBinParser file;
    char name[8];
    u8 count = 0;
    u32 i = 0;
    file.selectDriver(path);
    for (;;) {
        s32 tok = file.nextToken();
        if (tok == 0) {
            break;
        }
        switch (tok) {
            case 0x27:
                file.expectToken(TOKEN_OPEN_BRACKET);
                count = file.readInt();
                file.expectToken(TOKEN_CLOSE_BRACKET);
                file.expectToken(TOKEN_OPEN_BRACE);
                for (i = 0; i < count; i++) {
                    file.expectToken(TOKEN_OPEN_BRACE);
                    if (file.nextToken() != TOKEN_CLOSE_BRACE) {
                        case 0x28:
                            readList(&file, name);
                    }
                    file.expectToken(TOKEN_CLOSE_BRACE);
                }
                file.expectToken(TOKEN_CLOSE_BRACE);
                break;
        }
    }
    file.close();
}
#else
INCLUDE_ASM("src/main/headline_lists", Headline_LoadLists);
#endif
