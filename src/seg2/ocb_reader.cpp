#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "src/main/name_utils.h"
#include "src/seg2/player.h"
#include "src/seg2/ocb_reader.h"
#include "ids/objects.h"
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
                        case OCB_Animal:
                            desc->kind = OBJKIND_ANIMAL;
                            break;
                        case OCB_Person:
                            desc->kind = OBJKIND_PERSON;
                            break;
                        case OCB_Prop:
                            desc->kind = OBJKIND_PROP;
                            break;
                        case OCB_Vehicle:
                            desc->kind = OBJKIND_VEHICLE;
                            break;
                        case OCB_Structure:
                            desc->kind = OBJKIND_STRUCTURE;
                            break;
                        case OCB_UiKind:
                            desc->kind = OBJKIND_UI;
                            break;
                        case OCB_Pulsing:
                            desc->kind = OBJKIND_SKY;
                            break;
                        default:
                            parser.parseError(PARSEERR_SYNTAX);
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
                            parser.parseError(PARSEERR_SYNTAX);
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
                        case OCB_Collide: desc->objectClass = OBJCLASS_COLLIDE; break;
                        case OCB_Backdrop: desc->objectClass = OBJCLASS_BACKDROP; break;
                        case OCB_Scripted: desc->objectClass = OBJCLASS_SCRIPTED; break;
                        case OCB_VehicleObject: desc->objectClass = OBJCLASS_VEHICLE; break;
                        case OCB_CharacterObject: desc->objectClass = OBJCLASS_CHARACTER; break;
                        case OCB_Pulsing: desc->objectClass = OBJCLASS_PULSING; break;
                        case OCB_Newspaper: desc->objectClass = OBJCLASS_NEWSPAPER; break;
                        case OCB_Class16: desc->objectClass = 16; break;
                        case OCB_Player: desc->objectClass = OBJCLASS_PLAYER; break;
                        case OCB_Collectable: desc->objectClass = OBJCLASS_COLLECTABLE; break;
                        case OCB_Class1: desc->objectClass = 1; break;
                        case OCB_Bright: desc->objectClass = OBJCLASS_BRIGHT; break;
                        case OCB_HouseObject: desc->objectClass = OBJCLASS_HOUSE; break;
                        case OCB_CommandItem: desc->objectClass = OBJCLASS_UI_COMMAND; break;
                        case OCB_NameEntry: desc->objectClass = OBJCLASS_UI_NAME_ENTRY; break;
                        case OCB_ModelItem: desc->objectClass = OBJCLASS_UI_MODEL; break;
                        case OCB_Slider: desc->objectClass = OBJCLASS_UI_SLIDER; break;
                        case OCB_SoundSlider: desc->objectClass = OBJCLASS_UI_SOUND_SLIDER; break;
                        case OCB_OptionItem: desc->objectClass = OBJCLASS_UI_OPTION; break;
                        case OCB_CaptionList: desc->objectClass = OBJCLASS_UI_CAPTION_LIST; break;
                        case OCB_CameraDriver: desc->objectClass = OBJCLASS_CAMERA_DRIVER; break;
                        case OCB_ChaseCamera: desc->objectClass = OBJCLASS_CHASE_CAMERA; break;
                        case OCB_LevelSignItem: desc->objectClass = OBJCLASS_UI_LEVEL_SIGN; break;
                        case OCB_LevelIntro: desc->objectClass = OBJCLASS_UI_LEVEL_INTRO; break;
                        case OCB_Class26: desc->objectClass = 26; break;
                        case OCB_Results: desc->objectClass = OBJCLASS_UI_RESULTS; break;
                        case OCB_CaptionItem: desc->objectClass = OBJCLASS_UI_CAPTION; break;
                        case OCB_TitleFlight: desc->objectClass = OBJCLASS_UI_TITLE_FLIGHT; break;
                        case OCB_ScrollLines: desc->objectClass = OBJCLASS_UI_SCROLL_LINES; break;
                        case OCB_BackgroundItem: desc->objectClass = OBJCLASS_UI_BACKGROUND; break;
                        case OCB_PakMenu: desc->objectClass = OBJCLASS_UI_PAK_MENU; break;
                        default:
                            parser.parseError(PARSEERR_SYNTAX);
                            break;
                    }
                    break;
                case OCB_OwnModel:
                    desc->ownModel = 1;
                    break;
                case OCB_AllResources:
                    desc->flags &= ~OBJDESC_NO_TEXTURES;
                    break;
                case OCB_Fixed:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->movable = 0;
                    }
                    break;
                case OCB_Unk38:
                    parser.nextToken();
                    break;
                case OCB_Unk4E:
                    parser.nextToken();
                    break;
                case OCB_Mass:
                    desc->mass = parser.readInt();
                    break;
                case OCB_SlamSpeed:
                    desc->slamSpeed = parser.readInt();
                    break;
                case OCB_BumpSpeed:
                    desc->bumpSpeed = parser.readInt();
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
                        desc->flags &= ~OBJDESC_FULL_SIZE;
                    } else {
                        desc->flags |= OBJDESC_FULL_SIZE;
                    }
                    break;
                case OCB_AlwaysActive:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->alwaysActive = 1;
                    }
                    break;
                case OCB_Upright:
                    if (parser.nextToken() == OCB_No) {
                        desc->flags |= OBJDESC_NOT_UPRIGHT;
                    } else {
                        desc->flags &= ~OBJDESC_NOT_UPRIGHT;
                    }
                    break;
                case OCB_FollowsGround:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= OBJDESC_FOLLOWS_GROUND;
                    }
                    break;
                case OCB_FacePath:
                    token = parser.nextToken();
                    if (token == OCB_Yes) {
                        desc->facePath = 1;
                    } else if (token == OCB_No) {
                        desc->facePath = 0;
                    }
                    break;
                case OCB_Points:
                    desc->points = parser.readInt();
                    break;
                case OCB_HasBbb:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= OBJDESC_HAS_BBB;
                    }
                    break;
                case OCB_Unk3A:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= OBJDESC_800;
                    }
                    break;
                case OCB_House:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= OBJDESC_HOUSE;
                    }
                    break;
                case OCB_NoGroundTilt:
                    if (parser.nextToken() == OCB_Yes) {
                        desc->flags |= OBJDESC_NO_GROUND_TILT;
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
