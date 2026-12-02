#ifndef UNK_800BC6D0_OWNER_H
#define UNK_800BC6D0_OWNER_H

#include "common.h"
#include "types/gol_world_entity.h"

class Unk_800023D0;

// What the effect owner's unk5C leads to: its texture table at 0x8 (Unk_800BC880::vfunc6).
struct Unk_800BC6D0_OwnerRes {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Unk_800023D0* textures;
};

// The object an effect belongs to (Unk_800BC6D0::owner): the world entity whose method
// func_800FAEB0 (tu_C2F00) makes its effects. Only the members the effects use are known.
class Unk_800BC6D0_Owner : public GolWorldEntity {
  public:
    /* 0x34 */ u8 pad34[0x28];
    /* 0x5C */ Unk_800BC6D0_OwnerRes** unk5C;

    virtual void vfunc20() = 0;
    virtual void vfunc21() = 0;
    virtual void vfunc22() = 0;
    virtual void vfunc23() = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() = 0;
    virtual void vfunc26() = 0;
    virtual void vfunc27() = 0;
    virtual void vfunc28() = 0;
    virtual void vfunc29() = 0;
    virtual void vfunc30(Vec3f* a, Vec3f* b) = 0;
    virtual void vfunc31() = 0;
    virtual void vfunc32() = 0;
    virtual void vfunc33(Vec3f* a, Vec3f* b) = 0;
};

#endif
