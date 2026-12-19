#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/headline_list.h"
#include "src/main/headline_lists.h"
#include "src/main/name_utils.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_list.h"
#include "src/seg2/headline_db.h"
#include "ids/tokens/hdb.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

static inline void setKey(HeadlineEntry* entry, s32 key) {
    entry->key = key;
}

// Loads a file of named lists into gHeadlineDb's table: Lists starts a counted block of
// "{ List list }" items; a bare List reads one list, entering the block's loop body. An entry is a
// kind and its operands: a value and a condition key, or a key (with a value) and the key's operand.
void Headline_LoadLists(const char* path) {
    GolBinParser parser;
    char name[8];
    u8 count;
    u32 i;
    u32 token;

    parser.selectDriver(path);
    count = 0;
    i = 0;
    GolBinParser* p = &parser;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case HDB_Lists:
                p->expectToken(TOKEN_OPEN_BRACKET);
                count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                for (i = 0; i < count; i++) {
                    p->expectToken(TOKEN_OPEN_BRACE);
                    if (p->GolBinParser::nextToken() != TOKEN_CLOSE_BRACE) {
            case HDB_List:
                        nextString(p);
                        Name8_Copy(name, (char*)parser.stringValue);
                        p->GolBinParser::nextToken();
                        u8 n = p->readInt();
                        HeadlineList* list = gHeadlineDb->addList(name, n);
                        for (u8 j = 0; j < n; j++) {
                            HeadlineEntry* entry;
                            do {
                                do {
                                    entry = list->getEntry(j);
                                    entry->kind = parser.nextToken();
                                } while (0);
                            } while (0);
                            switch (entry->kind) {
                                case HDB_Intro:
                                case HDB_Event:
                                case HDB_Ordered:
                                case HDB_Random:
                                case HDB_Random2:
                                    entry->value = parser.readInt();
                                    switch (parser.nextToken()) {
                                    case HDB_Perfect:
                                        setKey(entry, 1);
                                        break;
                                    case HDB_Medal:
                                        setKey(entry, 2);
                                        break;
                                    case HDB_Medium:
                                        setKey(entry, 3);
                                        break;
                                    case HDB_Hard:
                                        setKey(entry, 4);
                                        break;
                                    case HDB_Boy:
                                        setKey(entry, 5);
                                        break;
                                    case HDB_Girl:
                                        setKey(entry, 6);
                                        break;
                                    case HDB_FirstCoin:
                                        setKey(entry, 7);
                                        break;
                                    case HDB_SecondCoin:
                                        setKey(entry, 8);
                                        break;
                                    case HDB_FewSubscribers:
                                        setKey(entry, 9);
                                        break;
                                    case HDB_NotEasy:
                                        setKey(entry, 10);
                                        break;
                                    case HDB_Always:
                                        setKey(entry, 0);
                                        break;
                                    }
                                    break;
                                case HDB_Conditional:
                                    switch (parser.nextToken()) {
                                    case HDB_Perfect:
                                        setKey(entry, 1);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Medal:
                                        setKey(entry, 2);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_LevelFlag:
                                        setKey(entry, 11);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Medium:
                                        setKey(entry, 3);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Hard:
                                        setKey(entry, 4);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Boy:
                                        setKey(entry, 5);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Girl:
                                        setKey(entry, 6);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_FirstCoin:
                                        setKey(entry, 7);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_SecondCoin:
                                        setKey(entry, 8);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_FewSubscribers:
                                        setKey(entry, 9);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_NotEasy:
                                        setKey(entry, 10);
                                        entry->value = parser.readInt();
                                        break;
                                    case HDB_Always:
                                        setKey(entry, 0);
                                        entry->value = parser.readInt();
                                        break;
                                    }
                                    entry->value2 = parser.readInt();
                                    break;
                                case HDB_General:
                                    break;
                            }
                        }
                    }
                    parser.expectToken(TOKEN_CLOSE_BRACE);
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
        }
    }
    parser.close();
}
