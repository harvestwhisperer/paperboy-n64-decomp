#ifndef TYPES_GOL_FILE_SOURCE_H
#define TYPES_GOL_FILE_SOURCE_H

#include "common.h"
#include "types/gol_stream.h"

class GameComponent;
class GameSessionBase;
class GolDirEntry;
class GolFileSource;
class Unk_8000C74C;
class GolApp;
class GolPlatform;
class N64Platform;
class N64App;
class GolDrawState;
class GolCommonDrawState;
class N64FrameBuffer;
class N64DrawState;
class MusSong_Base;
class MusSong;
class MusicBank;
class MusMusicBank;
class AudioDriver;
class MusAudioDriver;
class GameMusic;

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

    void resetRoot();
    void reset();
    void open(GolStream* io);
    GolDirEntry::FileEntry* getCurFile();
    GolStream* getIO();
    bool hasIO();
};

#endif
