#ifndef SRC_MAIN_NAME_UTILS_H
#define SRC_MAIN_NAME_UTILS_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
// Random numbers, read in a ring by gRandIndex.
#define RAND_TABLE_SIZE 1024
extern u16 gRandTable[RAND_TABLE_SIZE];
extern u32 gRandIndex;
extern const char gEmptyName[1];
f32 Str_ParseFixed(u8* str);
void Name8_Copy(char* dst, const char* src);
void Name8_ToString(char* dst, const void* src);
void Name8_ToBaseName(char* dst, const void* src);
s32 Name8_ICompare(const char* a, const char* b);
char* Name12_Copy(char* dst, const char* src);
void Name12_ToString(char* dst, const void* src);
void Name12_ToBaseName(char* dst, const void* src);
s32 Name12_ICompare(const char* a, const char* b);
char* Name8_MakeFileName(char* dst, const char* a, const char* b);
void Str_AppendBounded(char* dst, const char* src, u32 maxLen);
void Rand_Seed(void);
#ifdef __cplusplus
}
#endif

#endif
