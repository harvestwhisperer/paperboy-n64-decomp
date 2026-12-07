#ifndef SRC_MAIN_LZSS_H
#define SRC_MAIN_LZSS_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 lzss_decompress(u8* src, u8* dest);

#ifdef __cplusplus
}
#endif

#endif
