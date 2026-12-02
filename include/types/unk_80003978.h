#ifndef UNK_80003978_H
#define UNK_80003978_H

#include "common.h"
#include "types/gdb_vertex_array.h"

struct Unk_80003978_Vertex {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
};

struct Unk_80003978 : public GdbVertexArray {
    /* 0x0C */ Unk_80003978_Vertex* unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8* unk14;

    Unk_80003978();
    ~Unk_80003978();

    void vfunc4(void) asm("func_8003B1C0");
    void vfunc14(PotorooTruffle* adj) asm("func_8003AFA0");
    void vfunc15(void) asm("func_8003B144");

    Unk_80003978_Vertex* func_8003B284(s32 index) asm("func_8003B284");
    u16 func_8003B294() asm("func_8003B294");
    s32 func_8003B2A0() asm("func_8003B2A0");

    static void func_8003B1B4(s32 arg0) asm("func_8003B1B4");
};

#endif // UNK_80003978_H
