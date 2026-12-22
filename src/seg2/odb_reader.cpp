#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/odb_reader.h"
#include "src/main/name_utils.h"
#include "ids/tokens/odb.h"

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads `<obj->name>.ODB`: AnimStates, a byte table (one token per index) for obj->animStates;
// Parts, the records (name, a word and three vectors each).
void Odb_Read(OdbFile* obj) {
    char path[16];
    GolBinParser parser;

    Name8_MakeFileName(path, obj->name, "ODB");
    if (GolStream::findFile(path) == IOERR_NOT_FOUND) {
        return;
    }
    parser.selectDriver(path);
    u32 token;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case ODB_AnimStates: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocTable();
                TokenList* table = obj->animStates;
                if (table != NULL) {
                    table->resize(count);
                }
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    s8 index = i;
                    token = parser.nextToken();
                    if (table != NULL) {
                        table->setAt(token, index);
                    }
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case ODB_Parts: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                obj->allocRecords(count);
                OdbRecord* rec = obj->records;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case ODB_Name:
                                Name8_Copy(rec->name, (char*)nextString(&parser));
                                break;
                            case ODB_Value:
                                rec->value = parser.readInt();
                                break;
                            case ODB_Position:
                                rec->pos.x = parser.readFloat();
                                rec->pos.y = parser.readFloat();
                                rec->pos.z = parser.readFloat();
                                break;
                            case ODB_Forward:
                                rec->forward.x = parser.readFloat();
                                rec->forward.y = parser.readFloat();
                                rec->forward.z = parser.readFloat();
                                break;
                            case ODB_Up:
                                rec->up.x = parser.readFloat();
                                rec->up.y = parser.readFloat();
                                rec->up.z = parser.readFloat();
                                break;
                        }
                    }
                    rec++;
                }
                parser.expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
            case ODB_Ignored:  // empty; the ROM's decision tree has its node
                break;
        }
    }
    parser.close();
}

void* func_800C6F70(void* p) {
    return p;
}
