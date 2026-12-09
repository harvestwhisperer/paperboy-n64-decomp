#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "src/main/name_utils.h"
#include "src/seg2/player.h"
#include "src/seg2/ocb_reader.h"

#ifdef NON_MATCHING
// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads an `.OCB` file of object descriptions (`0x35 [n] {`) into gObjectDescDb, each flagged with
// `flags`: per description its name, resource names, kind, spawn name, sound bank, class, type,
// options (0x76 yes / 0x43 no) and numbers, until `}`.
void Ocb_Read(const char* name, s32 flags) {  // differs: 9 instructions short; case layout and registers
    GolBinParser parser;
    ObjectDescDb* db = gObjectDescDb;
    parser.selectDriver(name);
    parser.expectToken(0x35);
    parser.expectToken(7);
    u32 count = parser.readInt();
    parser.expectToken(8);
    parser.expectToken(5);
    for (u32 i = 0; i < count; i++) {
        ObjectDesc* desc = db->add();
        desc->flags |= flags;
        GolFileParser* p = &parser;
        parser.expectToken(5);
        u32 token;
        while ((token = parser.nextToken()) != 6) {
            switch (token) {
                case 0x4B:
                    desc->setName((char*)nextString(p));
                    break;
                case 0x58:
                    Name8_Copy(desc->names[0][0], (char*)nextString(p));
                    break;
                case 0x59:
                    Name8_Copy(desc->names[0][1], (char*)nextString(p));
                    break;
                case 0x68:
                    Name8_Copy(desc->names[1][0], (char*)nextString(p));
                    break;
                case 0x69:
                    Name8_Copy(desc->names[1][1], (char*)nextString(p));
                    break;
                case 0x63:
                    Name8_Copy(desc->names[2][0], (char*)nextString(p));
                    break;
                case 0x64:
                    Name8_Copy(desc->names[2][1], (char*)nextString(p));
                    break;
                case 0x3E:
                    switch (parser.nextToken()) {
                        case 0x29:
                            desc->kind = 1;
                            break;
                        case 0x36:
                            desc->kind = 2;
                            break;
                        case 0x5D:
                            desc->kind = 4;
                            break;
                        case 0x7D:
                            desc->kind = 8;
                            break;
                        case 0x73:
                            desc->kind = 5;
                            break;
                        case 0x4C:
                            desc->kind = 3;
                            break;
                        case 0x42:
                            desc->kind = 9;
                            break;
                    }
                    break;
                case 0x6C:
                    desc->setSpawnName((char*)nextString(p));
                    break;
                case 0x6B:
                    desc->spawnCount = parser.readInt();
                    break;
                case 0x5B:
                    desc->func_800F49F4((char*)nextString(p));
                    break;
                case 0x5C:
                    desc->setSoundBank((char*)nextString(p));
                    break;
                case 0x78:
                    switch (parser.nextToken()) {
                        case 0x27:
                            desc->unk60 = 1;
                            break;
                        case 0x67:
                            desc->unk60 = 6;
                            break;
                        case 0x48:
                            desc->unk60 = 5;
                            break;
                        case 0x40:
                            desc->unk60 = 3;
                            break;
                        case 0x7F:
                            desc->unk60 = 9;
                            break;
                        case 0x31:
                            desc->unk60 = 2;
                            break;
                        case 0x75:
                            desc->unk60 = 7;
                            break;
                        case 0x79:
                            desc->unk60 = 8;
                            break;
                        case 0x46:
                            desc->unk60 = 4;
                            break;
                        case 0x80:
                            desc->unk60 = 10;
                            break;
                        default:
                            parser.parseError(0);
                            break;
                    }
                    break;
                case 0x52:
                    desc->unk7C = parser.readInt();
                    break;
                case 0x53:
                    desc->unk7D = parser.readInt();
                    break;
                case 0x2B:
                    switch (parser.nextToken()) {
                        case 0x2C: desc->objectClass = 0x14; break;
                        case 0x51: desc->objectClass = 9; break;
                        case 0x77: desc->objectClass = 0x12; break;
                        case 0x65: desc->objectClass = 0xD; break;
                        case 0x6E: desc->objectClass = 0xF; break;
                        case 0x42: desc->objectClass = 4; break;
                        case 0x6A: desc->objectClass = 0xE; break;
                        case 0x70: desc->objectClass = 0x10; break;
                        case 0x5E: desc->objectClass = 0xB; break;
                        case 0x62: desc->objectClass = 0xC; break;
                        case 0x2D: desc->objectClass = 1; break;
                        case 0x54: desc->objectClass = 0xA; break;
                        case 0x4A: desc->objectClass = 6; break;
                        case 0x30: desc->objectClass = 2; break;
                        case 0x41: desc->objectClass = 3; break;
                        case 0x72: desc->objectClass = 0x11; break;
                        case 0x7E: desc->objectClass = 0x15; break;
                        case 0x49: desc->objectClass = 5; break;
                        case 0x71: desc->objectClass = 0x16; break;
                        case 0x4F: desc->objectClass = 8; break;
                        case 0x32: desc->objectClass = 0x17; break;
                        case 0x33: desc->objectClass = 0x18; break;
                        case 0x81: desc->objectClass = 7; break;
                        case 0x82: desc->objectClass = 0x19; break;
                        case 0x83: desc->objectClass = 0x1A; break;
                        case 0x84: desc->objectClass = 0x1B; break;
                        case 0x74: desc->objectClass = 0x1C; break;
                        case 0x57: desc->objectClass = 0x1D; break;
                        case 0x3F: desc->objectClass = 0x1E; break;
                        case 0x2A: desc->objectClass = 0x1F; break;
                        case 0x56: desc->objectClass = 0x20; break;
                        default:
                            parser.parseError(0);
                            break;
                    }
                    break;
                case 0x7A:
                    desc->unk20 = 1;
                    break;
                case 0x7B:
                    desc->flags &= ~0x4000;
                    break;
                case 0x4D:
                    if (parser.nextToken() == 0x76) {
                        desc->unk80 = 0;
                    }
                    break;
                case 0x38:
                case 0x4E:
                    parser.nextToken();
                    break;
                case 0x55:
                    desc->unk70 = parser.readInt();
                    break;
                case 0x6D:
                    desc->unk78 = parser.readInt();
                    break;
                case 0x2F:
                    desc->unk74 = parser.readInt();
                    break;
                case 0x5F:
                    if (parser.nextToken() == 0x76) {
                        desc->passThrough = 1;
                    }
                    break;
                case 0x3D:
                case 0x44:
                    nextString(p);
                    break;
                case 0x50:
                    if (parser.nextToken() == 0x43) {
                        desc->flags &= ~0x8000;
                    } else {
                        desc->flags |= 0x8000;
                    }
                    break;
                case 0x28:
                    if (parser.nextToken() == 0x76) {
                        desc->unk88 = 1;
                    }
                    break;
                case 0x5A:
                    if (parser.nextToken() == 0x43) {
                        desc->flags |= 2;
                    } else {
                        desc->flags &= ~2;
                    }
                    break;
                case 0x37:
                    if (parser.nextToken() == 0x76) {
                        desc->flags |= 1;
                    }
                    break;
                case 0x61:
                    switch (parser.nextToken()) {
                        case 0x76:
                            desc->unk8C = 1;
                            break;
                        case 0x43:
                            desc->unk8C = 0;
                            break;
                    }
                    break;
                case 0x60:
                    desc->points = parser.readInt();
                    break;
                case 0x66:
                    if (parser.nextToken() == 0x76) {
                        desc->flags |= 0x400;
                    }
                    break;
                case 0x3A:
                    if (parser.nextToken() == 0x76) {
                        desc->flags |= 0x800;
                    }
                    break;
                case 0x3B:
                    if (parser.nextToken() == 0x76) {
                        desc->flags |= 0x1000;
                    }
                    break;
                case 0x3C:
                    if (parser.nextToken() == 0x76) {
                        desc->flags |= 0x2000;
                    }
                    break;
                case 0x45:
                    desc->brightness = parser.readInt();
                    break;
            }
        }
    }
    parser.expectToken(6);
    parser.close();
}
#else
INCLUDE_ASM("src/seg2/ocb_reader", Ocb_Read);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/ocb_reader", D_800B4504);
#endif
