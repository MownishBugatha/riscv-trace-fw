cmake_minimum_required(VERSION 3.20)

project(RISCV_TRACE C ASM)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker/virt.ld)

add_compile_options(
    -march=rv32imac
    -mabi=ilp32
    -O2
    -ffreestanding
    -nostdlib
)

add_link_options(
    -march=rv32imac
    -mabi=ilp32
    -T${LINKER_SCRIPT}

    -nostdlib
    -nostartfiles

    -Wl,-Map=firmware.map
)


include_directories(include)

add_executable(firmware.elf
    startup/crt0.s
    src/main.c
    src/trace.c
    src/trace_buffer.c
    src/uart_logger.c
    src/rtos_lite.c
)
add_custom_target(run
    COMMAND qemu-system-riscv32
        -machine virt
        -bios none
        -nographic
        -kernel firmware.elf
        -serial file:uart.log
    COMMAND python3 ../scripts/trace_analyzer.py
    DEPENDS firmware.elf
)