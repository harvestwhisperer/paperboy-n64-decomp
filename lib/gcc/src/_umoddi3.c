/* libgcc2.c member _umoddi3: GCC builds each libgcc member from libgcc2.c with -DL_<member>. */
#define L_umoddi3
#ifdef MODERN_GCC
#define L_moddi3  /* a current GCC calls it for the signed % in libultra's lldiv */
#endif
#include "libgcc2.c"
