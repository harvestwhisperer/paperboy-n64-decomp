#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "src/main/name_utils.h"
#include "src/seg2/player.h"
#include "src/seg2/ocb_reader.h"
#include "ids/tokens/ocb.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads an `.OCB` file of object descriptions (`Descriptions [n] {`) into gObjectDescDb, each
// flagged with `flags`: per description its name, resource names, kind, spawn name, sound bank,
// class, type, options (Yes / No) and numbers, until `}`.
void Ocb_Read(const char* name, s32 flags) {
    GolBinParser parser;
    ObjectDescDb* db = gObjectDescDb;
    parser.selectDriver(name);
    u32 count;
    {
        GolFileParser* p = &parser;
        p->expectToken(OCB_Descriptions);
        p->expectToken(TOKEN_OPEN_BRACKET);
        count = p->readInt();
        p->expectToken(TOKEN_CLOSE_BRACKET);
        p->expectToken(TOKEN_OPEN_BRACE);
    }
    for (u32 i = 0; i < count; i++) {
        ObjectDesc* desc = db->add();
        desc->flags |= flags;
        parser.expectToken(TOKEN_OPEN_BRACE);
        u32 token;
        while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case OCB_Name:
                    desc->setName((char*)nextString(&parser));
                    break;
                case OCB_Model0:
                    Name8_Copy(desc->names[0].name[0], (char*)nextString(&parser));
                    break;
                case OCB_Model0b:
                    Name8_Copy(desc->names[0].name[1], (char*)nextString(&parser));
                    break;
                case OCB_Model1:
                    Name8_Copy(desc->names[1].name[0], (char*)nextString(&parser));
                    break;
                case OCB_Model1b:
                    Name8_Copy(desc->names[1].name[1], (char*)nextString(&parser));
                    break;
                case OCB_Model2:
                    Name8_Copy(desc->names[2].name[0], (char*)nextString(&parser));
                    break;
                case OCB_Model2b:
                    Name8_Copy(desc->names[2].name[1], (char*)nextString(&parser));
                    break;
                case OCB_Kind:
                    switch (token = parser.nextToken()) {
                        case OCB_Kind1:
                            desc->kind = 1;
                            break;
                        case OCB_Kind2:
                            desc->kind = 2;
                            break;
                        case OCB_Kind4:
                            desc->kind = 4;
                            break;
                        case OCB_Kind8:
                            desc->kind = 8;
                            break;
                        case OCB_Kind5:
                            desc->kind = 5;
                            break;
                        case OCB_Kind3:
                            desc->kind = 3;
                            break;
                        case OCB_Pulsing:
                            desc->kind = 9;
                            break;
                        default:
                            parser.parseError(0);
                            break;
                    }
                    break;
                case OCB_Spawn:
                    desc->setSpawnName((char*)nextString(&parser));
                    break;
                case OCB_SpawnCount:
                    desc->spawnCount = parser.readInt();
                    break;
                case OCB_Script:
                    desc->setScript((char*)nextString(&parser));
                    break;
                case OCB_SoundBank:
                    desc->setSoundBank((char*)nextString(&parser));
                    break;
                case OCB_Unk78:
                    switch (parser.nextToken()) {
                        case OCB_Unk78_1:
                            desc->unk60 = 1;
                            break;
                        case OCB_Unk78_6:
                            desc->unk60 = 6;
                            break;
                        case OCB_Unk78_5:
                            desc->unk60 = 5;
                            break;
                        case OCB_Unk78_3:
                            desc->unk60 = 3;
                            break;
                        case OCB_Unk78_9:
                            desc->unk60 = 9;
                            break;
                        case OCB_Unk78_2:
                            desc->unk60 = 2;
                            break;
                        case OCB_Unk78_7:
                            desc->unk60 = 7;
                            break;
                        case OCB_Unk78_8:
                            desc->unk60 = 8;
                            break;
                        case OCB_Unk78_4:
                            desc->unk60 = 4;
                            break;
                        case OCB_Unk78_10:
                            desc->unk60 = 10;
                            break;
                        default:
                            parser.parseError(0);
                            break;
                    }
                    break;
                case OCB_Unk52:
                    desc->unk7C = parser.readInt();
                    break;
                case OCB_Unk53:
                    desc->unk7D = parser.readInt();
                    break;
                case OCB_Class:
                    switch (parser.nextToken()) {
                        case OCB_Collide: desc->objectClass = 0x14; break;
                        case OCB_Backdrop: desc->objectClass = 9; break;
                        case OCB_Scripted: desc->objectClass = 0x12; break;
                        case OCB_Class13: desc->objectClass = 0xD; break;
                        case OCB_Class15: desc->objectClass = 0xF; break;
                        case OCB_Pulsing: desc->objectClass = 4; break;
                        case OCB_Newspaper: desc->objectClass = 0xE; break;
                        case OCB_Class16: desc->objectClass = 0x10; break;
                        case OCB_Player: desc->objectClass = 0xB; break;
                        case OCB_Collectable: desc->objectClass = 0xC; break;
                        case OCB_Class1: desc->objectClass = 1; break;
                        case OCB_Bright: desc->objectClass = 0xA; break;
                        case OCB_Class6: desc->objectClass = 6; break;
                        case OCB_CommandItem: desc->objectClass = 2; break;
                        case OCB_NameEntry: desc->objectClass = 3; break;
                        case OCB_ModelItem: desc->objectClass = 0x11; break;
                        case OCB_Slider: desc->objectClass = 0x15; break;
                        case OCB_SoundSlider: desc->objectClass = 5; break;
                        case OCB_OptionItem: desc->objectClass = 0x16; break;
                        case OCB_CaptionList: desc->objectClass = 8; break;
                        case OCB_CameraDriver: desc->objectClass = 0x17; break;
                        case OCB_ChaseCamera: desc->objectClass = 0x18; break;
                        case OCB_LevelSignItem: desc->objectClass = 7; break;
                        case OCB_LevelIntro: desc->objectClass = 0x19; break;
                        case OCB_Class26: desc->objectClass = 0x1A; break;
                        case OCB_Results: desc->objectClass = 0x1B; break;
                        case OCB_CaptionItem: desc->objectClass = 0x1C; break;
                        case OCB_TitleFlight: desc->objectClass = 0x1D; break;
                        case OCB_ScrollLines: desc->objectClass = 0x1E; break;
                        case OCB_Class31: desc->objectClass = 0x1F; break;
                        case OCB_PakMenu: desc->objectClass = 0x20; break;
                        default:
                            parser.parseError(0);
                            break;
                    }
                    break;
                case OCB_Unk7A:
                    desc->unk20 = 1;
                    break;
                case OCB_AllResources:
                    desc->flags &= ~0x4000;
                    break;
                case OCB_Unk4D:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->unk80 = 0;
                    }
                    break;
                case OCB_Unk38:
                    parser.nextToken();
                    break;
                case OCB_Unk4E:
                    parser.nextToken();
                    break;
                case OCB_Unk55:
                    desc->unk70 = parser.readInt();
                    break;
                case OCB_Unk6D:
                    desc->unk78 = parser.readInt();
                    break;
                case OCB_Unk2F:
                    desc->unk74 = parser.readInt();
                    break;
                case OCB_PassThrough:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->passThrough = 1;
                    }
                    break;
                case OCB_Unk3D:
                    nextString(&parser);
                    break;
                case OCB_Comment:
                    nextString(&parser);
                    break;
                case OCB_FullSize:
                    if (parser.nextToken() == OCB_No) {
                        desc->flags &= ~0x8000;
                    } else {
                        desc->flags |= 0x8000;
                    }
                    break;
                case OCB_Unk28:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->unk88 = 1;
                    }
                    break;
                case OCB_Upright:
                    if (parser.nextToken() == OCB_No) {
                        desc->flags |= 2;
                    } else {
                        desc->flags &= ~2;
                    }
                    break;
                case OCB_FollowsGround:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= 1;
                    }
                    break;
                case OCB_Unk61:
                    token = parser.nextToken();
                    if (token == OCB_Yes) {
                        desc->unk8C = 1;
                    } else if (token == OCB_No) {
                        desc->unk8C = 0;
                    }
                    break;
                case OCB_Points:
                    desc->points = parser.readInt();
                    break;
                case OCB_HasBbb:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= 0x400;
                    }
                    break;
                case OCB_Unk3A:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= 0x800;
                    }
                    break;
                case OCB_House:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= 0x1000;
                    }
                    break;
                case OCB_NoGroundTilt:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= 0x2000;
                    }
                    break;
                case OCB_Brightness:
                    desc->brightness = parser.readInt();
                    break;
            }
        }
    }
    GolFileParser* p = &parser;
    p->expectToken(TOKEN_CLOSE_BRACE);
    parser.close();
}
