#ifndef TYPES_UNK_800BCEE0_H
#define TYPES_UNK_800BCEE0_H

#include "common.h"
#include "types/gol_img_file.h"

// A GolImgFile that opens its file for writing (GolStream mode 5): vfunc3 adds the extension
// vfunc5 gives when the name has none and keeps the path (unk5B0); vfunc4 frees it and closes
// the file. vfunc5 (the extension, made pure again) and the new vfunc10 are pure: a base of
// image writers.
class GolImgFileWriter : public GolImgFile {
  public:
    /* 0x5B0 */ char* path;

    GolImgFileWriter();
    ~GolImgFileWriter();
    void open(const char* filename);
    void close();
    const char* getExtension() = 0;
    virtual void writeImage() = 0;
};
SIZE_ASSERT(GolImgFileWriter, 0x5B4);

// A colour with a constructor (opaque white) and a by-value setter; seg3 constructs them in
// object arrays (readAmbients) and sets them from packed RGBA words (build).
class PackedColor {
  public:
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;

    PackedColor();
    void set(PackedColor c);
};
SIZE_ASSERT(PackedColor, 0x4);

#endif
