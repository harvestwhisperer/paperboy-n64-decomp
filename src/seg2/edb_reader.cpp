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
                                rec->width = parser.readFloat();
                                break;
                            case EDB_WidthGrowth:
                                rec->widthGrowth = parser.readFloat();
                                break;
                            case EDB_Height:
                                rec->height = parser.readFloat();
                                break;
                            case EDB_HeightGrowth:
                                rec->heightGrowth = parser.readFloat();
                                break;
                            case EDB_Radius:
                                rec->radius = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk3C = parser.readInt();
                                break;
                            case EDB_EmitPeriod:
                                rec->emitPeriod = parser.readInt();
                                break;
                            case EDB_Count:
                                rec->count = parser.readInt();
                                break;
                            case EDB_Acceleration:
                                rec->accel.x = parser.readFloat();
                                rec->accel.y = parser.readFloat();
                                rec->accel.z = parser.readFloat();
                                break;
                            case EDB_Velocity:
                                rec->velocity.x = parser.readFloat();
                                rec->velocity.y = parser.readFloat();
                                rec->velocity.z = parser.readFloat();
                                break;
                            case EDB_Spread:
                                rec->spread.x = parser.readFloat() * 0.00390625f;
                                rec->spread.y = parser.readFloat() * 0.00390625f;
                                rec->spread.z = parser.readFloat() * 0.00390625f;
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->resource, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->offset.x = parser.readFloat();
                                rec->offset.y = parser.readFloat();
                                rec->offset.z = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->mode = parser.nextToken();
                                break;
                            case 0x3C:
                                rec->unk24 = parser.nextToken();
                                break;
                            case EDB_Steer:
                                rec->steer = 1;
                                rec->steerMaxSpeed = parser.readFloat();
                                rec->steerStrength = parser.readFloat();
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
                            case EDB_BillboardWidth:
                                rec->width = parser.readFloat();
                                break;
                            case EDB_Scale:
                                rec->height = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk2C = parser.readInt();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->resource, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->offset.x = parser.readFloat();
                                rec->offset.y = parser.readFloat();
                                rec->offset.z = parser.readFloat();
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
                                rec->mode = parser.nextToken();
                                break;
                            case 0x3E:
                                rec->unk34 = parser.readFloat();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->resource, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->offset.x = parser.readFloat();
                                rec->offset.y = parser.readFloat();
                                rec->offset.z = parser.readFloat();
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
                                rec->mode = parser.nextToken();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->resource, (char*)nextString(&parser));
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
                                Name8_Copy(rec->model, (char*)nextString(&parser));
                                break;
                            case 0x3E:
                                rec->unk28 = parser.readFloat();
                                break;
                            case EDB_Mode:
                                rec->mode = parser.nextToken();
                                break;
                            case EDB_Offset:
                                rec->offset.x = parser.readFloat();
                                rec->offset.y = parser.readFloat();
                                rec->offset.z = parser.readFloat();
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
                                rec->first = parser.readInt();
                                break;
                            case EDB_Last:
                                rec->last = parser.readInt();
                                break;
                            case EDB_Rate:
                                rec->rate = parser.readInt();
                                break;
                            case EDB_Texture:
                                rec->texture = parser.readInt();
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
                                rec->sections = parser.readInt();
                                break;
                            case EDB_TrailWidth:
                                rec->width = parser.readInt();
                                break;
                            case EDB_Steps:
                                rec->steps = parser.readInt();
                                break;
                            case EDB_Scale:
                                rec->scale = parser.readFloat();
                                break;
                            case EDB_Offsets:
                                for (u32 j = 0; j < (u32)rec->width; j++) {
                                    rec->offsets[j].y = parser.readFloat();
                                    rec->offsets[j].z = parser.readFloat();
                                }
                                break;
                            case EDB_Curve:
                                rec->curveLift = parser.readFloat();
                                rec->curveBulge = parser.readFloat();
                                break;
                            case EDB_Resource:
                                Name8_Copy(rec->resource, (char*)nextString(&parser));
                                break;
                            case EDB_Offset:
                                rec->offset.x = parser.readFloat();
                                rec->offset.y = parser.readFloat();
                                rec->offset.z = parser.readFloat();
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
