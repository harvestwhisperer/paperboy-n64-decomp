#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/tu_8AC80.h"
#include "src/seg2/tu_93480.h"

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(6);
}

// Reads `<name>.DMB` into the entry table D_801272E0 (tu_93480): its pool size, a word, two
// settings, then the entries, each with a repeat count, floats and (key, value) pairs.
void func_800C28A0(const char* name) {
    char path[128];
    strcpy(path, name);
    GolBinParser parser;
    s32 poolSize;
    s32 count;
    strcat(path, ".DMB");
    if (GolStream::findFile(path) == 8) {
        return;
    }
    parser.selectDriver(path);
    Unk_800CB588* table = D_801272E0;
    s32 done = FALSE;
    poolSize = -1;
    while (!done) {
        switch ((u32)parser.nextToken()) {
            case 0x27: {
                parser.nextToken();
                s32 a = parser.readInt();
                parser.nextToken();
                table->func_800CB2A8(a, parser.readInt());
                break;
            }
            case 0x2A:
                poolSize = parser.readInt();
                break;
            case 0x2B:
                table->unk0 = parser.readInt();
                break;
            case 0x2C:
                parser.expectToken(7);
                count = parser.readInt();
                table->func_800CB45C(count, poolSize);
                parser.expectToken(8);
                parser.expectToken(5);
                for (s32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    Unk_800CB710* entry = &table->entries[i];
                    s32 nValues = 0;
                    u32 token;
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x2D:
                                entry->unkC = parser.readInt();
                                break;
                            case 0x2E:
                                entry->unk10[nValues] = parser.readFloat();
                                nValues++;
                                break;
                            case 0x2F: {
                                parser.expectToken(7);
                                s32 n = parser.readInt();
                                parser.expectToken(8);
                                parser.expectToken(5);
                                s32 key;
                                for (s32 j = 0; j < n; j++) {
                                    parser.nextToken();
                                    key = parser.nextToken() - 0x33;
                                    parser.nextToken();
                                    entry->func_800CB5CC(key, parser.readInt());
                                }
                                expectCloseBrace(&parser);
                                break;
                            }
                        }
                    }
                }
                expectCloseBrace(&parser);
                done = TRUE;
                break;
        }
    }
    parser.close();
    table->func_800CB400();
}

// The linker filled the rest of the word after the TU's one literal with junk.
RODATA_JUNK("0x00, 0x00, 0x00");
