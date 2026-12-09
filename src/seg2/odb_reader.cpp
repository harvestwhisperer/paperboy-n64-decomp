#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/odb_reader.h"
#include "src/main/name_utils.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads `<obj->name>.ODB`: section 0x2C, a byte table (one token per index) for obj->unk8;
// section 0x2D, the records (name, a word and three vectors each).
void Odb_Read(OdbFile* obj) {
    char path[16];
    GolBinParser parser;

    Name8_MakeFileName(path, obj->name, "ODB");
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
                obj->allocTable();
                TokenList* table = obj->animStates;
                if (table != NULL) {
                    table->resize(count);
                }
                parser.expectToken(8);
                parser.expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    s8 index = i;
                    token = parser.nextToken();
                    if (table != NULL) {
                        table->setAt(token, index);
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
                obj->allocRecords(count);
                OdbRecord* rec = obj->records;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x2E:
                                Name8_Copy(rec->name, (char*)nextString(&parser));
                                break;
                            case 0x2F:
                                rec->unk8 = parser.readInt();
                                break;
                            case 0x30:
                                rec->pos.x = parser.readFloat();
                                rec->pos.y = parser.readFloat();
                                rec->pos.z = parser.readFloat();
                                break;
                            case 0x31:
                                rec->forward.x = parser.readFloat();
                                rec->forward.y = parser.readFloat();
                                rec->forward.z = parser.readFloat();
                                break;
                            case 0x32:
                                rec->up.x = parser.readFloat();
                                rec->up.y = parser.readFloat();
                                rec->up.z = parser.readFloat();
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
