#ifndef PAK_FILE_SYSTEM_H
#define PAK_FILE_SYSTEM_H

#include "types/n64_controller_system.h"
#include "types/save_file_system.h"

class PakManager;

struct PakFileSystem : public SaveFileSystem {
    /* 0xC  */ PakManager* manager;
    /* 0x10 */ s32 port;
    /* 0x14 */ OSPfs pfs;

    s32 hasManager() {
        return this->manager != NULL;
    }

    OSPfs* getPfs() {
        return &this->pfs;
    }

    PakManager* getManager() {
        return this->manager;
    }

    // Defined inline in pak_file_system.cpp: other TUs call them out of line.
    PakFileSystem();
    virtual ~PakFileSystem();

    void attach(PakManager* arg0, s32 mode, s32 hasInit);

    virtual s32 mount();

    virtual s32 repair();

    void setStateFromPfsError(s32 mode);

    void detach();

    virtual s32 findFile(const char* path);

    static void splitPath(const char* path, char* name, char* ext);

    virtual s32 getFileCounts(s32* out1, s32* out2);

    virtual s32 getFileInfo(s32 arg1, FileInfo* info);

    virtual s32 getFreeBlocks(s32* out);

    virtual s32 deleteFile(const char* name);

    virtual s32 deleteFileInfo(FileInfo* arg1);
};

#endif
