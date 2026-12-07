#include "common.h"
#include "types/gol_stream.h"
#include "src/seg2/directory_stack.h"

DirectoryStack* gDirectoryStack = NULL;

// Drops the last `\name` of the path.
void DirectoryStack::pop() {
    char* p = path + strlen(path);
    while (*p != '\\') {
        p--;
    }
    *p = '\0';
    GolStream::setCurrentDir(path);
}

// Appends `\name` to the path.
void DirectoryStack::push(const char* name) {
    strcat(path, "\\");
    strcat(path, name);
    GolStream::setCurrentDir(path);
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x4E, 0x45");
#else
RODATA_JUNK("0x72, 0x6F");
#endif

void DirectoryStack::apply() {
    GolStream::setCurrentDir(path);
}

void DirectoryStack::clear() {
    path[0] = '\0';
    apply();
}

void DirectoryStack::set(const char* s) {
    strcpy(path, s);
    apply();
}

DirectoryStack::~DirectoryStack() {
    gDirectoryStack = NULL;
}

DirectoryStack::DirectoryStack() {
    gDirectoryStack = this;
    path[0] = '\0';
}
