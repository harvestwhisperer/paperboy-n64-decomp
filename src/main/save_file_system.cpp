#include "common.h"
#include "types/save_file_system.h"

s32 SaveFileSystem::deleteFileInfo(FileInfo*) {
    return 6;
}

s32 SaveFileSystem::getFileInfo(s32, FileInfo*) {
    return 6;
}

s32 SaveFileSystem::getFreeBlocks(s32*) {
    return 6;
}

s32 SaveFileSystem::getFileCounts(s32*, s32*) {
    return 6;
}

SaveFileSystem::~SaveFileSystem() {
}

SaveFileSystem::SaveFileSystem() {
    state = 0;
    flag = 0;
}

void SaveFileSystem::clearFlag() {
    flag = 0;
}

s32 SaveFileSystem::getFlag() {
    return flag;
}

s32 SaveFileSystem::getState() {
    return state;
}

s32 SaveFileSystem::isInactive() {
    return state == 0;
}

s32 SaveFileSystem::activate() {
    state = 1;
    return 1;
}

s32 SaveFileSystem::setMode15() {
    state = 0x15;
    return 0x15;
}

s32 SaveFileSystem::setMode19() {
    state = 0x19;
    return 0x19;
}

s32 SaveFileSystem::setMode14() {
    state = 0x14;
    return 0x14;
}

s32 SaveFileSystem::setMode13() {
    flag = 1;
    state = 0x13;
    return 0x13;
}

s32 SaveFileSystem::setMode12() {
    state = 0x12;
    return 0x12;
}

void SaveFileSystem::reset() {
    state = 0;
}
