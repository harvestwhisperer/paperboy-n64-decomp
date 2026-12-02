#ifndef UTIL_UNK_80004458_H
#define UTIL_UNK_80004458_H

#include "common.h"

// One queued entry: three words and two flags.
struct Unk_80004458_Entry {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
};
SIZE_ASSERT(Unk_80004458_Entry, 0x10);

// Places Unk_80004458's vptr before its data; its three slots push an entry.
class Unk_80004458_Base {
  public:
    /* 0x00 */ // vtable

    virtual Unk_80004458_Entry* vfunc1(s32 a, s32 b, s32 c) = 0;
    virtual Unk_80004458_Entry* vfunc2(s32 a, s32 b, s32 c) = 0;
    virtual Unk_80004458_Entry* vfunc3(s32 a, s32 b, s32 c) = 0;
};

// A fixed-size ring buffer of entries (FIFO, with a LIFO pop), allocated by vfunc5 from the heap
// D_80076170.
class Unk_80004458 : public Unk_80004458_Base {
  public:
    /* 0x04 */ u8 allocated;
    /* 0x08 */ Unk_80004458_Entry* entries;
    /* 0x0C */ s32 head;
    /* 0x10 */ s32 tail;
    /* 0x14 */ s32 capacity;
    /* 0x18 */ s32 count;

    Unk_80004458_Entry* vfunc1(s32 a, s32 b, s32 c) asm("func_80040CB0");
    Unk_80004458_Entry* vfunc2(s32 a, s32 b, s32 c) asm("func_80040C20");
    Unk_80004458_Entry* vfunc3(s32 a, s32 b, s32 c) asm("func_80040B80");
    virtual ~Unk_80004458();
    virtual s32 vfunc5(s32 capacity) asm("func_80040EE8");
    virtual s32 vfunc6() asm("func_80040E90");

    Unk_80004458();
    void func_80040B70() asm("func_80040B70");
    Unk_80004458_Entry* func_80040D4C(s32 a, s32 b, s32 c) asm("func_80040D4C");
    Unk_80004458_Entry* func_80040DDC() asm("func_80040DDC");
    Unk_80004458_Entry* func_80040E20() asm("func_80040E20");
    void func_80040F9C() asm("func_80040F9C");
    s32 func_80041050(s32 index) asm("func_80041050");
    static void func_80041068(s32 heapId) asm("func_80041068");
    s32 func_80041074() asm("func_80041074");
    s32 func_80041088() asm("func_80041088");
    u8 func_80041094() asm("func_80041094");
    s32 func_800410A0(s32 index) asm("func_800410A0");
};
SIZE_ASSERT(Unk_80004458, 0x1C);

#endif
