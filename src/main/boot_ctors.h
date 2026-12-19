#ifndef SRC_MAIN_BOOT_CTORS_H
#define SRC_MAIN_BOOT_CTORS_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef void (*InitFunc)(void);
void Boot_RunDestructors(void);
void Boot_RunConstructors(void);
/* The linker-built static-constructor and -destructor lists (link/main_ctors, link/main_dtors),
 * one 0x10-byte slot per object; addr_80005FD0 is the end of the destructor list. */
extern InitFunc D_80005F40[];
extern InitFunc D_80005F90[];
extern InitFunc addr_80005FD0[];
#ifdef __cplusplus
}
#endif

#endif
