#include "common.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/level_table.h"
#include "types/route.h"
#include "src/main/name_utils.h"
#include "src/seg2/udb_reader.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/player.h"

// Reads the next string token (a virtual call through the parser).
static inline void nextString(GolFileParser* p) {
    p->nextToken();
}

#ifdef NON_MATCHING
// Reads a level list (`LEVELS\*.UDB`): settings for gRoute (tokens 0x48..0x4E), the round
// timings gSecondsPerSubscriber/94/98 (0x30, 0x2F, 0x2E), then `[count]` levels of gLevelTable (made new with
// `create`, else the table's own), each a block of tokens 0x28..0x46.
void Udb_Read(const char* path, s32 create) {  // differs: draft from the control flow
    GolBinParser parser;
    char name[8];
    u32 count;
    Route* o;
    LevelTable* table;
    LevelInfo* level;
    s32 noFlags;
    u32 i;
    u32 token;

    o = gRoute;
    parser.selectDriver(path);
    parser.expectToken(0x47);
    parser.expectToken(5);
    while ((token = parser.nextToken()) != 6) {
        switch (token) {
            case 0x48:
                o->mode = 1;
                break;
            case 0x49:
                o->mode = 0;
                break;
            case 0x4A:
                o->setThreshold(0, (u8)parser.readInt());
                break;
            case 0x4B:
                o->setThreshold(1, (u8)parser.readInt());
                break;
            case 0x4C:
                o->setThreshold(2, (u8)parser.readInt());
                break;
            case 0x4D:
                o->setThreshold(3, (u8)parser.readInt());
                break;
            case 0x4E:
                o->setThreshold(4, (u8)parser.readInt());
                break;
        }
    }
    parser.expectToken(0x30);
    gSecondsPerSubscriber = parser.readInt();
    parser.expectToken(0x2F);
    gPerfectTimeBonus = parser.readInt();
    parser.expectToken(0x2E);
    gDeliveryTimeBonus = parser.readInt();
    parser.expectToken(0x27);
    parser.expectToken(7);
    parser.readInt();
    count = parser.intValue;
    parser.expectToken(8);
    parser.expectToken(5);
    table = gLevelTable;
    noFlags = gGameSubContext->unk10;
    for (i = 0; i < count; i++) {
        if (create) {
            level = table->addLevel();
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
                    Name8_Copy(name, (const char*)parser.stringValue);
                    Name8_ToBaseName(level->name, name);
                    break;
                case 0x2A:
                    nextString(&parser);
                    Name8_Copy(name, (const char*)parser.stringValue);
                    Name8_ToBaseName(level->track, name);
                    break;
                case 0x2B:
                    level->number = parser.readInt();
                    break;
                case 0x2C: {
                    s32 v = parser.readInt();
                    if (noFlags) {
                        v = 0;
                    }
                    level->unlockScore = v;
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
                    level->startSubscribers = parser.readInt();
                    break;
                case 0x33:
                    switch (parser.nextToken()) {
                        case 0x39:
                            level->kind = 0;
                            break;
                        case 0x3A:
                            level->kind = 1;
                            break;
                        case 0x3B:
                            level->kind = 3;
                            break;
                        case 0x3C:
                            level->kind = 2;
                            break;
                        case 0x3D:
                            level->kind = 4;
                            break;
                        case 0x3E:
                            level->kind = 5;
                            break;
                        case 0x3F:
                            level->kind = 7;
                            break;
                        case 0x40:
                            level->kind = 6;
                            break;
                    }
                    break;
                case 0x34:
                    level->unk28 = parser.readInt();
                    break;
                case 0x35:
                    level->bgColor1.r = parser.readInt();
                    level->bgColor1.g = parser.readInt();
                    level->bgColor1.b = parser.readInt();
                    break;
                case 0x36:
                    level->bgColor2.r = parser.readInt();
                    level->bgColor2.g = parser.readInt();
                    level->bgColor2.b = parser.readInt();
                    break;
                case 0x37:
                    level->bgColor3.r = parser.readInt();
                    level->bgColor3.g = parser.readInt();
                    level->bgColor3.b = parser.readInt();
                    break;
                case 0x38:
                    level->bgColor4.r = parser.readInt();
                    level->bgColor4.g = parser.readInt();
                    level->bgColor4.b = parser.readInt();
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
                    level->grade1 = parser.readInt();
                    break;
                case 0x42:
                    level->grade2 = parser.readInt();
                    break;
                case 0x43:
                    level->grade3 = parser.readInt();
                    break;
                case 0x46: {
                    u8 n;
                    u8 j;
                    parser.expectToken(7);
                    n = parser.readInt();
                    level->pickCount = n;
                    parser.expectToken(8);
                    if (create) {
                        level->picks = new u8[n];
                    }
                    parser.expectToken(5);
                    for (j = 0; j < n; j++) {
                        level->picks[j] = parser.readInt();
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
INCLUDE_ASM("src/seg2/udb_reader", Udb_Read);
#endif
