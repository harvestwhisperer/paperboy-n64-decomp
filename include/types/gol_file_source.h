#ifndef TYPES_GOL_FILE_SOURCE_H
#define TYPES_GOL_FILE_SOURCE_H

#include "common.h"
#include "types/gol_stream.h"

class Unk_800009F0;
class Unk_80000680;
class GolDirEntry;
class GolFileSource;
class Unk_8000C780;
class Unk_8000C74C;
class GolApp;
class Unk_80000BF8;
class Unk_80003278;
class Unk_80000B78;
class Unk_80010A6C;
class GolDrawState;
class GolCommonDrawState;
class Unk_80002918;
class Unk_800025D0;
class Unk_80004028_Base;
class Unk_80004028;
class MusicGroupState;
class Unk_80003EC0;
class Unk_80003BF8;
class Unk_80003E38;
class Unk_80000830;

struct GolDirEntry {
    struct FileEntry {
        /* 0x00 */ char name[12];
        /* 0x0C */ s32 offset;
        /* 0x10 */ s32 size;
    };

    /* 0x00 */ char name[12];
    /* 0x0C */ u8 initialized;
    /* 0x10 */ s32 offset;
    /* 0x14 */ u32 fileCount;
    /* 0x18 */ GolDirEntry::FileEntry* files;
    /* 0x1C */ u32 folderCount;
    /* 0x20 */ GolDirEntry* folders;

    GolDirEntry* init();
    void reset();
    void load(GolStream* io);
    GolDirEntry::FileEntry* findFile(const char* name, GolStream* io);
    GolDirEntry* findFolder(const char* name, GolStream* io);
};

class GolFileSource {
  public:
    /* 0x00 */ GolStream* io;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ GolDirEntry root;
    /* 0x2C */ GolDirEntry::FileEntry* curFile;
    /* 0x30 */ // vtable

    GolFileSource();
    virtual s32 locate(const char* path, u32* outOffset, u32* outSize);
    virtual s32 close();
    virtual s32 readLine(s32 offset, u8* buffer, u32 bufferSize, u32 maxLength, u32* processedLength);
    virtual s32 read(s32 offset, void* buf, s32 size, s32* outRead);
    virtual ~GolFileSource();
    virtual s32 findFile(const char* path);

    void func_80045288() asm("func_80045288");
    void reset();
    void open(GolStream* io);
    GolDirEntry::FileEntry* getCurFile();
    GolStream* getIO();
    bool hasIO();
};

#endif
