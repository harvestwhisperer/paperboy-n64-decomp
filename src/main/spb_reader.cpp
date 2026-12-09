#include "common.h"
#include "types/audio.h"
#include "types/sfx.h"
#include "types/sound_front_end.h"
#include "types/gol_bin_parser.h"
#include "src/main/gol_stream.h"
#include "src/main/sfx_voice.h"
#include "src/main/sfx_set_table.h"
#include "src/main/sfx_registry.h"
#include "src/main/spb_reader.h"
#include "src/main/name_utils.h"

#ifdef NON_MATCHING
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
void SfxRegistry_ReadSpb(const char* name) {  // differs: one switch case constant in $a3 instead of $v0
    SfxSetTable* sets = gSfxSetTable;
    void* table = gSfxRegistry;
    char path[16];
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    {
        GolBinParser parser;
        char group[8];
        char sound[8];
        char effect[8];
        s32 groups;

        Name8_MakeFileName(path, name, "SPB");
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
            Name8_Copy(sound, (char*)nextString(&parser));
            if (sound[0] != '\0') {
                Name8_ToBaseName(group, sound);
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
                            Name8_Copy(effect, (char*)nextString(&parser));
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
                id = sets->findEffect(effect);
                if (id >= 0) {
                    SfxSound* entry = ((SfxRegistry*)table)->add(group);
                    entry->effect = id;
                    entry->atPlayer = flag;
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
INCLUDE_ASM("src/main/spb_reader", SfxRegistry_ReadSpb);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/main/spb_reader", D_80005510);
#endif
