#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/* INCLUDE_ASM("src/foo", func_80001234) pulls in asm/<version>/nonmatchings/src/foo/func_80001234.s,
 * so one C/C++ file serves every version.
 * gp=64: hand-written asm uses 64-bit ld/sd, which gas would otherwise split under o32.
 * Both macros restore the section that was current before them: cc1n64/cc1pln64 do not know about
 * them, and only emit a section directive when their own idea of the current section changes. */

#if defined(VERSION_US)
#define VERSION_DIR "us"
#elif defined(VERSION_PAL)
#define VERSION_DIR "pal"
#else
#error "define one of VERSION_US, VERSION_PAL"
#endif

#if !defined(M2CTX) && !defined(PERMUTER)

#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__( \
        ".pushsection .text\n" \
        "    .set noat\n" \
        "    .set noreorder\n" \
        "    .set gp=64\n" \
        "    .include \"asm/" VERSION_DIR "/nonmatchings/" FOLDER "/" #NAME ".s\"\n" \
        "    .set gp=default\n" \
        "    .set reorder\n" \
        "    .set at\n" \
        ".popsection\n" \
    )

#define INCLUDE_RODATA(FOLDER, NAME) \
    __asm__( \
        ".pushsection .rodata\n" \
        "    .include \"asm/" VERSION_DIR "/nonmatchings/" FOLDER "/" #NAME ".s\"\n" \
        ".popsection\n" \
    )

/* RODATA_JUNK("0x00, 0x20, 0x21"): linker junk inside a TU's .rodata that starts mid-word (after
 * a string literal at the end of the TU's .rodata). A pad piece can't hold it, because pieces are
 * 4-aligned (`subalign: 4`), so the TU writes the ROM's bytes after the literal. */
#define RODATA_JUNK(BYTES) \
    __asm__( \
        ".pushsection .rodata\n" \
        "    .byte " BYTES "\n" \
        ".popsection\n" \
    )

__asm__(".include \"include/macro.inc\"\n");

#else

#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#define RODATA_JUNK(BYTES)

#endif

#endif
