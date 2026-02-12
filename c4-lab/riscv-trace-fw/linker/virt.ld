/**
 * @file virt.ld
 * @brief Linker Script for QEMU RISC-V virt machine
 */

OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
  FLASH (rx) : ORIGIN = 0x80000000, LENGTH = 2M
  RAM   (rw) : ORIGIN = 0x80200000, LENGTH = 2M
}

SECTIONS
{
  .text : {
    *(.text.init)
    *(.text*)
  } > FLASH

  .rodata : {
    *(.rodata*)
  } > FLASH

  .data : {
    _data_start = .;
    *(.data*)
    _data_end = .;
  } > RAM

  .bss : {
    _bss_start = .;
    *(.bss*)
    *(COMMON)
    _bss_end = .;
  } > RAM

  /* Dedicated Trace Buffer Region */
  .trace_buffer (NOLOAD) : ALIGN(16)
  {
    _trace_start = .;
    *(.trace_buffer)
    _trace_end = .;
  } > RAM

  /* Stack */
  .stack (NOLOAD) : ALIGN(16)
  {
    _stack_top = ORIGIN(RAM) + LENGTH(RAM);
  }
}
