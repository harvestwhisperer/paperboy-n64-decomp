#ifndef MACROS_H
#define MACROS_H

/* Compile-time size/offset checks usable by GCC 2.8.1 (no _Static_assert). */
#define ATLAS_CAT_(a, b) a##b
#define ATLAS_CAT(a, b) ATLAS_CAT_(a, b)
#define STATIC_ASSERT(cond, tag) typedef char ATLAS_CAT(static_assert_, tag)[(cond) ? 1 : -1]
#define SIZE_ASSERT(type, size) STATIC_ASSERT(sizeof(type) == (size), size_##type)
#define OFFSET_ASSERT(type, field, off) \
    STATIC_ASSERT((unsigned long)&((type *)0)->field == (off), off_##type##_##field)

#define ARRAY_COUNT(arr) (sizeof(arr) / sizeof((arr)[0]))
#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* A check the release build compiles out: no code, but its loop keeps GCC 2.8.1 from carrying a
   pointer's register across it. */
#define DEBUG_ASSERT(cond) do { } while (0)

/* x rounded up to a multiple of n (a power of two). */
#define ALIGN_UP(x, n) (((u32)(x) + ((n) - 1)) & ~((n) - 1))

/* An asm label for a C++ function: its name as mangled by the SN compiler and by a modern one. */
#ifdef MODERN_GCC
#define CXX_LABEL(sn, itanium) asm(itanium)
#else
#define CXX_LABEL(sn, itanium) asm(sn)
#endif

/* Aligns a variable that hardware reads or writes. The SN build already places these well
   enough, and its assembler step has no use for the attribute. */
#ifdef MODERN_GCC
#define ALIGNED(n) __attribute__((aligned(n)))
#else
#define ALIGNED(n)
#endif

/* osGetTime ticks (the CPU counter) in a millisecond. */
#define TICKS_PER_MSEC (OS_CPU_COUNTER / 1000)

/* Cartridge address of a ROM offset (PI domain 1 through KSEG1), e.g. CART(<segment>_ROM_START). */
#define CART(rom) ((u32)(rom) + 0xB0000000)

#endif
