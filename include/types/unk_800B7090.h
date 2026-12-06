#ifndef UNK_800B7090_H
#define UNK_800B7090_H

#include "common.h"
#include "types/unk_80005020.h"

// The Controller Pak save file tu_AC440 opens: an Unk_80005020 that adds nothing. Its
// constructor, destructor (func_800E69BC) and vtable (D_800B7090) are local copies in tu_AC440.
class Unk_800B7090 : public Unk_80005020 {};

#endif
