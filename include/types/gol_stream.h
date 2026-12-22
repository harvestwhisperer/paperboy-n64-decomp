#ifndef GOL_STREAM_H
#define GOL_STREAM_H

#ifdef __cplusplus

#include "common.h"
#include "src/main/gol_stream.h"

class GolFileSource;

// GolStream::openFlags bits (open's and openRom's mode).
#define OPEN_WRITE 0x1
#define OPEN_READ 0x2
#define OPEN_CREATE 0x4
#define OPEN_SEQUENTIAL 0x8
#define OPEN_KEEP_BUFFER 0x20   // the buffer survives close and the next open
#define OPEN_ROM 0x40           // set by openRom
#define OPEN_80 0x80

// GolStream::state bits.
#define STREAM_OPEN 0x1
#define STREAM_IN_ARCHIVE 0x2   // read through archive archiveIndex
#define STREAM_BUFFERED 0x4     // the buffer holds file data
#define STREAM_DIRTY 0x8        // ... not yet written

// I/O errors: the index of their text in gGolStreamErrorMessages; those from IOERR_NO_PAK up, of the
// Controller Pak (SaveFileSystem::state), have none.
#define IOERR_GENERAL 1
#define IOERR_INVALID_PARAM 2
#define IOERR_INVALID_VALUE 3
#define IOERR_NO_MEMORY 4
#define IOERR_BUSY 5
#define IOERR_NOT_SUPPORTED 6
#define IOERR_NOT_OPEN 7
#define IOERR_NOT_FOUND 8
#define IOERR_ACCESS_DENIED 9
#define IOERR_EXISTS 10
#define IOERR_TOO_MANY_OPEN 11
#define IOERR_INVALID_NAME 12
#define IOERR_READ 13
#define IOERR_WRITE 14
#define IOERR_SEEK 15
#define IOERR_EOF 16
#define IOERR_INVALID_CHAR 17
#define IOERR_NO_PAK 18
#define IOERR_NEW_PAK 19
#define IOERR_PAK_CONTROLLER 20
#define IOERR_PAK_DEAD 21
#define IOERR_PAK_DIR_FULL 22
#define IOERR_PAK_DATA_FULL 23

class GolStream {
  public:
    /* 0x00 */ s32 openFlags;
    /* 0x04 */ s32 state;
    /* 0x08 */ u32 fileOffset;
    /* 0x0C */ u32 readCursor;
    /* 0x10 */ u32 fileSize;
    /* 0x14 */ u32 bufferCapacity;
    /* 0x18 */ u32 bufferStart;
    /* 0x1C */ u32 bufferEnd;
    /* 0x20 */ u8* buffer;
    /* 0x24 */ s32 archiveIndex;
    /* 0x28 */ // vtable

    GolStream();
    virtual s32 rawOpen(const char*) = 0;
    virtual s32 rawClose() = 0;
    virtual s32 seek(u32) = 0;
    virtual s32 rawRead(void*, s32, s32*) = 0;
    virtual s32 rawWrite(void* buf, s32 len);
    virtual s32 sync();
    virtual ~GolStream();
    virtual s32 open(const char*, s32, s32);
    virtual s32 close();
    virtual s32 readAt(u32, void*, u32, s32*);
    virtual s32 read(u8*, s32);
    virtual s32 writeAt(s32 pos, void* buf, s32 len);
    virtual s32 writeLine(void* buf, s32 len);
    virtual s32 flush();

    static s32 findFile(const char*);
    static void buildPath(const char*, const char*);
    void setBuffer(s32, s32, u8*);
    static void setHeapId(s32);
    static void resetAllBuffers();
    static void addSearchPath(const char*);
    static void clearSearchPaths();
    static s32 isAbsolutePath(const char*);
    static void toUpperCase(char*);
    static char* errorMessage(s32);
    static void setCurrentDir(const char*);
    static char* getCurrentDir();
    static u32 getSearchPathCount();
    static char* getSearchPath(s32);
    static u32 getArchiveCount();
    static GolFileSource* getArchives();
    static void setArchives(GolFileSource*, u32);
    void reset();
    void init();
    s32 locateInArchives();
    u32 getFileSize();
    s32 isDirty();
    s32 isBuffered();
    s32 isArchiveMode();
    s32 isCreateMode();
    s32 isReadMode();
    s32 isSequentialMode();
    s32 isOpen();
    void resetBufferRange();
};

class RomFile : public GolStream {
  public:
    /* 0x2C */ u32 romAddress;

    RomFile();

    virtual s32 rawOpen(const char*);
    virtual s32 rawClose();
    virtual s32 seek(u32);
    virtual s32 rawRead(void*, s32, s32*);
    virtual ~RomFile();
    virtual s32 rawReadAsync(void*, s32, s32*);
    virtual s32 rawReadWait();

    static s32 haltReads();
    s32 openRom(s32, s32, s32, s32);
    static s32 rawFindFile(char* path);

    s32 getRomAddress();
};

class GolFile : public RomFile {};

inline void GolStream::resetBufferRange() {
    this->bufferEnd = 0;
    this->bufferStart = 0;
}

inline s32 GolStream::isOpen() {
    return this->state & STREAM_OPEN;
}

inline s32 GolStream::isSequentialMode() {
    return this->openFlags & OPEN_SEQUENTIAL;
}

inline s32 GolStream::isReadMode() {
    return this->openFlags & OPEN_READ;
}

inline s32 GolStream::isCreateMode() {
    return this->openFlags & OPEN_CREATE;
}

inline s32 GolStream::isArchiveMode() {
    return this->state & STREAM_IN_ARCHIVE;
}

inline s32 GolStream::isBuffered() {
    return this->state & STREAM_BUFFERED;
}

inline s32 GolStream::isDirty() {
    return this->state & STREAM_DIRTY;
}

inline u32 GolStream::getFileSize() {
    return this->fileSize;
}

inline void GolStream::setArchives(GolFileSource* arg0, u32 arg1) {
    gGolStreamArchives = arg0;
    gGolStreamArchiveCount = arg1;
}

inline GolFileSource* GolStream::getArchives() {
    return gGolStreamArchives;
}

inline u32 GolStream::getArchiveCount() {
    return gGolStreamArchiveCount;
}

inline char* GolStream::getSearchPath(s32 index) {
    return gGolStreamSearchPaths[index];
}

inline u32 GolStream::getSearchPathCount() {
    return gGolStreamSearchPathCount;
}

inline char* GolStream::getCurrentDir() {
    return gGolStreamCurrentDir;
}

inline void GolStream::setCurrentDir(const char* src) {
    if (src) {
        strncpy(gGolStreamCurrentDir, src, 256);
        gGolStreamCurrentDir[255] = '\0';
    } else {
        gGolStreamCurrentDir[0] = '\0';
    }
}

#endif

#endif
