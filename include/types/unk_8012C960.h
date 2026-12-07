#ifndef UNK_8012C960_H
#define UNK_8012C960_H

#include "common.h"

class Unk_80142D84_Movie;
class Unk_8013F998;
class GolRenderDevice;
class Unk_8012C898;
class Unk_8012C830;
class Unk_8012CB30;
class Unk_8012C9A8;
class Unk_8012C920;

// A movie event (tu_108960): a named span of a movie's time line, read from a `.cdb` file and
// started and stopped by the movie (Unk_80142D84_Movie) as its time passes `start` and `end`.
// While it runs it is on the movie's list of active events (`prev`/`next`). Subclasses:
// cameras (Unk_8012C898), models (Unk_8012C830), Unk_8012CB30, ambient colours (Unk_8012C9A8)
// and lights (Unk_8012C920).
class Unk_8012C960 {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ u32 start;
    /* 0x0C */ u32 end;
    /* 0x10 */ s32 active;
    /* 0x14 */ Unk_8012C960* prev;
    /* 0x18 */ Unk_8012C960* next;
    /* 0x1C */ // vptr

    Unk_8012C960() asm("func_801407A0");
    virtual ~Unk_8012C960();
    virtual void vfunc2(s32 dt) asm("func_8014072C");                // update
    virtual void vfunc3(GolRenderDevice* dev) asm("func_80140724"); // draw
    virtual void vfunc4(GolRenderDevice* dev) asm("func_8014071C"); // draw (second pass)
    virtual void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_801406DC"); // start
    virtual void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_801406A0"); // stop

    void func_80140734() asm("func_80140734");
    s32 func_801407D4() asm("func_801407D4");
    u32 func_801407E0() asm("func_801407E0");
    u32 func_801407F0() asm("func_801407F0");
    u32 func_801407FC() asm("func_801407FC");
    void func_80140808(Unk_8012C960* e) asm("func_80140808");
    Unk_8012C960* func_80140810() asm("func_80140810");
    void func_8014081C(Unk_8012C960* e) asm("func_8014081C");
    Unk_8012C960* func_80140824() asm("func_80140824");
};
SIZE_ASSERT(Unk_8012C960, 0x20);

// What a movie tells about its events starting and stopping (the movie set's `listener`): one
// start/stop pair per event class, each given the event twice (as the base and as itself).
class Unk_8013F998 {
  public:
    virtual void vfunc1(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C960* self) = 0;
    virtual void vfunc2(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C960* self) = 0;
    virtual void vfunc3(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C898* self) = 0;
    virtual void vfunc4(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C898* self) = 0;
    virtual void vfunc5(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C830* self) = 0;
    virtual void vfunc6(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C830* self) = 0;
    virtual void vfunc7(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012CB30* self) = 0;
    virtual void vfunc8(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012CB30* self) = 0;
    virtual void vfunc9(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C9A8* self) = 0;
    virtual void vfunc10(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C9A8* self) = 0;
    virtual void vfunc11(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C920* self) = 0;
    virtual void vfunc12(Unk_80142D84_Movie* movie, Unk_8012C960* e, Unk_8012C920* self) = 0;
};

#endif
