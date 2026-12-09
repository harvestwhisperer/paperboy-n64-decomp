#include "common.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "src/main/headline_page.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "ids/tokens/hlb.h"

#ifdef NON_MATCHING
// Reads a string token.
static inline void readString(GolFileParser* file, char* out) {
    file->nextToken();
    strcpy(out, (char*)file->stringValue);
}

// Reads a counted block of (id, name, name) triples (Headlines) and gives gHeadlineDb's table
// the two names of the entry whose id is gGameSubContext->unk158.
void Headline_LoadPage(const char* path) {  // differs: register allocation (the ROM keeps the buffer addresses in s-registers)
    GolBinParser file;
    char second[0x100];
    char first[0x100];
    file.selectDriver(path);
    for (;;) {
        s32 tok = file.nextToken();
        if (tok == 0) {
            break;
        }
        if (tok == HLB_Headlines) {
            file.expectToken(TOKEN_OPEN_BRACKET);
            u32 count = file.readInt();
            file.expectToken(TOKEN_CLOSE_BRACKET);
            file.expectToken(TOKEN_OPEN_BRACE);
            for (u32 i = 0; i < count; i++) {
                u8 id = file.readInt();
                readString(&file, first);
                readString(&file, second);
                if (id == gGameSubContext->unk158) {
                    gHeadlineDb->setTitle(first);
                    gHeadlineDb->setPageName(second);
                }
            }
            file.expectToken(TOKEN_CLOSE_BRACE);
        }
    }
    file.close();
}
#else
INCLUDE_ASM("src/main/headline_page", Headline_LoadPage);
#endif
