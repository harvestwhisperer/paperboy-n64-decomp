#ifndef UNK_80001498_H
#define UNK_80001498_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"

class GolRenderDevice;
class GolFileParser;

// A named table of fonts (`.fdb`, or text), on GolRenderDevice's unk40 list; each font also has
// a character set (a GolString). The fonts and the arrays come from the subclass. tu_17910.
// Its first 0x14 bytes are the list node GolRenderDevice keeps (Unk_80024F30).
class Unk_80001498 : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ Unk_80001498* next;
    /* 0x14 */ u32 count;
    /* 0x18 */ GolString* charSets;
    /* 0x1C */ u16** chars;
    /* 0x20 */ u16* numChars;

    Unk_80001498() asm("__12Unk_80001498");
    virtual ~Unk_80001498();
    virtual void vfunc3() asm("func_8001734C");
    virtual void vfunc4() = 0;
    virtual void vfunc5(s32 idx) = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() asm("func_80017344");
    virtual void vfunc8() asm("func_8001733C");
    virtual void vfunc9(GolRenderDevice* device, const char* name, s32 useBinaryParser) asm("func_80016D10");
    virtual GolFontBase* vfunc10(s32 idx) = 0;

    void func_800171D0(GolFileParser* file, u16* chars, u16* count) asm("func_800171D0");
    void func_80017398() asm("func_80017398");
    Unk_80001498* func_80017508() asm("func_80017508");
    u32 func_800174FC() asm("func_800174FC");
    GolFontBase* func_800174D4(const char* name) asm("func_800174D4");
    s32 func_800174C8() asm("func_800174C8");
};
SIZE_ASSERT(Unk_80001498, 0x24);

inline Unk_80001498* Unk_80001498::func_80017508() {
    return this->next;
}

inline u32 Unk_80001498::func_800174FC() {
    return this->count;
}

inline GolFontBase* Unk_80001498::func_800174D4(const char* name) {
    if (this->entries != NULL) {
        return (GolFontBase*)this->findByName(name);
    }
    return NULL;
}

inline s32 Unk_80001498::func_800174C8() {
    return this->count != 0;
}

#endif
