#include "common.h"
#include "types/audio.h"
#include "types/gol_bin_parser.h"
#include "src/main/tu_43DD0.h"
#include "src/main/tu_4C630.h"
#include "src/main/tu_4D0D0.h"
#include "src/main/tu_4E790.h"
#include "src/main/tu_4E9C0.h"
#include "src/main/tu_DD50.h"

#ifdef NON_MATCHING
inline void GolStream::setCurrentDir(const char* src) {
    if (src) {
        strncpy(D_80076404, src, 256);
        D_80076404[255] = '\0';
    } else {
        D_80076404[0] = '\0';
    }
}

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// GolFileParser::expectCloseBrace, inline.
static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(6);
}

// Reads `<name>.SPB`: groups of named sounds, each sound naming an effect of a loaded sound set
// (token 0x29), a flag (0x2A) and a volume in percent (0x2F, last); adds every sound whose effect
// is found to the table D_80076D80.
void func_8004DDC0(const char* name) {  // differs: one switch case constant in $a3 instead of $v0
    void* sets = D_80076D40;
    void* table = D_80076D80;
    char path[16];
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    {
        GolBinParser parser;
        char group[8];
        char sound[8];
        char effect[8];
        s32 groups;

        func_8000D5CC(path, name, "SPB");
        parser.selectDriver(path);
        parser.nextToken();
        parser.expectToken(7);
        groups = parser.readInt();
        parser.expectToken(8);
        parser.expectToken(5);
        group[0] = '\0';
        while (groups-- != 0) {
            s32 sounds;
            parser.nextToken();
            func_8000D270(sound, (char*)nextString(&parser));
            if (sound[0] != '\0') {
                func_8000D2FC(group, sound);
            }
            parser.expectToken(7);
            sounds = parser.readInt();
            parser.expectToken(8);
            parser.expectToken(5);
            while (sounds-- != 0) {
                s32 done;
                s32 volume;
                s32 flag;
                s32 id;
                parser.expectToken(5);
                done = 0;
                volume = 100;
                flag = 0;
                while (!done) {
                    switch ((u32)parser.nextToken()) {
                        case 0x29:
                            func_8000D270(effect, (char*)nextString(&parser));
                            break;
                        case 0x2A:
                            flag = 1;
                            break;
                        case 0x2B:
                            parser.nextToken();
                            break;
                        case 0x2F:
                            volume = parser.readInt();
                            done = 1;
                            break;
                    }
                }
                parser.expectToken(6);
                id = func_8004C590(sets, effect);
                if (id >= 0) {
                    Unk_8004DB70* entry = func_8004DC54(table, group);
                    entry->effect = id;
                    entry->flag = flag;
                    entry->volume = (f32)(u8)volume / 100.0;
                }
            }
            parser.expectToken(6);
        }
        expectCloseBrace(&parser);
        parser.close();
        GolStream::setCurrentDir("GAMEDATA");
    }
}
#else
INCLUDE_ASM("src/main/tu_4E9C0", func_8004DDC0);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/main/tu_4E9C0", D_80005510);
#endif
