#include "common.h"
#include "types/save/save_game_file.h"
#include "src/main/gol_stream.h"
#include "src/main/heap_pool_global.h"

SaveGameFile::~SaveGameFile() {
    if (this->buffer != NULL) {
        delete[] this->buffer;
        this->buffer = NULL;
    }
    this->close();
}

s32 SaveGameFile::func_80045934() {
    return IOERR_NOT_FOUND;
}

s32 SaveGameFile::open(const char*, s32, s32) {
    return IOERR_NOT_FOUND;
}

s32 SaveGameFile::openOnPak(PakFileSystem* pakFile, const char* path, s32 openFlags, s32 capacity, s32 length) {
    this->openFlags = openFlags;
    this->state = 0;
    this->readCursor = 0;
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->fileOffset = 0;
    s32 r = this->openPakFile(pakFile, path, length);
    if (r != 0)
        return r;
    this->state = STREAM_OPEN;
    if (openFlags & OPEN_KEEP_BUFFER && this->buffer) {
    } else {
        if (this->buffer != NULL) {
            delete[] this->buffer;
            this->buffer = NULL;
        }
        if (capacity != 0) {
            capacity += (capacity & 1);
            Heap_PushId(gGolStreamHeapId);
            this->buffer = new u8[capacity];
            Heap_PopId();
            if (this->buffer == NULL) {
                this->close();
                return IOERR_NO_MEMORY;
            }
        }
        this->bufferCapacity = capacity;
    }

    return 0;
}

s32 SaveGameFile::close() {
    if (!(this->openFlags & OPEN_KEEP_BUFFER)) {
        if (this->buffer != NULL) {
            delete[] this->buffer;
            this->buffer = NULL;
        }
    }
    s32 r = this->rawClose();
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->openFlags = 0;
    this->state = 0;
    return r;
}
