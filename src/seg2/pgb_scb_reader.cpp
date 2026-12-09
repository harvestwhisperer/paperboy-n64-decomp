#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/pgb_scb_reader.h"
#include "src/seg2/player.h"
#include "src/seg2/ground_table.h"
#include "src/main/name_utils.h"
#include "types/ground_table.h"
#include "types/route.h"
#include "ids/tokens/pgb.h"
#include "ids/tokens/scb.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// The last integer token's value (GolFileParser::getInt, inline).
static inline s32 intValue(GolFileParser* parser) {
    return parser->intValue;
}

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the records of the table gGroundTable (ground_table) from path: per record Name (a name and
// the id keyword), Effect (a second name), the floats 0x2A..0x2C, 0x2E, 0x2F and the Reset flag.
void Pgb_Read(const char* path) {
    GolBinParser parser;
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    p->expectToken(PGB_Grounds);
    p->expectToken(TOKEN_OPEN_BRACKET);
    p->readInt();
    u32 count = intValue(p);
    p->expectToken(TOKEN_CLOSE_BRACKET);
    p->expectToken(TOKEN_OPEN_BRACE);
    GroundTable* table = gGroundTable;
    u32 i = 0;
    table->allocEntries(count);
    for (; i < count; i++) {
        parser.expectToken(TOKEN_OPEN_BRACE);
        GroundType* rec = table->getEntry(i);
        u32 token;
        while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case PGB_Name:
                    strncpy(rec->name, (char*)nextString(&parser), 8);
                    rec->id = parser.nextToken();
                    break;
                case PGB_Effect:
                    strncpy(rec->effect, (char*)nextString(&parser), 8);
                    break;
                case 0x2B:
                    rec->unk4 = parser.readFloat();
                    break;
                case 0x2A:
                    rec->unk8 = parser.readFloat();
                    break;
                case 0x2C:
                    rec->unkC = parser.readFloat();
                    break;
                case PGB_Reset:
                    rec->unk20 = 1;
                    break;
                case 0x2E:
                    rec->unk24 = parser.readFloat();
                    break;
                case 0x2F:
                    rec->unk28 = parser.readFloat();
                    break;
            }
        }
    }
    expectCloseBrace(&parser);
    parser.close();
}

// Reads path into gRoute's slots (route): an optional PlayerMark vector (dropped), then per slot
// a name, `[n]` (key, value) pairs and an optional Position vector for its unk14.
void Scb_Read(const char* path) {
    Vec3f v;
    GolBinParser parser;
    char name[512];
    char key[8];
    Route* owner = gRoute;
    u32 count;

    parser.selectDriver(path);
    if (parser.nextToken() == SCB_PlayerMark) {
        v.x = parser.readFloat();
        v.y = parser.readFloat();
        v.z = parser.readFloat();
        parser.nextToken();
    }
    parser.expectToken(TOKEN_OPEN_BRACKET);
    count = parser.readInt();
    parser.expectToken(TOKEN_CLOSE_BRACKET);
    parser.expectToken(TOKEN_OPEN_BRACE);
    for (u32 i = 0; i < count; i++) {
        parser.nextToken();
        parser.nextToken();
        parser.expectToken(TOKEN_OPEN_BRACKET);
        u32 n = parser.readInt();
        parser.expectToken(TOKEN_CLOSE_BRACKET);
        strcpy(name, (char*)nextString(&parser));
        parser.expectToken(TOKEN_OPEN_BRACE);
        House* slot = owner->addHouse();
        slot->setName(name);
        for (u32 j = 0; j < n; j++) {
            u8* str = nextString(&parser);
            s32 value = parser.readInt();
            Name8_Copy(key, (char*)str);
            slot->addKey(key, value);
        }
        if (parser.nextToken() == SCB_Position) {
            v.x = parser.readFloat();
            v.y = parser.readFloat();
            v.z = parser.readFloat();
            slot->unk14 = v;
            parser.expectToken(TOKEN_CLOSE_BRACE);
        }
    }
    expectCloseBrace(&parser);
    parser.close();
}
