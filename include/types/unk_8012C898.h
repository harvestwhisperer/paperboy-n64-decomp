#ifndef UNK_8012C898_H
#define UNK_8012C898_H

// The vtable stays asm (D_8012C898) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/unk_8012C960.h"

class GolFileParser;
struct GolCameraBase;
class Unk_80142D84;

// A movie's camera event (tu_108210; `.cdb` token 0x29): while it runs, the world camera named
// `cameraName` is on top of the movie's camera stack, optionally playing animation `anim` of
// the model it follows.
class Unk_8012C898 : public Unk_8012C960 {
  public:
    /* 0x20 */ GolCameraBase* camera;   // found by name when the event first starts
    /* 0x24 */ char cameraName[8];
    /* 0x2C */ Unk_80142D84* set;
    /* 0x30 */ s32 anim;                // -1: none

    Unk_8012C898() asm("func_801401DC");
    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~Unk_8012C898();
    void vfunc2(s32 dt) asm("func_8014003C");
    void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_801400D8");
    void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_8014005C");

    void func_8013FEE0(Unk_80142D84* set, GolFileParser* p) asm("func_8013FEE0");
    GolCameraBase* func_80140224() asm("func_80140224");
};
SIZE_ASSERT(Unk_8012C898, 0x34);

#endif
