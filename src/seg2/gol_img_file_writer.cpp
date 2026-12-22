#include "common.h"
#include "types/gol_img_file_writer.h"
#include "src/main/pak_note_name.h"

void GolImgFileWriter::open(const char* filename) {
    char msg[256];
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
        ext = getExtension();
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
    err = file.open(path, OPEN_WRITE | OPEN_CREATE, 0x1000);
    if (err != 0) {
        strcpy(msg, GolStream::errorMessage(err));
        strcat(msg, "\nFile: ");
        strcat(msg, path);
        __assert("", 0, 0, 0);
    }
}

PackedColor::PackedColor() {
    r = 0xFF;
    g = 0xFF;
    b = 0xFF;
    a = 0xFF;
}

void PackedColor::set(PackedColor c) {
    *this = c;
}

GolImgFileWriter::GolImgFileWriter() {
    path = NULL;
}

GolImgFileWriter::~GolImgFileWriter() {
    close();
}

void GolImgFileWriter::close() {
    if (path != NULL) {
        delete[] path;
        path = NULL;
    }
    if (file.isOpen()) {
        file.close();
    }
}
