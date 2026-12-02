#ifndef UNK_800051A0_H
#define UNK_800051A0_H

#include "types/n64_controller_system.h"
#include "types/unk_800048D0.h"

struct Unk_800051A0_Sub {
    /* 0x0 */ u8 pad0[4];
    /* 0x4 */ N64ControllerSystem* unk4;
    /* 0x8 */ u8 pad8[2];
    /* 0xA */ u16 companyCode;
    /* 0xC */ s32 gameCode;
};

struct Unk_800051A0 : public Unk_800048D0 {
    /* 0xC  */ Unk_800051A0_Sub* unkC;
    /* 0x10 */ s32 port;
    /* 0x14 */ OSPfs pfs;

    s32 func_80049DB4() {
        return this->unkC != NULL;
    }

    char* func_80049DAC() {
        return (char*)&this->pfs;
    }

    Unk_800051A0_Sub* func_80049DA0() {
        return this->unkC;
    }

    Unk_800051A0() {
        unkC = NULL;
        port = 0;
        memset(&pfs, 0, sizeof(pfs));
    }

    virtual ~Unk_800051A0() {
        this->func_80049B50();
    }

    void func_80049CC4(Unk_800051A0_Sub* arg0, s32 mode, s32 hasInit) asm("func_80049CC4");

    virtual s32 vfunc2() asm("func_80049C24");

    virtual void vfunc3() asm("func_80049BC8");

    void func_80049B58(s32 mode) asm("func_80049B58");

    void func_80049B50() asm("func_80049B50");

    virtual s32 vfunc4(const char* path) asm("func_80049A74");

    static void func_80049980(const char* path, char* name, char* ext) asm("func_80049980");

    virtual s32 vfunc7(s32* out1, s32* out2) asm("func_800498B8");

    virtual s32 vfunc9(s32 arg1, FileInfo* info) asm("func_80049790");

    virtual s32 vfunc8(s32* out) asm("func_800496DC");

    virtual s32 vfunc5(const char* name) asm("func_80049400");

    virtual s32 vfunc6(FileInfo* arg1) asm("func_8004954C");
};

#endif
