#ifndef GOL_FONT_TABLE_H
#define GOL_FONT_TABLE_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"

class GolRenderDevice;
class GolFileParser;

// A named table of fonts (`.fdb`, or text), on GolRenderDevice's fontSets list; each font also has
// a character set (a GolString). The fonts and the arrays come from the subclass. gol_font_table.
class GolFontTable : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolFontTable* next;
    /* 0x14 */ u32 count;
    /* 0x18 */ GolString* charSets;
    /* 0x1C */ u16** chars;
    /* 0x20 */ u16* numChars;

    GolFontTable();
    virtual ~GolFontTable();
    virtual void clear();
    virtual void allocArrays() = 0;
    virtual void allocCharSet(s32 idx) = 0;
    virtual void freeArrays() = 0;
    virtual void invalidate();
    virtual void restore();
    virtual void load(GolRenderDevice* device, const char* name, s32 useBinaryParser);
    virtual GolFontBase* getFont(s32 idx) = 0;

    void readCharList(GolFileParser* file, u16* chars, u16* count);
    void buildFonts();
    GolFontTable* getNext();
    u32 getCount();
    GolFontBase* findFont(const char* name);
    s32 isLoaded();
};
SIZE_ASSERT(GolFontTable, 0x24);

inline GolFontTable* GolFontTable::getNext() {
    return this->next;
}

inline u32 GolFontTable::getCount() {
    return this->count;
}

inline GolFontBase* GolFontTable::findFont(const char* name) {
    if (this->entries != NULL) {
        return (GolFontBase*)this->findByName(name);
    }
    return NULL;
}

inline s32 GolFontTable::isLoaded() {
    return this->count != 0;
}

#endif
