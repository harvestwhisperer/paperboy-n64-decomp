#ifndef UNK_80004028_H
#define UNK_80004028_H

// Included ahead of gol_stream.h: tu_3EE50 emits the local copy of Unk_80000AE0's vtable before
// this class's (vtables come out in reverse order of class definition).

#include "common.h"
#include "lib/libmus/src/libmus.h"
#include "types/unk_80003BF8.h"

class Unk_80003EC0;

// A song: a libmus song binary (`<name>.bin`) of a music group (paperboy-n64 `StructWW`).
class Unk_80004028 : public Unk_80003BA0 {
  public:
    /* 0x04 */ class Unk_80003EC0* owner;
    /* 0x08 */ Unk_80004028* next;
    /* 0x0C */ u8* data;
    /* 0x10 */ u32 size;
    /* 0x14 */ musHandle handle;
    /* 0x18 */ s32 flags;  // 1 loaded, 2 playing, 4 looping, 8 paused
    /* 0x1C */ s32 volume; // 0..0x100
    /* 0x20 */ s32 pan;    // 0..0x100
    /* 0x24 */ s32 unk24;

    Unk_80004028();
    virtual ~Unk_80004028();
    virtual s32 vfunc1(s32 loop) asm("func_8003E788");
    virtual void vfunc2() asm("func_8003E73C");
    virtual void vfunc3() asm("func_8003E64C");
    virtual void vfunc4() asm("func_8003E584");
    virtual s32 vfunc5() asm("func_8003E578");
    virtual void vfunc6(f32 volume) asm("func_8003E4C8");
    virtual void vfunc7(f32 pan) asm("func_8003E440");
    virtual void vfunc8() asm("func_8003E438");
    virtual void vfunc9(s32 tempo) asm("func_8003E40C");

    void func_8003E250(const char* name) asm("func_8003E250");
    void func_8003E830() asm("func_8003E830");
    Unk_80003EC0* func_8003E940() asm("func_8003E940");
    s32 func_8003E94C() asm("func_8003E94C");
    void func_8003E958(Unk_80003EC0*) asm("func_8003E958");
    void func_8003E960(Unk_80004028*) asm("func_8003E960");
    Unk_80004028* func_8003E968() asm("func_8003E968");
};
SIZE_ASSERT(Unk_80004028, 0x28);

// tu_3EE50 emits these after its other inline bodies (in reverse order of definition).
inline Unk_80004028* Unk_80004028::func_8003E968() {
    return this->next;
}

inline void Unk_80004028::func_8003E960(Unk_80004028* next) {
    this->next = next;
}

inline void Unk_80004028::func_8003E958(Unk_80003EC0* owner) {
    this->owner = owner;
}

inline s32 Unk_80004028::func_8003E94C() {
    return this->flags & 1;
}

inline Unk_80003EC0* Unk_80004028::func_8003E940() {
    return this->owner;
}

#endif
