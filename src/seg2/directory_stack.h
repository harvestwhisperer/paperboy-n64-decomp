#ifndef SRC_SEG2_DIRECTORY_STACK_H
#define SRC_SEG2_DIRECTORY_STACK_H

#include "common.h"
#include "types/game.h"

// The working directory (DirectoryStack's constructor sets it, its destructor clears it).
extern DirectoryStack* gDirectoryStack;

#endif
