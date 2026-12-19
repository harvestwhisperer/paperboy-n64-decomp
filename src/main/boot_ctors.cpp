#include "common.h"
#include "src/main/boot_ctors.h"

// Runs the linker-built list of static constructors.
void Boot_RunConstructors(void) {
    InitFunc* p = D_80005F40;
    InitFunc* end = D_80005F90;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}

// Runs the linker-built list of static destructors.
void Boot_RunDestructors(void) {
    InitFunc* p = D_80005F90;
    InitFunc* end = addr_80005FD0;

    for (; p < end; p += 4) {
        if (*p != NULL) {
            (*p)();
        }
    }
}
