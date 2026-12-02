#include "common.h"
#include "types/scene/unk_80003140.h"

inline s32 Unk_800BD420::func_80125170() {
    return frame;
}

inline s32 Unk_800BD420::func_8012514C() {
    if (++frame == -1) {
        frame = 0;
    }
    return frame;
}

inline s32 Unk_800BD420::func_80125140() {
    return count != 0;
}

inline GolTransform* Unk_800BD420::func_80125124(const char* name) {
    return (GolTransform*)findByName(name);
}

inline s32 Unk_800BD420::func_80125118() {
    return count;
}

inline s32 Unk_800BD420::func_8012510C() {
    return unk14;
}

inline void Unk_800BD420::func_80125104(s32 v) {
    unk14 = v;
}

#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_7FE0.h"

void Unk_800BD420::vfunc5(const char* path, s32 binary) {
    GolFileParser* file;
    s32 token;

    if (count != 0) {
        vfunc3();
    }
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".sdb");
    } else {
        file = new Unk_80001910();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    while ((token = file->nextToken()) != 0) {
        if (token != 0x27) {
            file->parseError(0);
        }
        func_80124B08(file);
    }
    file->close();
    delete file;
}

void Unk_800BD420::vfunc6(Unk_800BD420* src) {
    u32 i;
    char name[8];
    char parentName[8];

    if (count != 0) {
        vfunc3();
    }
    count = src->count;
    GolNameTable::vfunc2(count);
    vfunc4();
    for (i = 0; i < count; i++) {
        GolTransform* from = src->vfunc7(i);
        GolTransform* to;
        src->findByValue(from, name);
        to = vfunc7(i);
        addName(name, to);
        if (from->parent != NULL) {
            src->findByValue(from->parent, parentName);
            ((GolTransform*)findByName(parentName))->addChild(to);
        }
        to->vfunc19(from);
    }
}

void Unk_800BD420::func_80124B08(GolFileParser* file) {
    Vec3f pos;
    f32 quat[4];
    char name[8];
    u32 i;

    count = file->beginArray();
    GolNameTable::vfunc2(count);
    vfunc4();
    for (i = 0; i < count; i++) {
        GolTransform* node = vfunc7(i);
        file->expectToken(0x27);
        file->nextToken();
        strncpy(name, (char*)file->stringValue, 8);
        addName(name, node);
        file->expectToken(5);
        for (;;) {
            u32 token = file->nextToken();
            if (token == 6) {
                break;
            }
            switch (token) {
                case 0x28: {
                    pos.x = file->readFloat();
                    pos.y = file->readFloat();
                    pos.z = file->readFloat();
                    node->vfunc18(&pos.x);
                    break;
                }
                case 0x29: {
                    quat[0] = file->readFloat();
                    quat[1] = file->readFloat();
                    quat[2] = file->readFloat();
                    quat[3] = file->readFloat();
                    node->vfunc12(quat);
                    break;
                }
                case 0x2A: {
                    GolTransform* parent;
                    file->nextToken();
                    strncpy(name, (char*)file->stringValue, 8);
                    parent = (GolTransform*)findByName(name);
                    if (parent == NULL) {
                        file->parseError(0xE);
                    }
                    parent->addChild(node);
                    break;
                }
            }
        }
    }
    file->expectToken(6);
}

void Unk_800BD420::func_80124D58() {
    u32 i;
    Vec3f a;
    Vec3f b;
    Vec3f pos;
    GolTransform* node;

    for (i = 0; i < count; i++) {
        node = vfunc7(i);
        node->vfunc17(&pos.x);
        pos.y = -pos.y;
        node->vfunc18(&pos.x);
        node->vfunc9(&a.x, &b.x);
        a.y = -a.y;
        b.y = -b.y;
        node->vfunc11(&a.x, &b.x);
    }
}

void Unk_800BD420::vfunc12() {
}

void Unk_800BD420::vfunc11(s32 index, f32* out) {
}

void Unk_800BD420::vfunc10(Mat4f* root) {
}

void Unk_800BD420::vfunc9(f32* root) {
}

s32 Unk_800BD420::vfunc8(GolTransform* node) {
    return 0;
}

void Unk_800BD420::func_80124E90(s32 index, Vec3f* src, Vec3f* out) {
    GolTransformBase* node;

    *out = *src;
    for (node = vfunc7(index); node != NULL; node = node->parent) {
        Vec3f v = *out;
        node->vfunc4(&v.x, &out->x);
    }
}

void Unk_800BD420::func_80124F2C(s32 index, Vec3f* src, Vec3f* out) {
    GolTransformBase* node;

    *out = *src;
    for (node = vfunc7(index); node != NULL; node = node->parent) {
        Vec3f v = *out;
        node->vfunc2(&v.x, &out->x);
    }
}

void Unk_800BD420::vfunc3() {
    GolNameTable::vfunc3();
    count = 0;
    frame = 0;
}

void Unk_800BD420::vfunc2(u32 size) {
    if (count != 0) {
        vfunc3();
    }
    count = size;
    GolNameTable::vfunc2(size);
    vfunc4();
}

Unk_800BD420::~Unk_800BD420() {
    vfunc3();
}

Unk_800BD420::Unk_800BD420() {
    count = 0;
    unk14 = 0;
    frame = 0;
}
