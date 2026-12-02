#include "common.h"
#include "types/unk_800BCEE0.h"
#include "src/main/tu_7FE0.h"

void Unk_800BCEE0::vfunc3(const char* filename) {
    char msg[0x100];
    s32 dot = -1;
    s32 len;
    const char* ext;
    s32 err;

    for (len = 0; filename[len] != '\0'; len++) {
        if (filename[len] == '.') {
            dot = len;
        }
    }
    if (dot < 0) {
        ext = vfunc5();
        len += strlen(ext);
        path = new char[len + 1];
        if (path == NULL) {
            __assert("", 0, 0, 0);
        }
        strcpy(path, filename);
        strcat(path, ext);
    } else {
        path = new char[len + 1];
        if (path == NULL) {
            __assert("", 0, 0, 0);
        }
        strcpy(path, filename);
    }
    err = file.open(path, 5, 0x1000);
    if (err != 0) {
        strcpy(msg, GolStream::errorMessage(err));
        strcat(msg, "\nFile: ");
        strcat(msg, path);
        __assert("", 0, 0, 0);
    }
}

void Unk_800BCEE0::vfunc4() {
    if (path != NULL) {
        delete[] path;
        path = NULL;
    }
    if (file.isOpen()) {
        file.close();
    }
}

Unk_800BCEE0::~Unk_800BCEE0() {
    vfunc4();
}

Unk_800BCEE0::Unk_800BCEE0() {
    path = NULL;
}

void Unk_801215CC::func_801215B0(Unk_801215CC c) {
    *this = c;
}

Unk_801215CC::Unk_801215CC() {
    r = 0xFF;
    g = 0xFF;
    b = 0xFF;
    a = 0xFF;
}
