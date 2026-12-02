#ifndef LIBC_H
#define LIBC_H

/* Prototypes of the C runtime: the N64 SDK's GCC headers declare every function of libc.c (and
 * libultra's memcpy, strlen and strchr); ctype's two are declared here. */

#ifdef __cplusplus
extern "C" {
#endif

#include "compiler/gcc/memory.h"
#include "compiler/gcc/string.h"
#include "compiler/gcc/stdlib.h"

int tolower(int c);
int toupper(int c);

/* qsort's helpers: selection sort of the elements lo..hi, and a bytewise swap of two elements. */
void shortsort(void* lo, void* hi, long width, int (*comp)(const void*, const void*));
void swap(void* a, void* b, long width);
/* Empty. */
void func_80006A4C(void);

/* Character classes (see libc.c). */
extern u8 D_80064360[256];
/* rand's state. */
extern long D_80064460;
/* strtok's position in the string it is splitting. */
extern char* D_80078EE0;

#ifdef __cplusplus
}
#endif

#endif
