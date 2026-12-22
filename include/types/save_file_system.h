#ifndef SAVE_FILE_SYSTEM_H
#define SAVE_FILE_SYSTEM_H

#include "common.h"
#include "types/gol_stream.h"

struct FileInfo {
    /* 0x00 */ char name[32];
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

inline void SaveFileSystem::reset() {
    state = 0;
}

inline s32 SaveFileSystem::setMode12() {
    state = IOERR_NO_PAK;
    return IOERR_NO_PAK;
}

inline s32 SaveFileSystem::setMode13() {
    flag = 1;
    state = IOERR_NEW_PAK;
    return IOERR_NEW_PAK;
}

inline s32 SaveFileSystem::setMode14() {
    state = IOERR_PAK_CONTROLLER;
    return IOERR_PAK_CONTROLLER;
}

inline s32 SaveFileSystem::setMode19() {
    state = 0x19;
    return 0x19;
}

inline s32 SaveFileSystem::setMode15() {
    state = IOERR_PAK_DEAD;
    return IOERR_PAK_DEAD;
}

inline s32 SaveFileSystem::activate() {
    state = 1;
    return 1;
}

inline s32 SaveFileSystem::isInactive() {
    return state == 0;
}

inline s32 SaveFileSystem::getState() {
    return state;
}

inline s32 SaveFileSystem::getFlag() {
    return flag;
}

inline void SaveFileSystem::clearFlag() {
    flag = 0;
}

#endif
