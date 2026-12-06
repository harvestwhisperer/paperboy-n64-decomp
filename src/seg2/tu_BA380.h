#ifndef SRC_SEG2_TU_BA380_H
#define SRC_SEG2_TU_BA380_H

#include "common.h"

struct Unk_800CEAC0;
struct Unk_800F252C;
class Unk_800B8730;
class Unk_800B8BC8;
struct Unk_800F3CE8;

#ifdef __cplusplus
extern "C" {
#endif
Unk_800F252C* func_800F252C(void*, Unk_800CEAC0*);
void func_800F3C08(Unk_800B8730* mgr, Unk_800F3CE8* odb);
void func_800F31FC(void* mgr, Unk_800B8BC8* obj);
Unk_800F3CE8* func_800F3CE8(Unk_800B8730* mgr, const char* name);
extern const char D_800B86C0[];
extern const char D_800B871C[];
void* func_800F46A8();
#ifdef __cplusplus
}
#endif

#endif
