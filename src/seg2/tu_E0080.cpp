#include "common.h"
#include "types/unk_800BC640.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B46D8.h"
#include "types/unk_80002BC8.h"
#include "types/unk_801133E8.h"
#include "types/gol_font_base.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_DB5B0.h"

s32 Unk_800BC640::vfunc4() {
    return 0;
}

s32 Unk_800BC640::vfunc3(s32 steps) {
    return 0;
}

void Unk_800BC640::vfunc2() {
    D_801272D0->func_800CA9D4(obj, desc, variant, 0);
    Unk_800BC580::vfunc2();
}

s32 Unk_800BC640::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    Unk_800BC580::vfunc6(desc, variant, binary);
    obj = D_801272D0->func_800CAA20(desc, variant, 0, 0x606, binary);
    Unk_800BD150* materials = obj->materials;
    Unk_801133E8* table = D_80129050;
    u32 count = materials->count;
    for (u32 i = 0; i < count; i++) {
        GolMaterial* mat = materials->vfunc11(i);
        GolFontBase_Bytes8 name = *(GolFontBase_Bytes8*)mat->unk14;
        mat->unk10 = (s32)table->func_80113244((const char*)&name);
        mat->flags |= 0x40000;
    }
    return 0;
}

Unk_800BC640::~Unk_800BC640() {
}

Unk_800BC640::Unk_800BC640() {
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_80117E00\n.set func_80117E00, _._12Unk_800BC640");
