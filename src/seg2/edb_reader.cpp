#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/effect_database.h"
#include "types/particle_effect_record.h"
#include "types/effect_type2_record.h"
#include "types/effect_type4_record.h"
#include "types/model_effect_record.h"
#include "types/palette_cycle_record.h"
#include "types/trail_effect_record.h"
#include "src/main/name_utils.h"
#include "src/seg2/effect_database.h"
#include "src/seg2/edb_reader.h"
#include "ids/tokens/edb.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads the effect database (`Master.EDB`) into gEffectDatabase: sections of `[n]` records, each
// `{ Name name ... }`: Particles, Type1s, Type2s, Type4s, Models, PaletteCycles and Trails.
// Spread is read in 1/256 units.
void Edb_Read(const char* path) {
    GolBinParser parser;
    char name[8];
    u32 token;
    u32 i;
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    EffectDatabase* db = gEffectDatabase;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case EDB_Particles: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                ParticleEffectRecord* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addParticle(name);
                                break;
                            case EDB_Width:
                                rec->unk28 = parser.readFloat();
                                break;
                            case EDB_WidthGrowth:
                                rec->unk2C = parser.readFloat();
                                break;
                            case EDB_Height:
                                rec->unk30 = parser.readFloat();
                                break;
                            case EDB_HeightGrowth:
                                rec->unk34 = parser.readFloat();
                                break;
                            case EDB_Radius:
                                rec->unk38 = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk3C = parser.readInt();
                                break;
                            case EDB_EmitPeriod:
                                rec->unk40 = parser.readInt();
                                break;
                            case EDB_Count:
                                rec->unk44 = parser.readInt();
                                break;
                            case EDB_Acceleration:
                                rec->unk48.x = parser.readFloat();
                                rec->unk48.y = parser.readFloat();
                                rec->unk48.z = parser.readFloat();
                                break;
                            case EDB_Velocity:
                                rec->unk54.x = parser.readFloat();
                                rec->unk54.y = parser.readFloat();
                                rec->unk54.z = parser.readFloat();
                                break;
                            case EDB_Spread:
                                rec->unk60.x = parser.readFloat() * 0.00390625f;
                                rec->unk60.y = parser.readFloat() * 0.00390625f;
                                rec->unk60.z = parser.readFloat() * 0.00390625f;
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk6C, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->unk74.x = parser.readFloat();
                                rec->unk74.y = parser.readFloat();
                                rec->unk74.z = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x3C:
                                *(s32*)&rec->unk20[4] = parser.nextToken();
                                break;
                            case EDB_Steer:
                                rec->unk80 = 1;
                                rec->unk84 = parser.readFloat();
                                rec->unk88 = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Type1s: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                EffectType1Record* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addType1(name);
                                break;
                            case 0x38:
                                *(f32*)&rec->unk24 = parser.readFloat();
                                break;
                            case EDB_Scale:
                                *(f32*)&rec->unk28 = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk2C = parser.readInt();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk30, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->unk38.x = parser.readFloat();
                                rec->unk38.y = parser.readFloat();
                                rec->unk38.z = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Type2s: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                EffectType2Record* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addType2(name);
                                break;
                            case 0x3B:
                                rec->unk20 = parser.readInt();
                                break;
                            case 0x3C:
                                rec->unk24 = parser.nextToken();
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x3E:
                                *(f32*)&rec->unk34 = parser.readFloat();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk2C, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->unk38.x = parser.readFloat();
                                rec->unk38.y = parser.readFloat();
                                rec->unk38.z = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Type4s: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                EffectType4Record* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addType4(name);
                                break;
                            case 0x40:
                                rec->unk28.x = parser.readFloat();
                                rec->unk28.y = parser.readFloat();
                                rec->unk28.z = parser.readFloat();
                                break;
                            case 0x41:
                                rec->unk34.x = parser.readFloat();
                                rec->unk34.y = parser.readFloat();
                                rec->unk34.z = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk20, (char*)nextString(&parser));
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Models: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                ModelEffectRecord* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addModel(name);
                                break;
                            case EDB_Model:
                                Name8_Copy(rec->unk20, (char*)nextString(&parser));
                                break;
                            case 0x3E:
                                *(f32*)&rec->unk28 = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case EDB_Offset:
                                rec->unk30.x = parser.readFloat();
                                rec->unk30.y = parser.readFloat();
                                rec->unk30.z = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_PaletteCycles: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                PaletteCycleRecord* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addPaletteCycle(name);
                                break;
                            case EDB_First:
                                rec->unk20 = parser.readInt();
                                break;
                            case EDB_Last:
                                rec->unk24 = parser.readInt();
                                break;
                            case EDB_Rate:
                                rec->unk28 = parser.readInt();
                                break;
                            case EDB_Texture:
                                rec->unk2C = parser.readInt();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Trails: {
                p->expectToken(TOKEN_OPEN_BRACKET);
                u32 n = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                TrailEffectRecord* rec = NULL;
                for (i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(&parser));
                                rec = db->addTrail(name);
                                break;
                            case EDB_Sections:
                                rec->unk28 = parser.readInt();
                                break;
                            case EDB_TrailWidth:
                                rec->unk2C = parser.readInt();
                                break;
                            case EDB_Steps:
                                rec->unk30 = parser.readInt();
                                break;
                            case EDB_Scale:
                                rec->unk34 = parser.readFloat();
                                break;
                            case EDB_Offsets:
                                for (u32 j = 0; j < (u32)rec->unk2C; j++) {
                                    rec->unk38[j].unk0 = parser.readFloat();
                                    *(f32*)&rec->unk38[j].unk4 = parser.readFloat();
                                }
                                break;
                            case EDB_Curve:
                                rec->unk68 = parser.readFloat();
                                *(f32*)&rec->unk6C = parser.readFloat();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk20, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->unk70.x = parser.readFloat();
                                rec->unk70.y = parser.readFloat();
                                rec->unk70.z = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
        }
    }
    parser.close();
}
