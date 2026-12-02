#include "common.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "src/main/tu_43DD0.h"
#include "src/main/tu_4DF80.h"
#include "src/main/tu_4E790.h"
#include "src/main/tu_4EE50.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_B00E0.h"

#ifdef NON_MATCHING
inline void GolStream::setCurrentDir(const char* src) {
    if (src) {
        strncpy(D_80076404, src, 256);
        D_80076404[255] = '\0';
    } else {
        D_80076404[0] = '\0';
    }
}

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(6);
}

// Reads `<name>.SRB` if it exists: per entry a kind (token 0x29 + kind) and a sound name, looked
// up in the table D_80076D80 and stored in `sounds`. Two game flags replace the sounds of kinds
// 0 and 1 with "SCREAM" or "METALBIG". The flags lie past Unk_80128620's known fields (read
// through a word index here until the struct has them).
void func_8004E250(const char* name, void* sounds) {  // differs: the count is copied to $s1 two instructions later
    char path[16];
    GolBinParser parser;
    char effect[8];
    s32 count;
    u16 i;
    void* table;

    func_8000D5CC(path, name, "SRB");
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    if (GolStream::findFile(path) == 8) {
        GolStream::setCurrentDir("GAMEDATA");
        return;
    }
    parser.selectDriver(path);
    parser.nextToken();
    parser.expectToken(7);
    count = parser.readInt();
    parser.expectToken(8);
    parser.expectToken(5);
    func_8004D6B8(sounds, count);
    table = D_80076D80;
    i = count;
    while (--i != 0xFFFF) {
        s32 token = parser.nextToken();
        func_8000D270(effect, (char*)nextString(&parser));
        if (((u32*)D_80128620)[0x24C / 4] != 0 && (u32)(token - 0x29) < 2) {
            func_8000D270(effect, "SCREAM");
        }
        if (((u32*)D_80128620)[0x250 / 4] != 0 && (u32)(token - 0x29) < 2) {
            func_8000D270(effect, "METALBIG");
        }
        func_8004D5F0(sounds, i, token - 0x29, func_8004DBAC(table, name, effect));
    }
    expectCloseBrace(&parser);
    parser.close();
    GolStream::setCurrentDir("GAMEDATA");
}
#else
INCLUDE_ASM("src/main/tu_4EE50", func_8004E250);
#endif

INCLUDE_RODATA("src/main/tu_4EE50", D_80005544);

INCLUDE_RODATA("src/main/tu_4EE50", D_80005550);

INCLUDE_RODATA("src/main/tu_4EE50", D_80005558);
