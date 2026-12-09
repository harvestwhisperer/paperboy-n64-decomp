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

#ifdef NON_MATCHING
// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads a three-float vector.
static inline void readVec(GolFileParser* parser, EffectRecordVec3* v) {
    v->x = parser->readFloat();
    v->y = parser->readFloat();
    v->z = parser->readFloat();
}

// Reads the effect database (`Master.EDB`) into gEffectDatabase: sections of `[n]` records, each
// `{ Name name ... }`: Particles, Type1s, Type2s, Type4s, Models, PaletteCycles and Trails.
// Spread is read in 1/256 units.
void Edb_Read(const char* path) {  // differs: 11 instructions short; section and case layout, registers
    char name[8];
    u32 token;
    GolBinParser parser;
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    EffectDatabase* db = gEffectDatabase;
    f32 colorScale = 0.00390625f;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case EDB_Particles: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                ParticleEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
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
                                readVec(p, &rec->unk48);
                                break;
                            case EDB_Velocity:
                                readVec(p, &rec->unk54);
                                break;
                            case EDB_Spread:
                                rec->unk60.x = parser.readFloat() * colorScale;
                                rec->unk60.y = parser.readFloat() * colorScale;
                                rec->unk60.z = parser.readFloat() * colorScale;
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk6C, (char*)nextString(p));
                                break;
                            case EDB_Offset:
                                readVec(p, &rec->unk74);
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
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                EffectType1Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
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
                                Name8_Copy(rec->unk30, (char*)nextString(p));
                                break;
                            case EDB_Offset:
                                readVec(p, &rec->unk38);
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Type2s: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                EffectType2Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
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
                                Name8_Copy(rec->unk2C, (char*)nextString(p));
                                break;
                            case EDB_Offset:
                                readVec(p, &rec->unk38);
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Type4s: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                EffectType4Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addType4(name);
                                break;
                            case 0x40:
                                readVec(p, &rec->unk28);
                                break;
                            case 0x41:
                                readVec(p, &rec->unk34);
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_Models: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                ModelEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addModel(name);
                                break;
                            case EDB_Model:
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                            case 0x3E:
                                *(f32*)&rec->unk28 = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->unk0 = parser.nextToken();
                                break;
                            case EDB_Offset:
                                readVec(p, &rec->unk30);
                                break;
                        }
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case EDB_PaletteCycles: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                PaletteCycleRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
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
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 n = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                TrailEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case EDB_Name:
                                Name8_Copy(name, (char*)nextString(p));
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
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                            case EDB_Offset:
                                readVec(p, &rec->unk70);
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
#else
INCLUDE_ASM("src/seg2/edb_reader", Edb_Read);
#endif
