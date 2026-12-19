#ifndef SRC_MAIN_SRB_READER_H
#define SRC_MAIN_SRB_READER_H

#include "common.h"

class SfxBank;

#ifdef __cplusplus
extern "C" {
#endif
void SfxBank_ReadSrb(const char* name, SfxBank* bank);
#ifdef __cplusplus
}
#endif

#endif
