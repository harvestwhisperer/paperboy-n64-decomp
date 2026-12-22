#include "common.h"
#include "types/pak_manager.h"
#include "types/pak_file_system.h"
#include "src/main/pak_note_name.h"
#include "types/gol_stream.h"

inline PakFileSystem::PakFileSystem() {
    manager = NULL;
    port = 0;
    memset(&pfs, 0, sizeof(pfs));
}

inline PakFileSystem::~PakFileSystem() {
    this->detach();
}

s32 PakFileSystem::deleteFile(const char* name) {
    u8 pad[24];
    FileInfo info;
    OSPfsState entry;
    s32 found = 0;
    u32 i = 0;

    for (i = 0; i < 16; i++) {
        this->getFileInfo(i, &info);
        if (stricmp(name, info.name) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        return IOERR_NOT_FOUND;
    }

    this->manager->system->pfsFileState(&this->pfs, i, &entry);
    PakManager* s = this->manager;
    N64ControllerSystem* unk4 = s->system;
    OSPfs* pfs = &this->pfs;
    s32 status = unk4->pfsDeleteFile(pfs, entry.company_code, entry.game_code, (u8*)entry.game_name, (u8*)entry.ext_name);
    if (status == PFS_ERR_INVALID) {
        return IOERR_NOT_FOUND;
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}

s32 PakFileSystem::deleteFileInfo(FileInfo* arg1) {
    char extBuf[4];
    char nameBuf[16];
    char* extPtr = extBuf;

    memset(nameBuf, 0, 0x10);
    memset(extPtr, 0, 4);

    s32 dotPos = 0;
    s32 len = 0;
    if (arg1->name[0]) {
        s32 dot = '.';
        const char* p = arg1->name;
        do {
            if (*p == dot) {
                dotPos = len;
            }
            p++;
            len++;
        } while (*p);
    }
    if (dotPos != 0) {
        len = dotPos;
    }
    Pak_AsciiToNoteName(arg1->name, nameBuf, len);
    if (arg1->name[len] == '.') {
        len++;
        s32 extLen = 0;
        if (arg1->name[len]) {
            do {
                extLen++;
            } while (arg1->name[len + extLen]);
        }
        Pak_AsciiToNoteName(arg1->name + len, extPtr, extLen);
    }

    PakManager* s = this->manager;
    N64ControllerSystem* unk4 = s->system;
    OSPfs* pfs = &this->pfs;
    s32 status = unk4->pfsDeleteFile(pfs, (u16)arg1->companyCode, arg1->gameCode, (u8*)nameBuf, (u8*)extBuf);
    if (status == PFS_ERR_INVALID) {
        return IOERR_NOT_FOUND;
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}

inline void PakFileSystem::attach(PakManager* arg0, s32 mode, s32 hasInit) {
    this->manager = arg0;
    this->port = mode;
    if (hasInit) {
        this->mount();
    } else {
        this->state = IOERR_NO_PAK;
    }
}

inline s32 PakFileSystem::mount() {
    s32 success = 0;
    N64ControllerSystem* x = this->manager->system;
    N64ControllerSystem* y = x;
    if (x->isJoyport(this->port) != 0) {
        success = x->isAbsolute(this->port) != 0;
    }
    if (success) {
        this->setStateFromPfsError(y->pfsInitPak(&this->pfs, this->port));
    } else {
        this->state = IOERR_NO_PAK;
    }
    return this->state;
}

inline s32 PakFileSystem::repair() {
    s32 status = this->manager->system->pfsRepairId(&this->pfs);
    this->setStateFromPfsError(status);
    if (this->state == 0) {
        return this->mount();
    }
    return this->state;
}

inline void PakFileSystem::setStateFromPfsError(s32 mode) {
    switch (mode) {
        case 0:
            this->state = 0;
            break;
        case PFS_ERR_NOPACK:
            this->state = IOERR_NO_PAK;
            break;
        case PFS_ERR_NEW_PACK:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case PFS_ERR_CONTRFAIL:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case PFS_ERR_ID_FATAL:
            this->state = IOERR_PAK_DEAD;
            break;
        case PFS_ERR_INCONSISTENT:
        case PFS_ERR_INVALID:
        case PFS_ERR_BAD_DATA:
        case PFS_DATA_FULL:
        case PFS_DIR_FULL:
        case PFS_ERR_EXIST:
        default:
            this->state = IOERR_GENERAL;
            break;
    }
}

inline void PakFileSystem::detach() {
    this->manager = NULL;
}

inline s32 PakFileSystem::findFile(const char* path) {
    char ext[4];
    char name[16];
    s32 header[2];
    splitPath(path, name, ext);
    PakManager* s = this->manager;
    OSPfs* pfs = &this->pfs;
    N64ControllerSystem* unk4 = s->system;
    u16 unkA = s->companyCode;
    u32 unkC;
    s32 status = unk4->pfsFindFile(pfs, unkA, (unkC = s->gameCode), (u8*)name, (u8*)ext, header);
    if (status == PFS_ERR_INVALID) {
        return IOERR_NOT_FOUND;
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}

inline void PakFileSystem::splitPath(const char* path, char* name, char* ext) {
    memset(name, 0, 0x10);
    memset(ext, 0, 4);

    s32 dotPos = 0;
    s32 len = 0;
    if (*path) {
        s32 dot = '.';
        const char* p = path;
        do {
            if (*p == dot) {
                dotPos = len;
            }
            p++;
            len++;
        } while (*p);
    }

    if (dotPos != 0) {
        len = dotPos;
    }

    Pak_AsciiToNoteName(path, name, len);

    if (path[len] == '.') {
        len++;
        s32 extLen = 0;
        if (path[len]) {
            do {
                extLen++;
            } while (path[len + extLen]);
        }
        Pak_AsciiToNoteName(path + len, ext, extLen);
    }
}

inline s32 PakFileSystem::getFileCounts(s32* out1, s32* out2) {
    s32 outSecond;
    s32 outFirst;
    s32 status = this->manager->system->pfsNumFiles(&this->pfs, &outFirst, &outSecond);
    *out1 = outSecond;
    if (out2) {
        *out2 = outFirst;
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}

inline s32 PakFileSystem::getFileInfo(s32 arg1, FileInfo* info) {
    OSPfsState entry;
    s32 status = this->manager->system->pfsFileState(&this->pfs, arg1, &entry);
    if (status == 0) {
        info->fileSize = entry.file_size;
        info->companyCode = entry.company_code;
        info->gameCode = entry.game_code;
        memset(info, 0, 0x20);
        Pak_NoteNameToAscii(entry.game_name, info->name, 0x10);
        s32 sz = strlen(info->name);
        if (entry.ext_name[0]) {
            info->name[sz++] = '.';
            Pak_NoteNameToAscii(entry.ext_name, &info->name[sz], 4);
        }
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}

inline s32 PakFileSystem::getFreeBlocks(s32* out) {
    s32 outVal;
    s32 status = this->manager->system->pfsFreeBlocks(&this->pfs, &outVal);
    if (status == 0) {
        *out = outVal;
    }
    switch (status) {
        case 0:
            this->state = 0;
            break;
        case 1:
            this->state = IOERR_NO_PAK;
            break;
        case 2:
            this->flag = 1;
            this->state = IOERR_NEW_PAK;
            break;
        case 4:
            this->state = IOERR_PAK_CONTROLLER;
            break;
        case 10:
            this->state = IOERR_PAK_DEAD;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            this->state = 1;
            break;
    }
    return this->state;
}
