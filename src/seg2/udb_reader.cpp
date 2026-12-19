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
#include "ids/tokens/udb.h"

// Reads the next string token (a virtual call through the parser).
static inline void nextString(GolFileParser* p) {
    p->nextToken();
}

static inline void setMode(Route* route, s32 mode) {
    route->mode = mode;
}

// Reads a level list (`LEVELS\*.UDB`): settings for gRoute (Mode1/Mode0, Threshold0..4), the
// round timings gSecondsPerSubscriber, gPerfectTimeBonus and gDeliveryTimeBonus, then `[count]`
// Levels of gLevelTable (made new with `create`, else the table's own), each a block of fields.
void Udb_Read(const char* path, s32 create) {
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
    {
        GolFileParser* p = &parser;
        p->expectToken(UDB_Route);
        p->expectToken(TOKEN_OPEN_BRACE);
    }
    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case UDB_Mode1:
                setMode(o, 1);
                break;
            case UDB_Mode0:
                setMode(o, 0);
                break;
            case UDB_Threshold0:
                o->setThreshold(0, parser.readInt());
                break;
            case UDB_Threshold1:
                o->setThreshold(1, parser.readInt());
                break;
            case UDB_Threshold2:
                o->setThreshold(2, parser.readInt());
                break;
            case UDB_Threshold3:
                o->setThreshold(3, parser.readInt());
                break;
            case UDB_Threshold4:
                o->setThreshold(4, parser.readInt());
                break;
        }
    }
    {
        GolFileParser* p = &parser;
        p->expectToken(UDB_SecondsPerSubscriber);
        gSecondsPerSubscriber = p->readInt();
        p->expectToken(UDB_PerfectTimeBonus);
        gPerfectTimeBonus = p->readInt();
        p->expectToken(UDB_DeliveryTimeBonus);
        gDeliveryTimeBonus = p->readInt();
        p->expectToken(UDB_Levels);
        p->expectToken(TOKEN_OPEN_BRACKET);
        p->readInt();
        count = p->intValue;
        p->expectToken(TOKEN_CLOSE_BRACKET);
        p->expectToken(TOKEN_OPEN_BRACE);
    }
    table = gLevelTable;
    noFlags = gGameSubContext->autoRun;
    for (i = 0; i < count; i++) {
        if (create) {
            level = table->addLevel();
        } else {
            level = table->levels[i];
        }
        parser.expectToken(TOKEN_OPEN_BRACE);
        while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case UDB_Title:
                    nextString(&parser);
                    level->setTitle((const char*)parser.stringValue);
                    break;
                case UDB_Level:
                    nextString(&parser);
                    Name8_Copy(name, (const char*)parser.stringValue);
                    Name8_ToBaseName(level->name, name);
                    break;
                case UDB_Track:
                    nextString(&parser);
                    Name8_Copy(name, (const char*)parser.stringValue);
                    Name8_ToBaseName(level->track, name);
                    break;
                case UDB_Number:
                    level->number = parser.readInt();
                    break;
                case UDB_UnlockScore: {
                    s32 v = parser.readInt();
                    if (noFlags) {
                        v = 0;
                    }
                    level->unlockScore = v;
                    break;
                }
                case UDB_TimeLimit:
                    level->timeLimit = parser.readInt();
                    if (noFlags) {
                        level->timeLimit = 1;
                    }
                    break;
                case UDB_HouseCount:
                    level->houseCount = parser.readInt();
                    break;
                case UDB_StartSubscribers:
                    level->startSubscribers = parser.readInt();
                    break;
                case UDB_Kind:
                    switch (parser.nextToken()) {
                        case UDB_Town:
                            level->kind = 0;
                            break;
                        case UDB_Stunt:
                            level->kind = 1;
                            break;
                        case UDB_Obstacle:
                            level->kind = 3;
                            break;
                        case UDB_Hunt:
                            level->kind = 2;
                            break;
                        case UDB_Chase:
                            level->kind = 4;
                            break;
                        case 0x3E:
                            level->kind = 5;
                            break;
                        case UDB_Boss:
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
                case UDB_BgColor1:
                    level->bgColor1.r = parser.readInt();
                    level->bgColor1.g = parser.readInt();
                    level->bgColor1.b = parser.readInt();
                    break;
                case UDB_BgColor2:
                    level->bgColor2.r = parser.readInt();
                    level->bgColor2.g = parser.readInt();
                    level->bgColor2.b = parser.readInt();
                    break;
                case UDB_BgColor3:
                    level->bgColor3.r = parser.readInt();
                    level->bgColor3.g = parser.readInt();
                    level->bgColor3.b = parser.readInt();
                    break;
                case UDB_BgColor4:
                    level->bgColor4.r = parser.readInt();
                    level->bgColor4.g = parser.readInt();
                    level->bgColor4.b = parser.readInt();
                    break;
                case 0x45:
                    level->allowsClockStop = 1;
                    break;
                case UDB_Untimed:
                    level->untimed = 1;
                    if (noFlags) {
                        level->untimed = 0;
                    }
                    break;
                case UDB_Grade1:
                    level->grade1 = parser.readInt();
                    break;
                case UDB_Grade2:
                    level->grade2 = parser.readInt();
                    break;
                case UDB_Grade3:
                    level->grade3 = parser.readInt();
                    break;
                case UDB_Picks: {
                    u8 n;
                    u8 j;
                    GolFileParser* p = &parser;
                    p->expectToken(TOKEN_OPEN_BRACKET);
                    n = p->readInt();
                    level->pickCount = n;
                    p->expectToken(TOKEN_CLOSE_BRACKET);
                    if (create) {
                        level->picks = new u8[n];
                    }
                    p->expectToken(TOKEN_OPEN_BRACE);
                    for (j = 0; j < n; j++) {
                        level->picks[j] = parser.readInt();
                    }
                    parser.expectToken(TOKEN_CLOSE_BRACE);
                    break;
                }
            }
        }
    }
    GolFileParser* p = &parser;
    p->expectToken(TOKEN_CLOSE_BRACE);
    parser.close();
}
