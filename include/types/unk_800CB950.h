#ifndef UNK_800CB950_H
#define UNK_800CB950_H

#include "common.h"

class Unk_800B4700;
class Unk_80128FD8;

// A 12-byte message passed by value (paperboy-n64 `Pkt12`): the dispatcher in tu_93D30 hands
// it to every listener of `a` through Unk_800B4A50::vfunc20, then, with `a` and `b` swapped, to
// every listener of `b`; `c` is the message's key.
struct Unk_800CB950 {
    Unk_800B4700* a;
    Unk_800B4700* b;
    s32 c;

    // D_80128FD8's class derives from Unk_800B4700 (through tu_BFF50's class); until
    // Unk_80128FD8 says so, its pointers convert here.
    Unk_800CB950(Unk_80128FD8* aa, Unk_80128FD8* bb, s32 cc)
        : a((Unk_800B4700*)aa), b((Unk_800B4700*)bb), c(cc) {
    }
    Unk_800CB950(Unk_800B4700* aa, Unk_800B4700* bb, s32 cc) : a(aa), b(bb), c(cc) {
    }
};

#endif
