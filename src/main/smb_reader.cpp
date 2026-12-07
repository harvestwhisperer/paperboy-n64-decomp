#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/sound_front_end.h"
#include "src/main/sfx_voice.h"
#include "src/main/sfx_set_table.h"
#include "src/main/smb_reader.h"
#include "src/main/name_utils.h"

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
void SfxSet_ReadSmb(const char* name, u8 slot) {
    SfxSetTable* sets = gSfxSetTable;
    char path[16];
    GolBinParser parser;
    char effect[8];
    u32 count;
    u32 i;

    Name8_MakeFileName(path, name, "SMB");
    parser.selectDriver(path);
    parser.nextToken();
    parser.expectToken(7);
    count = parser.readInt();
    parser.expectToken(8);
    parser.expectToken(5);
    sets->allocateNames(slot, count);
    for (i = 0; i < count; i++) {
        s32 flag;
        s32 token;
        parser.nextToken();
        flag = 0;
        Name8_Copy(effect, (char*)nextString(&parser));
        token = parser.nextToken();
        if (token != 0x29) {
            flag = token == 0x2A;
        }
        sets->setEffectName(effect, slot, i, flag);
    }
    expectCloseBrace(&parser);
    parser.close();
}
