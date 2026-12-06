#include "common.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/unk_800B4860.h"
#include "types/unk_800F7678.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8F7D0.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_CA860.h"

// Reads the next string token (a virtual call through the parser).
static inline void nextString(GolFileParser* p) {
    p->nextToken();
}

#ifdef NON_MATCHING
// Reads a level list (`LEVELS\*.UDB`): settings for D_80128720 (tokens 0x48..0x4E), the round
// timings D_80127490/94/98 (0x30, 0x2F, 0x2E), then `[count]` levels of D_80127330 (made new with
// `create`, else the table's own), each a block of tokens 0x28..0x46.
void func_800C73F0(const char* path, s32 create) {  // differs: draft from the control flow
    GolBinParser parser;
    char name[8];
    u32 count;
    Unk_800F7678* o;
    Unk_800B4860* table;
    Unk_800CDEF0* level;
    s32 noFlags;
    u32 i;
    u32 token;

    o = D_80128720;
    parser.selectDriver(path);
    parser.expectToken(0x47);
    parser.expectToken(5);
    while ((token = parser.nextToken()) != 6) {
        switch (token) {
            case 0x48:
                o->unkB10 = 1;
                break;
            case 0x49:
                o->unkB10 = 0;
                break;
            case 0x4A:
                o->func_800F6EC4(0, (u8)parser.readInt());
                break;
            case 0x4B:
                o->func_800F6EC4(1, (u8)parser.readInt());
                break;
            case 0x4C:
                o->func_800F6EC4(2, (u8)parser.readInt());
                break;
            case 0x4D:
                o->func_800F6EC4(3, (u8)parser.readInt());
                break;
            case 0x4E:
                o->func_800F6EC4(4, (u8)parser.readInt());
                break;
        }
    }
    parser.expectToken(0x30);
    D_80127490 = parser.readInt();
    parser.expectToken(0x2F);
    D_80127494 = parser.readInt();
    parser.expectToken(0x2E);
    D_80127498 = parser.readInt();
    parser.expectToken(0x27);
    parser.expectToken(7);
    parser.readInt();
    count = parser.intValue;
    parser.expectToken(8);
    parser.expectToken(5);
    table = D_80127330;
    noFlags = D_8006AB10->unk10;
    for (i = 0; i < count; i++) {
        if (create) {
            level = table->func_800CDA70();
        } else {
            level = table->levels[i];
        }
        parser.expectToken(5);
        while ((token = parser.nextToken()) != 6) {
            switch (token) {
                case 0x28:
                    nextString(&parser);
                    level->func_800CDE30((const char*)parser.stringValue);
                    break;
                case 0x29:
                    nextString(&parser);
                    func_8000D270(name, (const char*)parser.stringValue);
                    func_8000D2FC(level->name, name);
                    break;
                case 0x2A:
                    nextString(&parser);
                    func_8000D270(name, (const char*)parser.stringValue);
                    func_8000D2FC(level->unkC, name);
                    break;
                case 0x2B:
                    level->unk14 = parser.readInt();
                    break;
                case 0x2C: {
                    s32 v = parser.readInt();
                    if (noFlags) {
                        v = 0;
                    }
                    level->unk18 = v;
                    break;
                }
                case 0x31:
                    level->unk1C = parser.readInt();
                    if (noFlags) {
                        level->unk1C = 1;
                    }
                    break;
                case 0x2D:
                    level->unk2C = parser.readInt();
                    break;
                case 0x32:
                    level->unk20 = parser.readInt();
                    break;
                case 0x33:
                    switch (parser.nextToken()) {
                        case 0x39:
                            level->unk24 = 0;
                            break;
                        case 0x3A:
                            level->unk24 = 1;
                            break;
                        case 0x3B:
                            level->unk24 = 3;
                            break;
                        case 0x3C:
                            level->unk24 = 2;
                            break;
                        case 0x3D:
                            level->unk24 = 4;
                            break;
                        case 0x3E:
                            level->unk24 = 5;
                            break;
                        case 0x3F:
                            level->unk24 = 7;
                            break;
                        case 0x40:
                            level->unk24 = 6;
                            break;
                    }
                    break;
                case 0x34:
                    level->unk28 = parser.readInt();
                    break;
                case 0x35:
                    level->unk44.r = parser.readInt();
                    level->unk44.g = parser.readInt();
                    level->unk44.b = parser.readInt();
                    break;
                case 0x36:
                    level->unk48.r = parser.readInt();
                    level->unk48.g = parser.readInt();
                    level->unk48.b = parser.readInt();
                    break;
                case 0x37:
                    level->unk4C.r = parser.readInt();
                    level->unk4C.g = parser.readInt();
                    level->unk4C.b = parser.readInt();
                    break;
                case 0x38:
                    level->unk50.r = parser.readInt();
                    level->unk50.g = parser.readInt();
                    level->unk50.b = parser.readInt();
                    break;
                case 0x45:
                    level->unk54 = 1;
                    break;
                case 0x44:
                    level->unk58 = 1;
                    if (noFlags) {
                        level->unk58 = 0;
                    }
                    break;
                case 0x41:
                    level->unk30 = parser.readInt();
                    break;
                case 0x42:
                    level->unk34 = parser.readInt();
                    break;
                case 0x43:
                    level->unk38 = parser.readInt();
                    break;
                case 0x46: {
                    u8 n;
                    u8 j;
                    parser.expectToken(7);
                    n = parser.readInt();
                    level->unk3C = n;
                    parser.expectToken(8);
                    if (create) {
                        level->unk40 = new u8[n];
                    }
                    parser.expectToken(5);
                    for (j = 0; j < n; j++) {
                        level->unk40[j] = parser.readInt();
                    }
                    parser.expectToken(6);
                    break;
                }
            }
        }
    }
    parser.expectToken(6);
    parser.close();
}
#else
INCLUDE_ASM("src/seg2/tu_8F7D0", func_800C73F0);
#endif
