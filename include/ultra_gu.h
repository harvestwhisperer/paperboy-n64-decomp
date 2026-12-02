#ifndef ULTRA_GU_H
#define ULTRA_GU_H

/* libultra's PR/gu.h (sqrtf, sinf, cosf, the gu matrix functions) with C linkage for C++. */

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

#include "PR/gu.h"

/* The strong names of sinf and cosf (gu/sinf.c, gu/cosf.c), which the game calls. */
float __sinf(float angle);
float __cosf(float angle);

#ifdef _LANGUAGE_C_PLUS_PLUS
}
#endif

#endif
