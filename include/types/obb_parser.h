#ifndef OBB_PARSER_H
#define OBB_PARSER_H

// obb_loader (`#pragma implementation`) emits the vtable and the implicit destructor.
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
