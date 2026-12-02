#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/tu_8AB10.h"
#include "src/main/tu_DD50.h"

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(6);
}

// Reads `<name>.BBB`: a count, then that many six-float records. NULL if the file is missing or
// empty.
Unk_800C2730* func_800C2730(const char* name) {
    char path[16];
    GolBinParser parser;
    u32 count;
    u32 i;
    Unk_800C2730* records;

    func_8000D5CC(path, name, "BBB");
    if (GolStream::findFile(path) == 8) {
        return NULL;
    }
    parser.selectDriver(path);
    parser.expectToken(0x27);
    parser.expectToken(7);
    parser.readInt();
    count = parser.intValue;
    parser.expectToken(8);
    parser.expectToken(5);
    if (count == 0) {
        return NULL;
    }
    records = new Unk_800C2730[count];
    for (i = 0; i < count; i++) {
        records[i].unk0.x = parser.readFloat();
        records[i].unk0.y = parser.readFloat();
        records[i].unk0.z = parser.readFloat();
        records[i].unkC.x = parser.readFloat();
        records[i].unkC.y = parser.readFloat();
        records[i].unkC.z = parser.readFloat();
    }
    expectCloseBrace(&parser);
    parser.close();
    return records;
}

