#ifndef SRC_MAIN_GOL_STRING_H
#define SRC_MAIN_GOL_STRING_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

void WStr_ToAscii(u16* a, u8* b);
void WStr_FromAscii(u8* src, u16* dst);
void WStr_FromInt(s32 n, u16* dst);
s32 WStr_Equals(u16* a0, u16* a1);
s32 WStr_Length(u16* s);

#ifdef __cplusplus
}
#endif

#endif
