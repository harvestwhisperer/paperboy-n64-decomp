#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/tu_8F080.h"
#include "src/main/tu_DD50.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads `<obj->name>.ODB`: section 0x2C, a byte table (one token per index) for obj->unk8;
// section 0x2D, the records (name, a word and three vectors each).
void func_800C6CA0(Unk_800C6CA0* obj) {
    char path[16];
    GolBinParser parser;

    func_8000D5CC(path, obj->name, "ODB");
    if (GolStream::findFile(path) == 8) {
        return;
    }
    parser.selectDriver(path);
    u32 token;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case 0x2C: {
                parser.expectToken(7);
                u32 count = parser.readInt();
                obj->func_800F46DC();
                Unk_800EB46C* table = obj->unk8;
                if (table != NULL) {
                    table->func_800EB484(count);
                }
                parser.expectToken(8);
                parser.expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    s8 index = i;
                    token = parser.nextToken();
                    if (table != NULL) {
                        table->func_800EB46C(token, index);
                    }
                }
                parser.expectToken(6);
                break;
            }
            case 0x2D: {
                parser.expectToken(7);
                u32 count = parser.readInt();
                parser.expectToken(8);
                parser.expectToken(5);
                obj->func_800F4710(count);
                Unk_800C6CA0_Record* rec = obj->records;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x2E:
                                func_8000D270(rec->name, (char*)nextString(&parser));
                                break;
                            case 0x2F:
                                rec->unk8 = parser.readInt();
                                break;
                            case 0x30:
                                rec->unkC.x = parser.readFloat();
                                rec->unkC.y = parser.readFloat();
                                rec->unkC.z = parser.readFloat();
                                break;
                            case 0x31:
                                rec->unk18.x = parser.readFloat();
                                rec->unk18.y = parser.readFloat();
                                rec->unk18.z = parser.readFloat();
                                break;
                            case 0x32:
                                rec->unk24.x = parser.readFloat();
                                rec->unk24.y = parser.readFloat();
                                rec->unk24.z = parser.readFloat();
                                break;
                        }
                    }
                    rec++;
                }
                parser.expectToken(6);
                break;
            }
            case 0x2B:  // empty; the ROM's decision tree has its node
                break;
        }
    }
    parser.close();
}

void* func_800C6F70(void* p) {
    return p;
}
