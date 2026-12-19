#ifndef PAK_SAVE_FILE_H
#define PAK_SAVE_FILE_H

#ifdef __cplusplus

#include "common.h"
#include "types/pak_file_system.h"
#include "types/save/save_game_file.h"

class PakSaveFile : public SaveGameFile {
  public:
    /* 0x30 */ PakFileSystem* fileSystem;
    /* 0x34 */ s32 fileNo;

    PakSaveFile();
    virtual s32 seek(u32);
    virtual s32 rawClose();
    virtual s32 rawRead(void* buf, s32 len, s32* out);
    virtual s32 rawWrite(void* buf, s32 len);
    virtual s32 sync();
    virtual s32 openPakFile(PakFileSystem* pakFile, const char* path, s32 length);
};

#endif
#endif
