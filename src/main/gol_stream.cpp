#include "common.h"
#include "types/gol_stream.h"
#include "types/gol_file_source.h"
#include "src/main/gol_stream.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

char* gGolStreamErrorMessages[26] = {
    "Not a error",
    "General I/O error",
    "Invalid parameter",
    "Invalid value",
    "Out of memory error",
    "I/O Busy error",
    "Operation not supported",
    "File not open",
    "File not found",
    "Access denied",
    "File already exists",
    "Exceeded maximum files open",
    "Invalid name",
    "Unable to read",
    "Unable to write",
    "Unable to seek",
    "Attempt to read past file end",
    "Invalid character encoutered",
};
GolFileSource* gGolStreamArchives = NULL;
u32 gGolStreamArchiveCount = 0;
u32 gGolStreamSearchPathCount = 0;
char gGolStreamCurrentDir[256] = "";
s32 gGolStreamHeapId = -1;
char gGolStreamPath[256] = "";
char* gGolStreamSearchPaths[4] = { NULL };

GolStream::GolStream() {
    this->init();
}

GolStream::~GolStream() {
    if (this->buffer) {
        delete[] this->buffer;
        this->buffer = NULL;
    }
    this->init();
}

void GolStream::init() {
    this->openFlags = 0;
    this->state = 0;
    this->fileOffset = 0;
    this->fileSize = 0;
    this->readCursor = 0;
    this->bufferCapacity = 0;
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->buffer = NULL;
    this->archiveIndex = -1;
}

void GolStream::reset() {
    delete[] this->buffer;
    this->openFlags = 0;
    this->state = 0;
    this->fileOffset = 0;
    this->fileSize = 0;
    this->readCursor = 0;
    this->bufferCapacity = 0;
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->buffer = NULL;
    this->archiveIndex = -1;
}

s32 GolStream::locateInArchives() {
    s32 result = IOERR_NOT_FOUND;
    u32 i = 0;
    if (gGolStreamArchives == NULL) {
        return result;
    }
    if (this->openFlags & (OPEN_WRITE | OPEN_CREATE | OPEN_ROM)) {
        return IOERR_NOT_FOUND;
    }
    for (i = 0; i < gGolStreamArchiveCount; i++) {
        result = gGolStreamArchives[i].locate(gGolStreamPath, &this->fileOffset, &this->fileSize);
        if (result == 0) {
            this->archiveIndex = i;
            this->state = STREAM_OPEN | STREAM_IN_ARCHIVE;
            break;
        }
    }
    return result;
}

s32 GolStream::findFile(const char* filename) {
    s32 result = IOERR_NOT_FOUND;
    s32 isAbsolute = isAbsolutePath(filename);
    if (isAbsolute == 0) {
        buildPath(NULL, filename);
        u32 i = 0;
        for (i = 0; result == IOERR_NOT_FOUND; i++) {
            if (i >= gGolStreamArchiveCount) {
                break;
            }
            result = gGolStreamArchives[i].findFile(gGolStreamPath);
        }
        if (result != IOERR_NOT_FOUND) {
            return result;
        }
    }
    if (gGolStreamSearchPathCount != 0 && isAbsolute == 0) {
        result = IOERR_NOT_FOUND;
        u32 i = 0;
        while (1) {
            if (i >= gGolStreamSearchPathCount) {
                break;
            }
            buildPath(gGolStreamSearchPaths[i], filename);
            s32 err = RomFile::rawFindFile(gGolStreamPath);
            i++;
            if (err != IOERR_NOT_FOUND) {
                result = err;
                break;
            }
            result = err;
        }
    } else {
        buildPath(NULL, filename);
        result = RomFile::rawFindFile(gGolStreamPath);
    }
    return result;
}

s32 GolStream::open(const char* filename, s32 flags, s32 bufferSize) {
    if (isOpen()) {
        this->close();
    }
    this->openFlags = flags;
    this->state = 0;
    this->readCursor = 0;
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->fileOffset = 0;

    s32 isAbsolute = isAbsolutePath(filename);
    s32 result;
    if (isAbsolute == 0) {
        buildPath(NULL, filename);
        result = locateInArchives();
        if (result != IOERR_NOT_FOUND) {
            this->state |= (result == 0);
            return result;
        }
    }

    if (gGolStreamSearchPathCount != 0 && isAbsolute == 0) {
        result = IOERR_NOT_FOUND;
        u32 j = 0;
        while (1) {
            if (j >= gGolStreamSearchPathCount) {
                break;
            }
            buildPath(gGolStreamSearchPaths[j], filename);
            s32 err = this->rawOpen(gGolStreamPath);
            j++;
            if (err != IOERR_NOT_FOUND) {
                result = err;
                break;
            }
            result = err;
        }
    } else {
        buildPath(NULL, filename);
        result = this->rawOpen(gGolStreamPath);
    }

    if (result != 0) {
        return result;
    }

    this->state = STREAM_OPEN;
    if (!(flags & OPEN_KEEP_BUFFER) || this->buffer == 0) {
        if (this->buffer != NULL) {
            delete[] this->buffer;
            this->buffer = NULL;
        }

        if (bufferSize != 0) {
            bufferSize += bufferSize & 1;
            Heap_PushId(gGolStreamHeapId);
            this->buffer = new u8[bufferSize];
            Heap_PopId();
            if (this->buffer == NULL) {
                this->close();
                return IOERR_NO_MEMORY;
            }
        }
        this->bufferCapacity = bufferSize;
    }
    return result;
}

s32 GolStream::close() {
    if (isArchiveMode()) {
        s32 result = gGolStreamArchives[this->archiveIndex].close();
        this->archiveIndex = -1;
        this->openFlags = 0;
        this->state = 0;
        return result;
    }
    this->rawClose();
    if (!(this->openFlags & OPEN_KEEP_BUFFER)) {
        if (this->buffer) {
            delete[] this->buffer;
            this->buffer = NULL;
        }
    }
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->openFlags = 0;
    this->state = 0;
    this->archiveIndex = -1;
    return 0;
}

s32 GolStream::readAt(u32 pos, void* buf, u32 len, s32* actual) {
    s32 chunkActual;
    s32 rawActual;
    s32 result;
    void* src;
    u32 avail;
    *actual = 0;
    if (!isOpen()) {
        return IOERR_NOT_OPEN;
    }
    if (len == 0) {
        return IOERR_INVALID_VALUE;
    }

    while (len >= 0x1001) {
        result = this->readAt(pos, buf, 0x1000, &chunkActual);
        if (result != 0) {
            return result;
        }
        *actual += chunkActual;
        buf = (u8*)buf + chunkActual;
        len -= chunkActual;
        pos += chunkActual;
    }

    if (isArchiveMode()) {
        if (pos >= this->fileSize) {
            return IOERR_EOF;
        }
        if (this->fileSize < (pos + len)) {
            len = this->fileSize - pos;
        }
        chunkActual = *actual;
        result = gGolStreamArchives[this->archiveIndex].read(pos + this->fileOffset, buf, len, actual);
        *actual += chunkActual;
        return result;
    }

    if (isBuffered()) {
        if (pos >= this->bufferStart && pos < this->bufferEnd) {
            src = this->buffer + (pos - this->bufferStart);
            if (this->bufferEnd >= (pos + len)) {
                memcpy(buf, src, len);
                *actual += len;
                return 0;
            }
            avail = this->bufferEnd - pos;
            memcpy(buf, src, avail);
            buf = (u8*)buf + avail;
            pos += avail;
            *actual += avail;
            len -= avail;
        }
    }

    if (this->fileOffset != pos) {
        result = this->seek(pos);
        if (result != 0) {
            return result;
        }
    }

    if (this->buffer) {
        while (1) {
            this->state &= ~STREAM_BUFFERED;
            result = this->rawRead(this->buffer, this->bufferCapacity, &rawActual);
            if (result != 0) {
                if (result == IOERR_EOF && *actual != 0) {
                    return 0;
                }
                return result;
            }
            this->state |= STREAM_BUFFERED;
            this->bufferStart = this->fileOffset;
            this->bufferEnd = this->fileOffset + rawActual;
            src = this->buffer + (pos - this->bufferStart);
            if (this->bufferEnd >= (pos + len)) {
                memcpy(buf, src, len);
                *actual += len;
                len = 0;
            } else {
                avail = this->bufferEnd - pos;
                memcpy(buf, src, avail);
                buf = (u8*)buf + avail;
                pos += avail;
                len -= avail;
                *actual += avail;
            }
            this->fileOffset += rawActual;
            if (len == 0) {
                break;
            }
        }
    } else {
        result = this->rawRead(buf, len, &rawActual);
        if (result != 0) {
            if (result == IOERR_EOF && *actual != 0) {
                return 0;
            }
            return result;
        }
        *actual += rawActual;
        this->fileOffset += rawActual;
    }
    return result;
}

s32 GolStream::read(u8* buf, s32 len) {
    s32 result;
    if (!isOpen()) {
        return IOERR_NOT_OPEN;
    }
    if (len == 0) {
        return IOERR_INVALID_VALUE;
    }
    if (isArchiveMode()) {
        if (this->readCursor >= this->fileSize) {
            return IOERR_EOF;
        }
        u32 origLen = len;
        if (this->fileSize < this->readCursor + len) {
            len = this->fileSize - this->readCursor;
        }
        u32 actual;
        result = gGolStreamArchives[this->archiveIndex].readLine(this->readCursor + this->fileOffset, buf, len, origLen, &actual);
        if (result != 0) {
            return result;
        }
        this->readCursor += actual;
        return 0;
    }
    u32 bytesRead = 0;
    while (1) {
        u32 filePos = this->fileOffset;
        if (isBuffered()) {
            if (filePos >= this->bufferStart && filePos < this->bufferEnd) {
                s32 offset = filePos - this->bufferStart;
                while (1) {
                    result = this->buffer[offset];
                    if (result == '\n') {
                        buf[bytesRead] = 0;
                        if (bytesRead != 0 && buf[bytesRead - 1] == '\r') {
                            buf[bytesRead - 1] = 0;
                        }
                        this->fileOffset = this->bufferStart + offset + 1;
                        return 0;
                    }
                    if (bytesRead >= len) {
                        buf[len - 1] = 0;
                        this->fileOffset = this->bufferStart + offset;
                        return 0;
                    }
                    filePos++;
                    offset++;
                    buf[bytesRead++] = result;
                    if (filePos >= this->bufferEnd) {
                        this->fileOffset = filePos;
                        break;
                    }
                }
            }
        }
        this->state &= ~STREAM_BUFFERED;
        s32 actual;
        result = this->rawRead(this->buffer, this->bufferCapacity, &actual);
        if (result != 0) {
            if (result == IOERR_EOF && bytesRead != 0) {
                *(buf + bytesRead) = 0;
                return 0;
            }
            return result;
        }
        this->state |= STREAM_BUFFERED;
        this->bufferStart = this->fileOffset;
        this->bufferEnd = this->fileOffset + actual;
    }
}

void GolStream::buildPath(const char* dir, const char* filename) {
    gGolStreamPath[0] = '\0';
    u32 nameLen = strlen(filename);
    if (nameLen >= 256) {
        __assert("", 0, 0, 0);
    }
    u32 dirLen = 0;
    s32 isAbsolute = 0;
    if (filename[0] == '\\' && filename[1] == '\\') {
        filename++;
        isAbsolute = 1;
    } else if ((D_80064360[filename[0]] & 6) && filename[1] == ':') {
        isAbsolute = 1;
    } else if (dir) {
        dirLen = strlen(dir);
        if (dirLen + nameLen + 1 >= 256) {
            __assert("", 0, 0, 0);
        }
        strcpy(gGolStreamPath, dir);
        if (gGolStreamPath[dirLen - 1] != '\\') {
            gGolStreamPath[dirLen] = '\\';
            gGolStreamPath[dirLen + 1] = '\0';
            dirLen++;
        }
    }
    char* hasBackslash = strrchr(filename, '\\');
    if (isAbsolute) {
        strcpy(gGolStreamPath, filename);
        toUpperCase(gGolStreamPath);
        return;
    }
    char* cwd = getCurrentDir();
    if (hasBackslash) {
        u32 len;
        if (filename[0] == '\\' || cwd == NULL) {
            len = dirLen;
            if (filename[0] == '\\') {
                filename++;
            }
            strcat(gGolStreamPath, filename);
        } else {
            if (strlen(cwd) + dirLen + nameLen + 1 >= 256) {
                __assert("", 0, 0, 0);
            }
            if (cwd[0] == '\\') {
                cwd++;
            }
            strcat(gGolStreamPath, cwd);
            len = strlen(gGolStreamPath);
            if (gGolStreamPath[len - 1] != '\\') {
                gGolStreamPath[len] = '\\';
                gGolStreamPath[len + 1] = '\0';
            }
            strcat(gGolStreamPath, filename);
        }
    } else {
        if (cwd) {
            if (cwd[0]) {
                strcat(gGolStreamPath, cwd);
                strcat(gGolStreamPath, "\\");
            }
        }
        strcat(gGolStreamPath, filename);
        toUpperCase(gGolStreamPath);
        return;
    }
    toUpperCase(gGolStreamPath);
}

s32 GolStream::writeAt(s32 pos, void* buf, s32 len) {
    if (!isOpen()) {
        return IOERR_NOT_OPEN;
    }
    if (this->buffer == NULL || this->bufferCapacity < len) {
        if (this->fileOffset != pos) {
            if (this->seek(pos)) {
                return IOERR_SEEK;
            }
            this->fileOffset = pos;
        }
        s32 err = this->rawWrite(buf, len);
        if (err) {
            return err;
        }
        this->fileOffset += len;
        return 0;
    }
    if (isDirty()) {
        s32 buffered = this->bufferEnd - this->bufferStart;
        if (len + buffered > this->bufferCapacity || pos != this->bufferEnd) {
            if (this->fileOffset != this->bufferStart) {
                if (this->seek(this->bufferStart)) {
                    return IOERR_SEEK;
                }
                this->fileOffset = this->bufferStart;
            }
            s32 err = this->rawWrite(this->buffer, buffered);
            if (err) {
                return err;
            }
            this->fileOffset += buffered;
        } else {
            memcpy(this->buffer + buffered, buf, len);
            this->bufferEnd += len;
            return 0;
        }
    }
    this->bufferStart = pos;
    this->bufferEnd = pos + len;
    this->state |= STREAM_BUFFERED | STREAM_DIRTY;
    memcpy(this->buffer, buf, len);
    return 0;
}

s32 GolStream::writeLine(void* buf, s32 len) {
    char newline[1] = { '\n' };
    if (!isOpen()) {
        return IOERR_NOT_OPEN;
    }
    if (this->buffer == NULL || this->bufferCapacity < len + 1) {
        if (isDirty()) {
            this->flush();
        }
        s32 err = this->rawWrite(buf, len);
        if (err) {
            return err;
        }
        return this->rawWrite(newline, 1);
    }
    if (isDirty()) {
        if (this->bufferCapacity - (this->bufferEnd - this->bufferStart) < len + 1) {
            this->flush();
        }
    }
    memcpy(this->buffer + (this->bufferEnd - this->bufferStart), buf, len);
    this->bufferEnd += len;
    this->buffer[this->bufferEnd - this->bufferStart] = newline[0];
    this->bufferEnd++;
    this->state |= STREAM_BUFFERED | STREAM_DIRTY;
    return 0;
}

s32 GolStream::flush() {
    if (!isOpen()) {
        return IOERR_NOT_OPEN;
    }
    s32 buffered = this->bufferEnd - this->bufferStart;
    if (this->buffer == NULL || !isDirty()) {
        return 0;
    }
    if (buffered == 0) {
        return 0;
    }
    if (!isSequentialMode()) {
        if (this->fileOffset != this->bufferStart) {
            if (this->seek(this->bufferStart)) {
                return IOERR_SEEK;
            }
            this->fileOffset = this->bufferStart;
        }
    }
    s32 err = this->rawWrite(this->buffer, buffered);
    if (err) {
        return err;
    }
    if (isSequentialMode()) {
        this->bufferEnd = this->bufferStart;
    } else {
        this->fileOffset += buffered;
    }
    this->state &= ~STREAM_DIRTY;
    return this->sync();
}

char* GolStream::errorMessage(s32 index) {
    return gGolStreamErrorMessages[index];
}

void GolStream::toUpperCase(char* str) {
    u32 i = 0;
    while (*str && i < 256) {
        *str = toupper(*str);
        str++;
        i++;
    }
}

s32 GolStream::isAbsolutePath(const char* path) {
    if (path[0] == '\\' && path[1] == '\\') {
        return 1;
    }
    if ((D_80064360[path[0]] & 6) && path[1] == ':') {
        return 1;
    }
    return 0;
}

void GolStream::clearSearchPaths() {
    for (u32 i = 0; i < gGolStreamSearchPathCount; i++) {
        if (gGolStreamSearchPaths[i]) {
            delete[] gGolStreamSearchPaths[i];
            gGolStreamSearchPaths[i] = NULL;
        }
    }
}

void GolStream::addSearchPath(const char* path) {
    if (gGolStreamSearchPathCount >= 4) {
        return;
    }
    Heap_PushId(gGolStreamHeapId);
    gGolStreamSearchPaths[gGolStreamSearchPathCount] = new char[strlen(path) + 1];
    Heap_PopId();
    if (gGolStreamSearchPaths[gGolStreamSearchPathCount] == NULL) {
        __assert("", 0, 0, 0);
    }
    strcpy(gGolStreamSearchPaths[gGolStreamSearchPathCount], path);
    gGolStreamSearchPathCount++;
}

void GolStream::resetAllBuffers() {
    s32 count = gGolStreamArchiveCount;
    GolFileSource* archives = gGolStreamArchives;
    while (count > 0) {
        count--;
        GolStream* io = archives->io;
        archives++;
        io->bufferEnd = 0;
        io->bufferStart = 0;
    }
}

s32 GolStream::rawWrite(void* buf, s32 len) {
    return 0;
}

s32 GolStream::sync() {
    return 0;
}

void GolStream::setHeapId(s32 val) {
    gGolStreamHeapId = val;
}

void GolStream::setBuffer(s32 size, s32 allocate, u8* buffer) {
    Heap_PushId(gGolStreamHeapId);
    if (isOpen()) {
        if (allocate) {
            this->buffer = new u8[size];
        } else {
            delete[] this->buffer;
            this->buffer = buffer;
        }
        this->bufferEnd = 0;
        this->bufferStart = 0;
        this->bufferCapacity = size;
        this->state &= ~STREAM_DIRTY;
    }
    Heap_PopId();
}
