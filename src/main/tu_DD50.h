#ifndef SRC_MAIN_TU_DD50_H
#define SRC_MAIN_TU_DD50_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u16 D_8006ADE0[0x400];
extern u32 D_8006B5E0;
extern const char D_80000CE4[1];
f32 func_8000D150(u8* str);
void func_8000D270(char* dst, const char* src);
void func_8000D2C0(char* dst, const void* src);
void func_8000D2FC(char* dst, const void* src);
s32 func_8000D374(const char* a, const char* b);
char* func_8000D438(char* dst, const char* src);
void func_8000D454(char* dst, const void* src);
void func_8000D490(char* dst, const void* src);
s32 func_8000D508(const char* a, const char* b);
char* func_8000D5CC(char* dst, const char* a, const char* b);
void func_8000D620(char* dst, const char* src, u32 maxLen);
void func_8000D690(void);
#ifdef __cplusplus
}
#endif

#endif
