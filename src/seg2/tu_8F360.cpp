#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/tu_8F360.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_DB5B0.h"
#include "src/main/tu_DD50.h"
#include "types/unk_801133E8.h"
#include "types/unk_800F7678.h"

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

// Reads the records of the table D_80129050 (tu_DB5B0) from path: per record tokens 0x28 name
// and word, 0x29 a second name, 0x2A..0x2F floats and a flag.
void func_800C6F80(const char* path) {
    GolBinParser parser;
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    p->expectToken(0x27);
    p->expectToken(7);
    p->readInt();
    u32 count = intValue(p);
    p->expectToken(8);
    p->expectToken(5);
    Unk_801133E8* table = D_80129050;
    u32 i = 0;
    table->func_8011330C(count);
    for (; i < count; i++) {
        parser.expectToken(5);
        Unk_801131D0* rec = table->func_80113210(i);
        u32 token;
        while ((token = parser.nextToken()) != 6) {
            switch (token) {
                case 0x28:
                    strncpy(rec->unk10, (char*)nextString(&parser), 8);
                    rec->unk0 = parser.nextToken();
                    break;
                case 0x29:
                    strncpy(rec->unk18, (char*)nextString(&parser), 8);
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

// Reads path into D_80128720's slots (tu_BE2F0): an optional vector (token 0x2F), then per slot
// a name, `[n]` (key, value) pairs and an optional vector (token 0x2E) for its unk14.
void func_800C7180(const char* path) {
    Vec3f v;
    GolBinParser parser;
    char name[512];
    char key[8];
    Unk_800F7678* owner = D_80128720;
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
        Unk_800F7678_Entry* slot = owner->func_800F7678();
        slot->func_800F60D0(name);
        for (u32 j = 0; j < n; j++) {
            u8* str = nextString(&parser);
            s32 value = parser.readInt();
            func_8000D270(key, (char*)str);
            slot->func_800F6698(key, value);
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
