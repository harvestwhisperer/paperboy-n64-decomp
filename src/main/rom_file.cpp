#include "common.h"
#include "PR/os_cache.h"
#include "types/gol_stream.h"
#include "types/gol_file_source.h"
#include "src/main/rom_file.h"
#include "src/main/gol_stream.h"
#include "src/main/heap_pool_global.h"

s32 gRomFileHalted = 0;
OSIoMesg gRomFileIoMesg = { 0 };
OSMesg gRomFileDmaMsgBuf = NULL;
OSMesgQueue gRomFileDmaMQ = { 0 };

RomFile::RomFile() {
    this->romAddress = 0;
}

RomFile::~RomFile() {
    this->close();
}

void RomFile_InitDma(void) {
    osCreateMesgQueue(&gRomFileDmaMQ, &gRomFileDmaMsgBuf, 1);
}

s32 RomFile::getRomAddress() {
    if (this->state & 2) {
        u32 offset = this->archiveIndex * sizeof(GolFileSource);
        RomFile* parent = *(RomFile**)(offset + (u32)gGolStreamArchives);
        return this->fileOffset + parent->getRomAddress();
    }
    return this->romAddress;
}

s32 RomFile::rawFindFile(char* path) {
    return 8;
}

s32 RomFile::rawOpen(const char*) {
    return 8;
}

s32 RomFile::rawClose() {
    return 8;
}

s32 RomFile::seek(u32 arg1) {
    if (arg1 >= (u32)this->fileSize) {
        return 0xF;
    }
    this->fileOffset = arg1;
    return 0;
}

s32 RomFile::rawRead(void* buf, s32 size, s32* outActual) {
    s32 nbytes = size;
    s32 remaining = this->fileSize - this->fileOffset;
    if (remaining <= 0) {
        *outActual = 0;
        return 0x10;
    }
    s32 align = this->fileOffset & 1;
    this->fileOffset -= align;
    remaining += align;
    if (remaining < size) {
        nbytes = remaining;
        *outActual = nbytes;
        nbytes += nbytes & 1;
    } else {
        *outActual = nbytes;
    }
    if (gRomFileHalted) {
        for (;;) {}
    }
    osInvalDCache(buf, nbytes);
    osPiStartDma(&gRomFileIoMesg, 0, 0, this->romAddress + this->fileOffset, buf, nbytes, &gRomFileDmaMQ);
    osRecvMesg(&gRomFileDmaMQ, NULL, OS_MESG_BLOCK);
    return 0;
}

s32 RomFile::rawReadAsync(void* buf, s32 size, s32* outActual) {
    s32 nbytes = size;
    s32 remaining = this->fileSize - this->fileOffset;
    if (remaining <= 0) {
        *outActual = 0;
        return 0x10;
    }
    s32 align = this->fileOffset & 1;
    this->fileOffset -= align;
    remaining += align;
    if (remaining < size) {
        nbytes = remaining;
        *outActual = nbytes;
        nbytes += nbytes & 1;
    } else {
        *outActual = nbytes;
    }
    osInvalDCache(buf, nbytes);
    osPiStartDma(&gRomFileIoMesg, 0, 0, this->romAddress + this->fileOffset, buf, nbytes, &gRomFileDmaMQ);
    return 0;
}

s32 RomFile::rawReadWait() {
    osRecvMesg(&gRomFileDmaMQ, NULL, OS_MESG_BLOCK);
    return 0;
}

s32 RomFile::openRom(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (this->state & 1) {
        this->close();
    }
    if (arg4 == 0) {
        return 3;
    }
    if (!(arg3 & 0x20) || this->buffer == NULL) {
        if (this->buffer != NULL) {
            delete[] this->buffer;
            this->buffer = NULL;
        }
        arg4 += arg4 & 1;
        Heap_PushId(gGolStreamHeapId);
        this->buffer = new u8[arg4];
        Heap_PopId();
        if (this->buffer == NULL) {
            return 4;
        }
        this->bufferCapacity = arg4;
    }
    this->openFlags = arg3 | 0x40;
    this->bufferStart = 0;
    this->bufferEnd = 0;
    this->fileOffset = 0;
    this->romAddress = arg1;
    this->fileSize = arg2;
    this->state = 1;
    return 0;
}

s32 RomFile::haltReads() {
    gRomFileHalted = 1;
    return 1;
}
