#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/bbb_reader.h"
#include "src/main/name_utils.h"
#include "ids/tokens/bbb.h"

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads `<name>.BBB`: Boxes, a count, then that many six-float records. NULL if the file is missing or
// empty.
BbbRecord* Bbb_Read(const char* name) {
    char path[16];
    GolBinParser parser;
    u32 count;
    u32 i;
    BbbRecord* records;

    Name8_MakeFileName(path, name, "BBB");
    if (GolStream::findFile(path) == IOERR_NOT_FOUND) {
        return NULL;
    }
    parser.selectDriver(path);
    parser.expectToken(BBB_Boxes);
    parser.expectToken(TOKEN_OPEN_BRACKET);
    parser.readInt();
    count = parser.intValue;
    parser.expectToken(TOKEN_CLOSE_BRACKET);
    parser.expectToken(TOKEN_OPEN_BRACE);
    if (count == 0) {
        return NULL;
    }
    records = new BbbRecord[count];
    for (i = 0; i < count; i++) {
        records[i].min.x = parser.readFloat();
        records[i].min.y = parser.readFloat();
        records[i].min.z = parser.readFloat();
        records[i].max.x = parser.readFloat();
        records[i].max.y = parser.readFloat();
        records[i].max.z = parser.readFloat();
    }
    expectCloseBrace(&parser);
    parser.close();
    return records;
}

