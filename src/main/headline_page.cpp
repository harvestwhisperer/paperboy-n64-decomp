#include "common.h"
#include "types/game.h"
#include "types/gol_bin_parser.h"
#include "src/main/headline_page.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/headline_db.h"
#include "ids/tokens/hlb.h"

static inline HeadlineDb* headlineDb() {
    return gHeadlineDb;
}

// Reads a string token.
static inline const char* readString(GolFileParser* file) {
    file->nextToken();
    return (const char*)file->stringValue;
}

// Reads a counted block of (id, name, name) triples (Headlines) and gives gHeadlineDb's table
// the two names of the entry whose id is gGameSubContext->headlinePage.
void Headline_LoadPage(const char* path) {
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
            GolFileParser* p = &file;
            p->expectToken(TOKEN_OPEN_BRACKET);
            u32 count = p->readInt();
            p->expectToken(TOKEN_CLOSE_BRACKET);
            p->expectToken(TOKEN_OPEN_BRACE);
            for (u32 i = 0; i < count; i++) {
                u8 id = file.readInt();
                strcpy(first, readString(&file));
                strcpy(second, readString(&file));
                if (id == gGameSubContext->headlinePage) {
                    headlineDb()->setTitle(first);
                    headlineDb()->setPageName(second);
                }
            }
            file.expectToken(TOKEN_CLOSE_BRACE);
        }
    }
    file.close();
}
