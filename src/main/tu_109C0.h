#ifndef TU_109C0_H
#define TU_109C0_H

#include "common.h"
#include "PR/os.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef void (*InitFunc)(void);
void func_8000FDC0(void);
void __pure_virtual(void);
void boot(void);
void func_8000FEEC(void* arg);
void func_8000FF88(void* arg);
void func_80010000(void);
void func_8001005C(void);
extern s32 D_8006D5F0;
/* The linker-built static-constructor and -destructor lists (link/main_ctors, link/main_dtors),
 * one 0x10-byte slot per object; addr_80005FD0 is the end of the destructor list. */
extern InitFunc D_80005F40[];
extern InitFunc D_80005F90[];
extern InitFunc addr_80005FD0[];
#ifdef __cplusplus
}
#endif

#endif
