#ifndef TU_109C0_H
#define TU_109C0_H

#include "common.h"
#include "PR/os.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef void (*InitFunc)(void);
void Boot_ParseArgs(void);
void __pure_virtual(void);
void boot(void);
void idle(void* arg);
void mainproc(void* arg);
void Boot_RunDestructors(void);
void Boot_RunConstructors(void);
extern s32 gHeapSize;
/* The linker-built static-constructor and -destructor lists (link/main_ctors, link/main_dtors),
 * one 0x10-byte slot per object; addr_80005FD0 is the end of the destructor list. */
extern InitFunc D_80005F40[];
extern InitFunc D_80005F90[];
extern InitFunc addr_80005FD0[];
#ifdef __cplusplus
}
#endif

#endif
