#include "common.h"
#include "types/gol_file_source.h"
#include "src/main/gol_file_source.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

INCLUDE_RODATA("src/main/gol_file_source", D_80004870);

INCLUDE_RODATA("src/main/gol_file_source", D_80004888);

s32 GolFileSource::readLine(s32 offset, u8* buffer, u32 bufferSize, u32 maxLength, u32* processedLength) {
    *processedLength = 0;
    if (bufferSize == 0) {
        return 1;
    }

    u32 currentOffset = 0;
    u32 totalProcessed = 0;
    u32 remainingSize = bufferSize;
    s32 hasCR = 0;
    u32 chunkSize;

    while (1) {
        if (remainingSize > 0x40) {
            chunkSize = 0x40;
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
                if (ch == 0x0D) {
                    hasCR = 1;
                } else if (ch == 0x0A) {
                    *processedLength = currentOffset + 1;
                    if (hasCR) {
                        buffer[currentOffset - 1] = 0;
                    } else {
                        buffer[currentOffset] = 0;
                    }
                    return 0;
                } else if (ch == 0x1A || ch == 0x00) {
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
        return 0x10;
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

#ifdef NON_MATCHING
void GolDirEntry::load(GolStream* io) {  // differs: `this` in $s2, not $s3; 15 instructions longer
    s32 bytesRead;
    if (this->initialized) {
        return;
    }
    s32 offset = this->offset;

    if (io->readAt(offset, gJamLineBuffer, 4, &bytesRead) != 0) {
        __assert(D_80004888, 0, 0, 0);
    }
    offset += 4;
    this->fileCount = gJamLineBuffer[0] + (gJamLineBuffer[1] << 8)
                    + (gJamLineBuffer[2] << 16) + (gJamLineBuffer[3] << 24);
    if (this->fileCount > 0x186A0) {
        __assert(D_80004888, 0, 0, 0);
    }

    if (this->fileCount != 0) {
        Heap_PushId(gGolDirEntryHeapId);
        this->files = (GolDirEntry::FileEntry*)new u8[this->fileCount * sizeof(GolDirEntry::FileEntry)];
        Heap_PopId();
        if (this->files == NULL) {
            __assert(D_80004888, 0, 0, 0);
        }
        for (u32 i = 0; i < this->fileCount; i++) {
            if (io->readAt(offset, gJamLineBuffer, 0x14, &bytesRead) != 0) {
                __assert(D_80004888, 0, 0, 0);
            }
            offset += bytesRead;
            memcpy(this->files[i].name, gJamLineBuffer, 12);
            this->files[i].offset = gJamLineBuffer[0xC] + (gJamLineBuffer[0xD] << 8)
                                  + (gJamLineBuffer[0xE] << 16) + (gJamLineBuffer[0xF] << 24);
            this->files[i].size   = gJamLineBuffer[0x10] + (gJamLineBuffer[0x11] << 8)
                                  + (gJamLineBuffer[0x12] << 16) + (gJamLineBuffer[0x13] << 24);
        }
    }

    if (io->readAt(offset, gJamLineBuffer, 4, &bytesRead) != 0) {
        __assert(D_80004888, 0, 0, 0);
    }
    offset += 4;
    this->folderCount = gJamLineBuffer[0] + (gJamLineBuffer[1] << 8)
                      + (gJamLineBuffer[2] << 16) + (gJamLineBuffer[3] << 24);
    if (this->folderCount > 0x186A0) {
        __assert(D_80004888, 0, 0, 0);
    }

    if (this->folderCount != 0) {
        Heap_PushId(gGolDirEntryHeapId);
        this->folders = new GolDirEntry[this->folderCount];
        for (s32 j = (s32)this->folderCount - 1; j >= 0; j--) {
            this->folders[j].name[0] = 0;
            this->folders[j].initialized = 0;
            this->folders[j].offset = 4;
            this->folders[j].fileCount = 0;
            this->folders[j].files = NULL;
            this->folders[j].folderCount = 0;
            this->folders[j].folders = NULL;
        }
        Heap_PopId();
        if (this->folders == NULL) {
            __assert(D_80004888, 0, 0, 0);
        }
        for (u32 i = 0; i < this->folderCount; i++) {
            if (io->readAt(offset, gJamLineBuffer, 0x10, &bytesRead) != 0) {
                __assert(D_80004888, 0, 0, 0);
            }
            offset += bytesRead;
            memcpy(this->folders[i].name, gJamLineBuffer, 12);
            this->folders[i].initialized = 0;
            this->folders[i].offset = gJamLineBuffer[0xC] + (gJamLineBuffer[0xD] << 8)
                                    + (gJamLineBuffer[0xE] << 16) + (gJamLineBuffer[0xF] << 24);
        }
    }
    this->initialized = 1;
}
#else
INCLUDE_ASM("src/main/gol_file_source", load__11GolDirEntryP9GolStream);
#endif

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

GolDirEntry* GolDirEntry::init() {
    this->name[0] = 0;
    this->initialized = 0;
    this->offset = 4;
    this->fileCount = 0;
    this->files = NULL;
    this->folderCount = 0;
    this->folders = NULL;
    return this;
}

void GolDirEntry_SetHeapId(s32 h) {
    gGolDirEntryHeapId = h;
}

void GolFileSource::resetRoot() {
    this->root.reset();
}

s32 GolFileSource::read(s32 offset, void* buf, s32 size, s32* outRead) {
    return this->io->readAt(offset, buf, size, outRead);
}

s32 GolFileSource::close() {
    this->unk4 = 0;
    return 0;
}

s32 GolFileSource::findFile(const char* path) {
    GolDirEntry* node = &this->root;
    int i = -1;

    while (1) {
        u32 bufferPos = 0;
        while (path[++i] && path[i] != '\\') {
            if (bufferPos >= 12) {
                return 6;
            }
            gJamNameBuffer[bufferPos++] = path[i];
        }
        if (bufferPos < 12) {
            gJamNameBuffer[bufferPos] = 0;
        }
        if (path[i] == '\\') {
            node = node->findFolder(gJamNameBuffer, this->io);
            if (node == NULL) {
                return 8;
            }
        } else {
            break;
        }
    }
    GolDirEntry::FileEntry* res = node->findFile(gJamNameBuffer, this->io);
    if (res == NULL) {
        return 8;
    }
    this->curFile = res;
    return 0;
}

s32 GolFileSource::locate(const char* path, u32* outOffset, u32* outSize) {
    GolDirEntry* node = &this->root;
    int i = -1;

    while (1) {
        u32 bufferPos = 0;
        while (path[++i] && path[i] != '\\') {
            if (bufferPos >= 12) {
                return 6;
            }
            gJamNameBuffer[bufferPos++] = path[i];
        }
        if (bufferPos < 12) {
            gJamNameBuffer[bufferPos] = 0;
        }
        if (path[i] == '\\') {
            node = node->findFolder(gJamNameBuffer, this->io);
            if (node == NULL) {
                return 8;
            }
        } else {
            break;
        }
    }
    GolDirEntry::FileEntry* res = node->findFile(gJamNameBuffer, this->io);
    if (res == NULL) {
        return 8;
    }
    *outOffset = res->offset;
    *outSize = res->size;
    this->unk4 = 1;
    return 0;
}

void GolFileSource::reset() {
    this->root.reset();
    this->io = NULL;
    this->unk4 = 0;
}

void GolFileSource::open(GolStream* io) {
    s32 bytesRead;
    this->io = io;
    this->unk4 = 0;
    if (io->readAt(0, gJamLineBuffer, 4, &bytesRead) != 0) {
        __assert(D_80004888, 0, 0, 0);
    }
    if (memcmp(gJamLineBuffer, "LJAM", 4) != 0) {
        __assert(D_80004888, 0, 0, 0);
    }
}

GolFileSource::~GolFileSource() {
    reset();
}

GolFileSource::GolFileSource() {
    this->root.init();
    this->io = NULL;
    this->unk4 = 0;
    this->curFile = NULL;
}

GolDirEntry::FileEntry* GolFileSource::getCurFile() {
    return this->curFile;
}

GolStream* GolFileSource::getIO() {
    return this->io;
}

bool GolFileSource::hasIO() {
    return this->io != NULL;
}
