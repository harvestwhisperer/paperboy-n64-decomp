#include "common.h"
#include "types/gol_stream.h"
#include "src/seg2/directory_stack.h"

DirectoryStack* gDirectoryStack = NULL;

DirectoryStack::DirectoryStack() {
    gDirectoryStack = this;
    path[0] = '\0';
}

DirectoryStack::~DirectoryStack() {
    gDirectoryStack = NULL;
}

void DirectoryStack::set(const char* s) {
    strcpy(path, s);
    apply();
}

void DirectoryStack::clear() {
    path[0] = '\0';
    apply();
}

void DirectoryStack::apply() {
    GolStream::setCurrentDir(path);
}

// Appends `\name` to the path.
void DirectoryStack::push(const char* name) {
    strcat(path, "\\");
    strcat(path, name);
    apply();
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x4E, 0x45");
#else
RODATA_JUNK("0x72, 0x6F");
#endif

// Drops the last `\name` of the path.
void DirectoryStack::pop() {
    char* p = path + strlen(path);
    while (*p != '\\') {
        p--;
    }
    *p = '\0';
    apply();
}
