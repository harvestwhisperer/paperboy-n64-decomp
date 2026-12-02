#include "common.h"
#include "types/gol_stream.h"
#include "types/unk_800B1938.h"
#include "types/unk_800BFF2C.h"
#include "src/seg2/tu_881A0.h"

// Ends the state: the session's vfunc17 (destroy its subsystems), then deletes it.
void Unk_800BFF2C::func_800BFDC0() {
    GolStream::setCurrentDir(NULL);
    session->vfunc17();
    session->func_80008260();
    delete session;
    sub = NULL;
}

void Unk_800BFF2C::func_800BFE30() {
    session->vfunc18();
}

// Starts the state: makes the session and lets it create its subsystems.
void Unk_800BFF2C::func_800BFE5C(GameSubContext* s) {
    session = new Unk_800B1938;
    sub = s;
    GolStream::setCurrentDir("GameData");
    session->func_8000826C();
    session->vfunc16("paperboy.udb", 1);
}

#ifdef NON_MATCHING
Unk_800BFF2C::~Unk_800BFF2C() {  // differs: waits for its name (_._12Unk_800BFF2C)
    D_801258C0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_881A0", func_800BFF00);
#endif

Unk_800BFF2C::Unk_800BFF2C() {
    sub = NULL;
    child = NULL;
    D_801258C0 = this;
}

RODATA_JUNK("0x00, 0x00, 0x00");
