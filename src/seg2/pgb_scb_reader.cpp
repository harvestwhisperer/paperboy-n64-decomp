#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/pgb_scb_reader.h"
#include "src/seg2/player.h"
#include "src/seg2/ground_table.h"
#include "src/main/name_utils.h"
#include "types/ground_table.h"
#include "types/route.h"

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
    parser->expectToken(6);
}

// Reads the records of the table gGroundTable (ground_table) from path: per record tokens 0x28 name
// and word, 0x29 a second name, 0x2A..0x2F floats and a flag.
void Pgb_Read(const char* path) {
    GolBinParser parser;
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    p->expectToken(0x27);
    p->expectToken(7);
    p->readInt();
    u32 count = intValue(p);
    p->expectToken(8);
    p->expectToken(5);
    GroundTable* table = gGroundTable;
    u32 i = 0;
    table->allocEntries(count);
    for (; i < count; i++) {
        parser.expectToken(5);
        GroundType* rec = table->getEntry(i);
        u32 token;
        while ((token = parser.nextToken()) != 6) {
            switch (token) {
                case 0x28:
                    strncpy(rec->name, (char*)nextString(&parser), 8);
                    rec->unk0 = parser.nextToken();
                    break;
                case 0x29:
                    strncpy(rec->name2, (char*)nextString(&parser), 8);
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
                case 0x2D:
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

// Reads path into gRoute's slots (route): an optional vector (token 0x2F), then per slot
// a name, `[n]` (key, value) pairs and an optional vector (token 0x2E) for its unk14.
void Scb_Read(const char* path) {
    Vec3f v;
    GolBinParser parser;
    char name[512];
    char key[8];
    Route* owner = gRoute;
    u32 count;

    parser.selectDriver(path);
    if (parser.nextToken() == 0x2F) {
        v.x = parser.readFloat();
        v.y = parser.readFloat();
        v.z = parser.readFloat();
        parser.nextToken();
    }
    parser.expectToken(7);
    count = parser.readInt();
    parser.expectToken(8);
    parser.expectToken(5);
    for (u32 i = 0; i < count; i++) {
        parser.nextToken();
        parser.nextToken();
        parser.expectToken(7);
        u32 n = parser.readInt();
        parser.expectToken(8);
        strcpy(name, (char*)nextString(&parser));
        parser.expectToken(5);
        House* slot = owner->addHouse();
        slot->setName(name);
        for (u32 j = 0; j < n; j++) {
            u8* str = nextString(&parser);
            s32 value = parser.readInt();
            Name8_Copy(key, (char*)str);
            slot->addKey(key, value);
        }
        if (parser.nextToken() == 0x2E) {
            v.x = parser.readFloat();
            v.y = parser.readFloat();
            v.z = parser.readFloat();
            slot->unk14 = v;
            parser.expectToken(6);
        }
    }
    expectCloseBrace(&parser);
    parser.close();
}
