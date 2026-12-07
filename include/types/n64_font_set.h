#ifndef N64_FONT_SET_H
#define N64_FONT_SET_H

#include "common.h"
#include "types/gol_font_table.h"
#include "types/n64_font.h"

// The font table with its own fonts (N64Font) and character set arrays (n64_font_set).
class N64FontSet : public GolFontTable {
  public:
    /* 0x24 */ N64Font* fonts;

    N64FontSet();
    virtual ~N64FontSet();
    virtual void clear();
    virtual void allocArrays();
    virtual void allocCharSet(s32 idx);
    virtual void freeArrays();
    virtual GolFontBase* getFont(s32 idx);
};
SIZE_ASSERT(N64FontSet, 0x28);

#endif
