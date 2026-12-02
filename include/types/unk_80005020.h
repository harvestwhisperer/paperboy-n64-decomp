#ifndef UNK_80005020_H
#define UNK_80005020_H

#ifdef __cplusplus

#include "common.h"
#include "types/unk_800051A0.h"
#include "types/save/save_game_file.h"

class Unk_80005020 : public SaveGameFile {
  public:
    /* 0x30 */ Unk_800051A0* unk30;
    /* 0x34 */ s32 fileNo;

    Unk_80005020();
    virtual s32 seek(u32);
    virtual s32 rawClose();
    virtual s32 rawRead(void* buf, s32 len, s32* out);
    virtual s32 rawWrite(void* buf, s32 len);
    virtual s32 sync();
    virtual s32 vfunc17(Unk_800051A0* pakFile, const char* path, s32 length) asm("func_80048E80");
};

#endif
#endif
