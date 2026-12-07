#ifndef OBB_PARSER_H
#define OBB_PARSER_H

// The vtable stays asm (INCLUDE_RODATA in obb_loader, after the TU's jump tables): this keeps
// the compiler from emitting it, and with it the implicit destructor func_800C6448.
#pragma interface

#include "common.h"
#include "types/gol_file_parser.h"

// obb_loader: the keyword parser of the `.OBB` scripts, an GolKeywordParser over the 0x21C-keyword
// table gObbKeywords (first-letter index gObbKeywordIndex, ready flag gObbKeywordsReady).
class ObbParser : public GolKeywordParser {
  public:
    ObbParser();
    virtual char* getExtension() asm("func_800C63A8");
};

#endif
