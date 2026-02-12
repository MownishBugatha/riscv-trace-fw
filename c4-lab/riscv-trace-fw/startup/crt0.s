/**
 * @file crt0.s
 * @brief RISC-V Startup for QEMU virt machine
 */

.section .text.init
.globl _start

_start:
    /* Setup stack pointer */
    la sp, _stack_top

    /* Clear .bss */
    la t0, _bss_start
    la t1, _bss_end

clear_bss:
    bge t0, t1, bss_done
    sw zero, 0(t0)
    addi t0, t0, 4
    j clear_bss

bss_done:
    /* Jump into main() */
    call main

halt:
    j halt
