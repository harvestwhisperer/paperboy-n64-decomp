#include "common.h"
#include "types/sfx.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "src/main/gol_stream.h"
#include "src/main/sfx_handle.h"
#include "src/main/sfx_registry.h"
#include "src/main/srb_reader.h"
#include "src/main/name_utils.h"
#include "src/seg2/cheat_codes.h"

#ifdef NON_MATCHING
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
// up in the table gSfxRegistry and stored in `sounds`. The SCREAM and THUNK cheats replace the
// sounds of kinds 0 and 1 with "SCREAM" or "METALBIG".
void SfxBank_ReadSrb(const char* name, void* sounds) {  // differs: the count is copied to $s1 two instructions later
    char path[16];
    GolBinParser parser;
    char effect[8];
    s32 count;
    u16 i;
    void* table;

    Name8_MakeFileName(path, name, "SRB");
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
    ((SfxBank*)sounds)->allocate(count);
    table = gSfxRegistry;
    i = count;
    while (--i != 0xFFFF) {
        s32 token = parser.nextToken();
        Name8_Copy(effect, (char*)nextString(&parser));
        if (gCheatCodes->scream != 0 && (u32)(token - 0x29) < 2) {
            Name8_Copy(effect, "SCREAM");
        }
        if (gCheatCodes->thunk != 0 && (u32)(token - 0x29) < 2) {
            Name8_Copy(effect, "METALBIG");
        }
        ((SfxBank*)sounds)->setEntry(i, token - 0x29, ((SfxRegistry*)table)->findInSet(name, effect));
    }
    expectCloseBrace(&parser);
    parser.close();
    GolStream::setCurrentDir("GAMEDATA");
}
#else
INCLUDE_ASM("src/main/srb_reader", SfxBank_ReadSrb);
#endif

INCLUDE_RODATA("src/main/srb_reader", D_80005544);

INCLUDE_RODATA("src/main/srb_reader", D_80005550);

INCLUDE_RODATA("src/main/srb_reader", D_80005558);
