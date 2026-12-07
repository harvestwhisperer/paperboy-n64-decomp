#ifndef UNK_801476D4_H
#define UNK_801476D4_H

#include "common.h"
#include "types/vector.h"
#include "types/gol_img_file_writer.h"

// A directional light (tu_10F9E0): a colour and a unit direction, (0, 0, -1) by default. The
// movie's light events (MovieLightEvent) and the world (tu_10B520) hold them.
class Unk_801476D4 {
  public:
    /* 0x0 */ PackedColor color;
    /* 0x4 */ Vec3f dir;

    void setDirection(Vec3f* v);
    Unk_801476D4();
};
SIZE_ASSERT(Unk_801476D4, 0x10);

#endif
