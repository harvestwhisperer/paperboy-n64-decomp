#ifndef TYPES_UNK_H
#define TYPES_UNK_H

#include "common.h"

/* Classes whose subsystem is not known yet; each moves to its topic header once it is. */

/* A base class of twelve empty virtuals (slot order = declaration order). */
class Unk_800009F0 {
public:
    virtual void func_8000C6B8() asm("func_8000C6B8");
    virtual void func_8000C6B0() asm("func_8000C6B0");
    virtual void func_8000C6A8() asm("func_8000C6A8");
    virtual void func_8000C6A0() asm("func_8000C6A0");
    virtual void func_8000C698() asm("func_8000C698");
    virtual void func_8000C690() asm("func_8000C690");
    virtual void func_8000C688() asm("func_8000C688");
    virtual void func_8000C680() asm("func_8000C680");
    virtual void func_8000C678() asm("func_8000C678");
    virtual void func_8000C670() asm("func_8000C670");
    virtual void func_8000C668() asm("func_8000C668");
    virtual void func_8000C660() asm("func_8000C660");
};

#endif
