#ifndef UNK_800400C0_H
#define UNK_800400C0_H

#include "common.h"
#include "types/gol_file_parser.h"

// A text-file parser (paperboy-n64's OtherBird): GolFileParser with concrete virtuals
// (tu_40CC0). Its leaf classes below add nothing; the TUs that construct one emit its vtable
// and destructor locally.
class Unk_800400C0 : public GolFileParser {
  public:
    /* 0x650 */ u8 pad650[8];

    void selectDriver(const char* path);
    char* getExtension();
    void parseError(s32 code);
    s32 nextToken();
    s32 vfunc21(char* name, s32 len) asm("func_800400C8");
};

// paperboy-n64's Lorikeet: the parser CmbModelPartTrackData reads text tracks with (tu_21010).
class Unk_80001910 : public Unk_800400C0 {};

// paperboy-n64's Rosella: the parser GolModelMaterialTable reads text files with (tu_21F80).
class Unk_80001A10 : public Unk_800400C0 {};

// paperboy-n64's Corella: the parser GolModelBase reads text models with (tu_23450).
class Unk_80001BF8 : public Unk_800400C0 {};

#endif
