#include "common.h"
#include "types/scene/n64_skeleton.h"

inline s32 GolSkeletonBase::getFrame() {
    return frame;
}

inline s32 GolSkeletonBase::nextFrame() {
    if (++frame == -1) {
        frame = 0;
    }
    return frame;
}

inline s32 GolSkeletonBase::isLoaded() {
    return count != 0;
}

inline GolTransform* GolSkeletonBase::findTransform(const char* name) {
    return (GolTransform*)findByName(name);
}

inline s32 GolSkeletonBase::getCount() {
    return count;
}

inline s32 GolSkeletonBase::func_8012510C() {
    return unk14;
}

inline void GolSkeletonBase::func_80125104(s32 v) {
    unk14 = v;
}

#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/sdb.h"

void GolSkeletonBase::load(const char* path, s32 binary) {
    GolFileParser* file;
    s32 token;

    if (count != 0) {
        clear();
    }
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".sdb");
    } else {
        file = new GolTrackTextParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    while ((token = file->nextToken()) != 0) {
        if (token != SDB_Bone) {
            file->parseError(0);
        }
        readBlock(file);
    }
    file->close();
    delete file;
}

void GolSkeletonBase::copyFrom(GolSkeletonBase* src) {
    u32 i;
    char name[8];
    char parentName[8];

    if (count != 0) {
        clear();
    }
    count = src->count;
    GolNameTable::init(count);
    allocTransforms();
    for (i = 0; i < count; i++) {
        GolTransform* from = src->getTransform(i);
        GolTransform* to;
        src->findByValue(from, name);
        to = getTransform(i);
        addName(name, to);
        if (from->parent != NULL) {
            src->findByValue(from->parent, parentName);
            ((GolTransform*)findByName(parentName))->addChild(to);
        }
        to->copyFrom(from);
    }
}

void GolSkeletonBase::readBlock(GolFileParser* file) {
    Vec3f pos;
    f32 quat[4];
    char name[8];
    u32 i;

    count = file->beginArray();
    GolNameTable::init(count);
    allocTransforms();
    for (i = 0; i < count; i++) {
        GolTransform* node = getTransform(i);
        file->expectToken(SDB_Bone);
        file->nextToken();
        strncpy(name, (char*)file->stringValue, 8);
        addName(name, node);
        file->expectToken(TOKEN_OPEN_BRACE);
        for (;;) {
            u32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case SDB_Position: {
                    pos.x = file->readFloat();
                    pos.y = file->readFloat();
                    pos.z = file->readFloat();
                    node->setPosition(&pos.x);
                    break;
                }
                case SDB_Rotation: {
                    quat[0] = file->readFloat();
                    quat[1] = file->readFloat();
                    quat[2] = file->readFloat();
                    quat[3] = file->readFloat();
                    node->setRotation(quat);
                    break;
                }
                case SDB_Parent: {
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
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void GolSkeletonBase::mirrorY() {
    u32 i;
    Vec3f a;
    Vec3f b;
    Vec3f pos;
    GolTransform* node;

    for (i = 0; i < count; i++) {
        node = getTransform(i);
        node->getPosition(&pos.x);
        pos.y = -pos.y;
        node->setPosition(&pos.x);
        node->getRightForward(&a.x, &b.x);
        a.y = -a.y;
        b.y = -b.y;
        node->setRightForward(&a.x, &b.x);
    }
}

void GolSkeletonBase::vfunc12() {
}

void GolSkeletonBase::getNodeMatrix(s32 index, f32* out) {
}

void GolSkeletonBase::pose(Mat4f* root) {
}

void GolSkeletonBase::poseAffine(f32* root) {
}

s32 GolSkeletonBase::indexOf(GolTransform* node) {
    return 0;
}

void GolSkeletonBase::directionToRoot(s32 index, Vec3f* src, Vec3f* out) {
    GolTransformBase* node;

    *out = *src;
    for (node = getTransform(index); node != NULL; node = node->parent) {
        Vec3f v = *out;
        node->transformVector(&v.x, &out->x);
    }
}

void GolSkeletonBase::pointToRoot(s32 index, Vec3f* src, Vec3f* out) {
    GolTransformBase* node;

    *out = *src;
    for (node = getTransform(index); node != NULL; node = node->parent) {
        Vec3f v = *out;
        node->transformPoint(&v.x, &out->x);
    }
}

void GolSkeletonBase::clear() {
    GolNameTable::clear();
    count = 0;
    frame = 0;
}

void GolSkeletonBase::init(u32 size) {
    if (count != 0) {
        clear();
    }
    count = size;
    GolNameTable::init(size);
    allocTransforms();
}

GolSkeletonBase::~GolSkeletonBase() {
    clear();
}

GolSkeletonBase::GolSkeletonBase() {
    count = 0;
    unk14 = 0;
    frame = 0;
}
