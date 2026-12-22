#include "common.h"
#include "types/gol_bin_parser.h"
#include "src/seg2/dmb_reader.h"
#include "src/seg2/demo_recording.h"
#include "ids/tokens/dmb.h"

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads `<name>.DMB` into the entry table gDemoRecording (demo_recording): the Header (level and
// seed), EventPool, LastFrame, then the Frames, each with a Hold count, Stick floats and Events:
// (keyword, time) pairs, the keyword minus DMB_Stop being the PlayerInput::handleEvent code.
void Dmb_Read(const char* name) {
    char path[128];
    strcpy(path, name);
    GolBinParser parser;
    s32 poolSize;
    s32 count;
    strcat(path, ".DMB");
    if (GolStream::findFile(path) == IOERR_NOT_FOUND) {
        return;
    }
    parser.selectDriver(path);
    DemoRecording* table = gDemoRecording;
    s32 done = FALSE;
    poolSize = -1;
    while (!done) {
        switch ((u32)parser.nextToken()) {
            case DMB_Header: {
                parser.nextToken();
                s32 a = parser.readInt();
                parser.nextToken();
                table->setHeader(a, parser.readInt());
                break;
            }
            case DMB_EventPool:
                poolSize = parser.readInt();
                break;
            case DMB_LastFrame:
                table->lastFrame = parser.readInt();
                break;
            case DMB_Frames:
                parser.expectToken(TOKEN_OPEN_BRACKET);
                count = parser.readInt();
                table->allocate(count, poolSize);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (s32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    DemoFrame* entry = &table->entries[i];
                    s32 nValues = 0;
                    u32 token;
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case DMB_Hold:
                                entry->hold = parser.readInt();
                                break;
                            case DMB_Stick:
                                entry->stick[nValues] = parser.readFloat();
                                nValues++;
                                break;
                            case DMB_Events: {
                                parser.expectToken(TOKEN_OPEN_BRACKET);
                                s32 n = parser.readInt();
                                parser.expectToken(TOKEN_CLOSE_BRACKET);
                                parser.expectToken(TOKEN_OPEN_BRACE);
                                s32 key;
                                for (s32 j = 0; j < n; j++) {
                                    parser.nextToken();
                                    key = parser.nextToken() - DMB_Stop;
                                    parser.nextToken();
                                    entry->addEvent(key, parser.readInt());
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
    table->rewind();
}

// The linker filled the rest of the word after the TU's one literal with junk.
RODATA_JUNK("0x00, 0x00, 0x00");
