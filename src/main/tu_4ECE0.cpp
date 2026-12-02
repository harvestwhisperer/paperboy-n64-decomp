#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4C630.h"
#include "src/main/tu_4D0D0.h"
#include "src/main/tu_4ECE0.h"
#include "src/main/tu_DD50.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(6);
}

// Reads `<name>.SMB`: the effect names of sound set `slot`, each followed by token 0x29 or 0x2A
// (the effect's flag).
void func_8004E0E0(const char* name, u8 slot) {
    Unk_8004C74C* sets = D_80076D40;
    char path[16];
    GolBinParser parser;
    char effect[8];
    u32 count;
    u32 i;

    func_8000D5CC(path, name, "SMB");
    parser.selectDriver(path);
    parser.nextToken();
    parser.expectToken(7);
    count = parser.readInt();
    parser.expectToken(8);
    parser.expectToken(5);
    sets->func_8004C4D0(slot, count);
    for (i = 0; i < count; i++) {
        s32 flag;
        s32 token;
        parser.nextToken();
        flag = 0;
        func_8000D270(effect, (char*)nextString(&parser));
        token = parser.nextToken();
        if (token != 0x29) {
            flag = token == 0x2A;
        }
        sets->func_8004C4FC(effect, slot, i, flag);
    }
    expectCloseBrace(&parser);
    parser.close();
}
