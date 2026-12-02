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

extern unsigned char D_80064360[];

#ifdef __cplusplus
}
#endif

#endif
