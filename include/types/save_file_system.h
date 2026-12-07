#ifndef SAVE_FILE_SYSTEM_H
#define SAVE_FILE_SYSTEM_H

#include "common.h"

struct FileInfo {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ s32 fileSize;
    /* 0x24 */ s32 companyCode;
    /* 0x28 */ s32 gameCode;
    /* 0x2C */ s32 unk2C;
};

struct SaveFileSystem {
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 flag;
    /* 0x8 */ /* vptr */
    SaveFileSystem();
    virtual ~SaveFileSystem();
    virtual s32 mount() = 0;
    virtual s32 repair() = 0;
    virtual s32 findFile(const char* path) = 0;
    virtual s32 deleteFile(const char* name) = 0;
    virtual s32 deleteFileInfo(FileInfo* info);
    virtual s32 getFileCounts(s32* out1, s32* out2);
    virtual s32 getFreeBlocks(s32* out);
    virtual s32 getFileInfo(s32 idx, FileInfo* info);

    void clearFlag();
    s32 getFlag();
    s32 getState();
    s32 isInactive();
    s32 activate();
    s32 setMode15();
    s32 setMode19();
    s32 setMode14();
    s32 setMode13();
    s32 setMode12();
    void reset();
};

#endif
