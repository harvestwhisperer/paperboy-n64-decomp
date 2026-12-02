#ifndef GOL_STREAM_H
#define GOL_STREAM_H

#ifdef __cplusplus

#include "common.h"
#include "src/main/tu_43DD0.h"

class GolFileSource;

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
    static void setSectorSize(s32);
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
    /* 0x2C */ u32 unk2C;

    RomFile();

    virtual s32 rawOpen(const char*);
    virtual s32 rawClose();
    virtual s32 seek(u32);
    virtual s32 rawRead(void*, s32, s32*);
    virtual ~RomFile();
    virtual s32 rawReadAsync(void*, s32, s32*);
    virtual s32 rawReadWait();

    static s32 func_80048A30() asm("func_80048A30");
    s32 func_80048A40(s32, s32, s32, s32) asm("func_80048A40");
    static s32 func_80048D58(char* path) asm("func_80048D58");
};

class Unk_80000AE0 : public RomFile {};

inline void GolStream::resetBufferRange() {
    this->bufferEnd = 0;
    this->bufferStart = 0;
}

inline s32 GolStream::isOpen() {
    return this->state & 1;
}

inline s32 GolStream::isSequentialMode() {
    return this->openFlags & 8;
}

inline s32 GolStream::isReadMode() {
    return this->openFlags & 2;
}

inline s32 GolStream::isCreateMode() {
    return this->openFlags & 4;
}

inline s32 GolStream::isArchiveMode() {
    return this->state & 2;
}

inline s32 GolStream::isBuffered() {
    return this->state & 4;
}

inline s32 GolStream::isDirty() {
    return this->state & 8;
}

inline u32 GolStream::getFileSize() {
    return this->fileSize;
}

inline void GolStream::setArchives(GolFileSource* arg0, u32 arg1) {
    D_800763F8 = arg0;
    D_800763FC = arg1;
}

inline GolFileSource* GolStream::getArchives() {
    return D_800763F8;
}

inline u32 GolStream::getArchiveCount() {
    return D_800763FC;
}

inline char* GolStream::getSearchPath(s32 index) {
    return D_80076608[index];
}

inline u32 GolStream::getSearchPathCount() {
    return D_80076400;
}

inline char* GolStream::getCurrentDir() {
    return D_80076404;
}

inline void GolStream::setCurrentDir(const char* src) {
    if (src) {
        strncpy(D_80076404, src, 256);
        D_80076404[255] = '\0';
    } else {
        D_80076404[0] = '\0';
    }
}

#endif

#endif
