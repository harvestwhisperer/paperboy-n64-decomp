#include "common.h"
#include "types/gol_stream.h"
#include "types/save_file_system.h"

SaveFileSystem::SaveFileSystem() {
    state = 0;
    flag = 0;
}

SaveFileSystem::~SaveFileSystem() {
}

s32 SaveFileSystem::getFileCounts(s32*, s32*) {
    return IOERR_NOT_SUPPORTED;
}

s32 SaveFileSystem::getFreeBlocks(s32*) {
    return IOERR_NOT_SUPPORTED;
}

s32 SaveFileSystem::getFileInfo(s32, FileInfo*) {
    return IOERR_NOT_SUPPORTED;
}

s32 SaveFileSystem::deleteFileInfo(FileInfo*) {
    return IOERR_NOT_SUPPORTED;
}
