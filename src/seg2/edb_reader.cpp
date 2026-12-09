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
// `{ 0x28 name ... }`: particles (0x27), type 1 (0x37), type 2 (0x3A), type 4 (0x3F), models
// (0x42), palette cycles (0x44) and trails (0x49). Colours (token 0x32) are read in 1/256 units.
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
            case 0x27: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                ParticleEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addParticle(name);
                                break;
                            case 0x2A:
                                rec->unk28 = parser.readFloat();
                                break;
                            case 0x2B:
                                rec->unk2C = parser.readFloat();
                                break;
                            case 0x2C:
                                rec->unk30 = parser.readFloat();
                                break;
                            case 0x2D:
                                rec->unk34 = parser.readFloat();
                                break;
                            case 0x2E:
                                rec->unk38 = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk3C = parser.readInt();
                                break;
                            case 0x33:
                                rec->unk40 = parser.readInt();
                                break;
                            case 0x34:
                                rec->unk44 = parser.readInt();
                                break;
                            case 0x30:
                                readVec(p, &rec->unk48);
                                break;
                            case 0x31:
                                readVec(p, &rec->unk54);
                                break;
                            case 0x32:
                                rec->unk60.x = parser.readFloat() * colorScale;
                                rec->unk60.y = parser.readFloat() * colorScale;
                                rec->unk60.z = parser.readFloat() * colorScale;
                                break;
                            case 0x35:
                                Name8_Copy(rec->unk6C, (char*)nextString(p));
                                break;
                            case 0x29:
                                readVec(p, &rec->unk74);
                                break;
                            case 0x3D:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x3C:
                                *(s32*)&rec->unk20[4] = parser.nextToken();
                                break;
                            case 0x36:
                                rec->unk80 = 1;
                                rec->unk84 = parser.readFloat();
                                rec->unk88 = parser.readFloat();
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x37: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                parser.expectToken(5);
                EffectType1Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addType1(name);
                                break;
                            case 0x38:
                                *(f32*)&rec->unk24 = parser.readFloat();
                                break;
                            case 0x39:
                                *(f32*)&rec->unk28 = parser.readFloat();
                                break;
                            case 0x2F:
                                rec->unk2C = parser.readInt();
                                break;
                            case 0x35:
                                Name8_Copy(rec->unk30, (char*)nextString(p));
                                break;
                            case 0x29:
                                readVec(p, &rec->unk38);
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x3A: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                parser.expectToken(5);
                EffectType2Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addType2(name);
                                break;
                            case 0x3B:
                                rec->unk20 = parser.readInt();
                                break;
                            case 0x3C:
                                rec->unk24 = parser.nextToken();
                                break;
                            case 0x3D:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x3E:
                                *(f32*)&rec->unk34 = parser.readFloat();
                                break;
                            case 0x35:
                                Name8_Copy(rec->unk2C, (char*)nextString(p));
                                break;
                            case 0x29:
                                readVec(p, &rec->unk38);
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x3F: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                parser.expectToken(5);
                EffectType4Record* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addType4(name);
                                break;
                            case 0x40:
                                readVec(p, &rec->unk28);
                                break;
                            case 0x41:
                                readVec(p, &rec->unk34);
                                break;
                            case 0x3D:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x35:
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x42: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                parser.expectToken(5);
                ModelEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addModel(name);
                                break;
                            case 0x43:
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                            case 0x3E:
                                *(f32*)&rec->unk28 = parser.readFloat();
                                break;
                            case 0x3D:
                                rec->unk0 = parser.nextToken();
                                break;
                            case 0x29:
                                readVec(p, &rec->unk30);
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x44: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                PaletteCycleRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addPaletteCycle(name);
                                break;
                            case 0x45:
                                rec->unk20 = parser.readInt();
                                break;
                            case 0x46:
                                rec->unk24 = parser.readInt();
                                break;
                            case 0x47:
                                rec->unk28 = parser.readInt();
                                break;
                            case 0x48:
                                rec->unk2C = parser.readInt();
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x49: {
                parser.expectToken(7);
                u32 n = parser.readInt();
                parser.expectToken(8);
                TrailEffectRecord* rec = NULL;
                for (u32 i = 0; i < n; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x28:
                                Name8_Copy(name, (char*)nextString(p));
                                rec = db->addTrail(name);
                                break;
                            case 0x4A:
                                rec->unk28 = parser.readInt();
                                break;
                            case 0x4B:
                                rec->unk2C = parser.readInt();
                                break;
                            case 0x4C:
                                rec->unk30 = parser.readInt();
                                break;
                            case 0x39:
                                rec->unk34 = parser.readFloat();
                                break;
                            case 0x4D:
                                for (u32 j = 0; j < (u32)rec->unk2C; j++) {
                                    rec->unk38[j].unk0 = parser.readFloat();
                                    *(f32*)&rec->unk38[j].unk4 = parser.readFloat();
                                }
                                break;
                            case 0x4E:
                                rec->unk68 = parser.readFloat();
                                *(f32*)&rec->unk6C = parser.readFloat();
                                break;
                            case 0x35:
                                Name8_Copy(rec->unk20, (char*)nextString(p));
                                break;
                            case 0x29:
                                readVec(p, &rec->unk70);
                                break;
                        }
                    }
                }
                parser.expectToken(6);
                break;
            }
        }
    }
    parser.close();
}
#else
INCLUDE_ASM("src/seg2/edb_reader", Edb_Read);
#endif
