#include "common.h"
#include "types/gol_file_source.h"
#include "src/main/gol_file_source.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline come out at the end of the TU in
// reverse order of definition; only readLine and load are emitted in place.

const char* gJamReadErrorMessage = "Error reading JAM file.";
s32 gGolDirEntryHeapId = -1;
static char sJamNameBuffer[12];
static u8 sJamLineBuffer[64];

bool GolFileSource::hasIO() {
    return this->io != NULL;
}

GolStream* GolFileSource::getIO() {
    return this->io;
}

GolDirEntry::FileEntry* GolFileSource::getCurFile() {
    return this->curFile;
}

GolFileSource::GolFileSource() {
    this->io = NULL;
    this->fileOpen = 0;
    this->curFile = NULL;
}

GolFileSource::~GolFileSource() {
    reset();
}

void GolFileSource::open(GolStream* io) {
    s32 bytesRead;
    this->io = io;
    this->fileOpen = 0;
    if (io->readAt(0, sJamLineBuffer, 4, &bytesRead) != 0) {
        __assert("", 0, 0, 0);
    }
    if (memcmp(sJamLineBuffer, "LJAM", 4) != 0) {
        __assert("", 0, 0, 0);
    }
}

void GolFileSource::reset() {
    this->root.reset();
    this->io = NULL;
    this->fileOpen = 0;
}

s32 GolFileSource::locate(const char* path, u32* outOffset, u32* outSize) {
    GolDirEntry* node = &this->root;
    int i = -1;

    while (1) {
        u32 bufferPos = 0;
        while (path[++i] && path[i] != '\\') {
            if (bufferPos >= 12) {
                return IOERR_NOT_SUPPORTED;
            }
            sJamNameBuffer[bufferPos++] = path[i];
        }
        if (bufferPos < 12) {
            sJamNameBuffer[bufferPos] = 0;
        }
        if (path[i] == '\\') {
            node = node->findFolder(sJamNameBuffer, this->io);
            if (node == NULL) {
                return IOERR_NOT_FOUND;
            }
        } else {
            break;
        }
    }
    GolDirEntry::FileEntry* res = node->findFile(sJamNameBuffer, this->io);
    if (res == NULL) {
        return IOERR_NOT_FOUND;
    }
    *outOffset = res->offset;
    *outSize = res->size;
    this->fileOpen = 1;
    return 0;
}

s32 GolFileSource::findFile(const char* path) {
    GolDirEntry* node = &this->root;
    int i = -1;

    while (1) {
        u32 bufferPos = 0;
        while (path[++i] && path[i] != '\\') {
            if (bufferPos >= 12) {
                return IOERR_NOT_SUPPORTED;
            }
            sJamNameBuffer[bufferPos++] = path[i];
        }
        if (bufferPos < 12) {
            sJamNameBuffer[bufferPos] = 0;
        }
        if (path[i] == '\\') {
            node = node->findFolder(sJamNameBuffer, this->io);
            if (node == NULL) {
                return IOERR_NOT_FOUND;
            }
        } else {
            break;
        }
    }
    GolDirEntry::FileEntry* res = node->findFile(sJamNameBuffer, this->io);
    if (res == NULL) {
        return IOERR_NOT_FOUND;
    }
    this->curFile = res;
    return 0;
}

s32 GolFileSource::close() {
    this->fileOpen = 0;
    return 0;
}

s32 GolFileSource::read(s32 offset, void* buf, s32 size, s32* outRead) {
    return this->io->readAt(offset, buf, size, outRead);
}

s32 GolFileSource::readLine(s32 offset, u8* buffer, u32 bufferSize, u32 maxLength, u32* processedLength) {
    *processedLength = 0;
    if (bufferSize == 0) {
        return IOERR_GENERAL;
    }

    u32 currentOffset = 0;
    u32 totalProcessed = 0;
    u32 remainingSize = bufferSize;
    s32 hasCR = 0;
    u32 chunkSize;

    while (1) {
        if (remainingSize > 64) {
            chunkSize = 64;
        } else {
            chunkSize = remainingSize;
        }

        s32 bytesProcessed;
        s32 result = this->io->readAt(offset + currentOffset, buffer + currentOffset, chunkSize, &bytesProcessed);
        if (result != 0) {
            return result;
        }
        totalProcessed += bytesProcessed;

        if (currentOffset < totalProcessed) {
            do {
                u8 ch = buffer[currentOffset];
                if (ch == '\r') {
                    hasCR = 1;
                } else if (ch == '\n') {
                    *processedLength = currentOffset + 1;
                    if (hasCR) {
                        buffer[currentOffset - 1] = 0;
                    } else {
                        buffer[currentOffset] = 0;
                    }
                    return 0;
                } else if (ch == 0x1A || ch == '\0') {
                    *processedLength = currentOffset + 1;
                    buffer[currentOffset] = 0;
                    return 0;
                } else {
                    hasCR = 0;
                }
                currentOffset++;
            } while (currentOffset < totalProcessed);
        }

        remainingSize -= chunkSize;
        if (remainingSize == 0 && (u32)bytesProcessed >= chunkSize) {
            break;
        }
    }

    if (totalProcessed == 0) {
        *processedLength = 0;
        *buffer = 0;
        return IOERR_EOF;
    }
    if (totalProcessed < maxLength) {
        *processedLength = totalProcessed;
        buffer[totalProcessed] = 0;
    } else {
        *processedLength = bufferSize;
        buffer[bufferSize - 1] = 0;
    }
    return 0;
}

void GolFileSource::resetRoot() {
    this->root.reset();
}

void GolDirEntry_SetHeapId(s32 h) {
    gGolDirEntryHeapId = h;
}

GolDirEntry::GolDirEntry() {
    this->name[0] = 0;
    this->initialized = 0;
    this->offset = 4;
    this->fileCount = 0;
    this->files = NULL;
    this->folderCount = 0;
    this->folders = NULL;
}

void GolDirEntry::reset() {
    this->initialized = 0;
    if (this->folders) {
        for (u32 i = 0; i < this->folderCount; i++) {
            this->folders[i].reset();
        }
        if (this->folders) {
            delete[] this->folders;
        }
        this->folders = NULL;
        this->folderCount = 0;
    }
    if (this->files) {
        delete[] this->files;
        this->files = NULL;
        this->fileCount = 0;
    }
}

GolDirEntry* GolDirEntry::findFolder(const char* name, GolStream* io) {
    if (!this->initialized) {
        this->load(io);
    }
    for (u32 i = 0; i < this->folderCount; i++) {
        if (strncmp(this->folders[i].name, name, 12) == 0) {
            return &this->folders[i];
        }
    }
    return NULL;
}

GolDirEntry::FileEntry* GolDirEntry::findFile(const char* name, GolStream* io) {
    if (!this->initialized) {
        this->load(io);
    }
    for (u32 i = 0; i < this->fileCount; i++) {
        if (strncmp(this->files[i].name, name, 12) == 0) {
            return &this->files[i];
        }
    }
    return NULL;
}

void GolDirEntry::load(GolStream* io) {
    u32 i;
    s32 bytesRead;
    if (this->initialized) {
        return;
    }
    s32 offset = this->offset;

    if (io->readAt(offset, sJamLineBuffer, 4, &bytesRead) != 0) {
        __assert("", 0, 0, 0);
    }
    offset += 4;
    this->fileCount = sJamLineBuffer[0] + (sJamLineBuffer[1] << 8)
                    + (sJamLineBuffer[2] << 16) + (sJamLineBuffer[3] << 24);
    if (this->fileCount > 100000) {
        __assert("", 0, 0, 0);
    }

    if (this->fileCount != 0) {
        Heap_PushId(gGolDirEntryHeapId);
        this->files = (GolDirEntry::FileEntry*)new u8[this->fileCount * sizeof(GolDirEntry::FileEntry)];
        Heap_PopId();
        if (this->files == NULL) {
            __assert("", 0, 0, 0);
        }
        for (i = 0; i < this->fileCount; i++) {
            if (io->readAt(offset, sJamLineBuffer, 20, &bytesRead) != 0) {
                __assert("", 0, 0, 0);
            }
            offset += bytesRead;
            memcpy(this->files[i].name, sJamLineBuffer, 12);
            this->files[i].offset = sJamLineBuffer[12] + (sJamLineBuffer[13] << 8)
                                  + (sJamLineBuffer[14] << 16) + (sJamLineBuffer[15] << 24);
            this->files[i].size   = sJamLineBuffer[16] + (sJamLineBuffer[17] << 8)
                                  + (sJamLineBuffer[18] << 16) + (sJamLineBuffer[19] << 24);
        }
    }

    if (io->readAt(offset, sJamLineBuffer, 4, &bytesRead) != 0) {
        __assert("", 0, 0, 0);
    }
    offset += 4;
    this->folderCount = sJamLineBuffer[0] + (sJamLineBuffer[1] << 8)
                      + (sJamLineBuffer[2] << 16) + (sJamLineBuffer[3] << 24);
    if (this->folderCount > 100000) {
        __assert("", 0, 0, 0);
    }

    if (this->folderCount != 0) {
        Heap_PushId(gGolDirEntryHeapId);
        this->folders = new GolDirEntry[this->folderCount];
        Heap_PopId();
        if (this->folders == NULL) {
            __assert("", 0, 0, 0);
        }
        for (i = 0; i < this->folderCount; i++) {
            if (io->readAt(offset, sJamLineBuffer, 16, &bytesRead) != 0) {
                __assert("", 0, 0, 0);
            }
            offset += bytesRead;
            memcpy(this->folders[i].name, sJamLineBuffer, 12);
            this->folders[i].initialized = 0;
            this->folders[i].offset = sJamLineBuffer[12] + (sJamLineBuffer[13] << 8)
                                    + (sJamLineBuffer[14] << 16) + (sJamLineBuffer[15] << 24);
        }
    }
    this->initialized = 1;
}
