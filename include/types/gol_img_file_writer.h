#ifndef GOL_IMG_FILE_WRITER_H
#define GOL_IMG_FILE_WRITER_H

#include "common.h"
#include "types/gol_img_file.h"
#include "types/surface/color.h"

// A GolImgFile that opens its file for writing (GolStream mode 5): open adds the extension
// getExtension gives when the name has none and keeps the path; close frees it and closes
// the file. getExtension (the extension, made pure again) and the new writeImage are pure: a base of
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

#endif
