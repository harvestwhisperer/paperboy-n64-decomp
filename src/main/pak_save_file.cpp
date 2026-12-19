#include "common.h"
#include "types/pak_manager.h"
#include "types/pak_save_file.h"

PakSaveFile::PakSaveFile() {
    fileNo = -1;
    fileSystem = NULL;
}

s32 PakSaveFile::rawClose() {
    this->fileNo = -1;
    this->fileSystem = NULL;
    return 0;
}

s32 PakSaveFile::rawRead(void* buf, s32 len, s32* out) {
    N64ControllerSystem* ncs = this->fileSystem->manager->system;
    *out = 0;
    s32 r = ncs->pfsReadWriteFile(&this->fileSystem->pfs, this->fileNo, 0, this->fileOffset, len, (u8*)buf);
    if (r == 6)
        return 0xD;
    if (r == 0)
        *out = len;
    this->fileSystem->setStateFromPfsError(r);
    return this->fileSystem->state;
}

s32 PakSaveFile::rawWrite(void* buf, s32 len) {
    PakFileSystem* o = this->fileSystem;
    N64ControllerSystem* ncs = o->manager->system;
    s32 r = ncs->pfsReadWriteFile(&o->pfs, this->fileNo, 1, this->fileOffset, len, (u8*)buf);
    if (r == 6)
        return 0xE;
    this->fileSystem->setStateFromPfsError(r);
    return this->fileSystem->state;
}

s32 PakSaveFile::sync() {
    return 0;
}

s32 PakSaveFile::seek(u32 pos) {
    this->fileOffset = pos;
    return 0;
}

s32 PakSaveFile::openPakFile(PakFileSystem* pakFile, const char* path, s32 length) {
    char ext[4];
    char name[16];
    s32 r;

    PakFileSystem::splitPath(path, name, ext);
    this->fileSystem = pakFile;

    if (pakFile->state != 0) {
        s32 v = pakFile->mount();
        if (v != 0)
            return v;
    }

    PakFileSystem* o = this->fileSystem;
    PakManager* stone = o->manager;
    PakManager* findStone = stone;
    N64ControllerSystem& ncs = *stone->system;

    if (this->openFlags & 1) {
        u16 companyCode;
        s32 gameCode;
        r = ncs.pfsAllocateFile(&o->pfs, (companyCode = stone->companyCode), (gameCode = stone->gameCode), (u8*)name, (u8*)ext, length, &this->fileNo);
        if (r == 7)
            return 0x17;
        if (r == 8)
            return 0x16;
        if (r == 9)
            return 0xA;
    } else {
        u16 companyCode;
        s32 gameCode;
        r = ncs.pfsFindFile(&o->pfs, (companyCode = findStone->companyCode), (gameCode = findStone->gameCode), (u8*)name, (u8*)ext, &this->fileNo);
        if (r == 5)
            return 8;
    }

    this->fileSystem->setStateFromPfsError(r);
    return this->fileSystem->state;
}
