#ifndef UNK_800023D0_H
#define UNK_800023D0_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_texture.h"
#include "types/unk_80028A38.h"

class GolRenderDevice;

// A named table of textures (`.tdb`, or text), on GolRenderDevice's unk34 list. The textures
// themselves come from the subclass (vfunc6 allocates them, vfunc11 returns one). tu_29290.
// Its first 0x14 bytes are the list node GolRenderDevice keeps (Unk_80024F30).
class Unk_800023D0 : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ Unk_800023D0* next;
    /* 0x14 */ Unk_80028A38* source;
    /* 0x18 */ u32 count;

    Unk_800023D0();
    virtual ~Unk_800023D0();
    virtual void vfunc3() asm("func_80028D04");
    virtual void vfunc4() asm("func_80028CFC");
    virtual void vfunc5() asm("func_80028CF4");
    virtual void vfunc6() = 0;
    virtual void vfunc7(s32 idx, GolSurfaceFormat* format, s32 width, s32 height) = 0;
    virtual void vfunc8(GolRenderDevice* device, const char* name, s32 useBinaryParser) asm("func_80028690");
    virtual void vfunc9(GolRenderDevice* device, Unk_80028A38* source, u32 count) asm("func_80028DD8");
    virtual void vfunc10(GolRenderDevice* device, u32 count) asm("func_80028D50");
    virtual GolTexture* vfunc11(s32 idx) = 0;

    void func_80028A38() asm("func_80028A38");
    void func_80028F70(Unk_800023D0* node) asm("func_80028F70");
    Unk_800023D0* func_80028F64() asm("func_80028F64");
    u32 func_80028F58() asm("func_80028F58");
    GolTexture* func_80028F30(const char* name) asm("func_80028F30");
    s32 func_80028F24() asm("func_80028F24");
};
SIZE_ASSERT(Unk_800023D0, 0x1C);

inline void Unk_800023D0::func_80028F70(Unk_800023D0* node) {
    this->next = node;
}

inline Unk_800023D0* Unk_800023D0::func_80028F64() {
    return this->next;
}

inline u32 Unk_800023D0::func_80028F58() {
    return this->count;
}

inline GolTexture* Unk_800023D0::func_80028F30(const char* name) {
    if (this->entries != NULL) {
        return (GolTexture*)this->findByName(name);
    }
    return NULL;
}

inline s32 Unk_800023D0::func_80028F24() {
    return this->device != NULL;
}

#endif
