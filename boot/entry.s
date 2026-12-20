# Entry stub at 0x80000400 (IPL3 jumps here): set $sp, clear main's .bss, call the boot function.
# The SN toolchain's usual stub; the second
# clear loop runs over an empty range.

.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

glabel entrypoint
    lui        $sp, %hi(gBootStack + 0x2000)
    addiu      $sp, $sp, %lo(gBootStack + 0x2000)
    lui        $t0, %hi(main_BSS_START)
    addiu      $t0, $t0, %lo(main_BSS_START)
    lui        $t1, %hi(main_BSS_END)
    addiu      $t1, $t1, %lo(main_BSS_END)
    beq        $t0, $t1, .Ldone1
    nop
.Lclear1:
    addiu      $t0, $t0, 0x4
    sltu       $at, $t0, $t1
    bnez       $at, .Lclear1
    sw         $zero, -0x4($t0)
.Ldone1:
    lui        $t0, %hi(main_BSS_START)
    addiu      $t0, $t0, %lo(main_BSS_START)
    lui        $t1, %hi(main_BSS_START)
    addiu      $t1, $t1, %lo(main_BSS_START)
    beq        $t0, $t1, .Ldone2
    nop
.Lclear2:
    addiu      $t0, $t0, 0x4
    sltu       $at, $t0, $t1
    bnez       $at, .Lclear2
    sw         $zero, -0x4($t0)
.Ldone2:
    jal        boot
    nop
endlabel entrypoint
