set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv)

set(TOOLCHAIN_PREFIX riscv64-unknown-elf)

set(CMAKE_C_COMPILER   ${TOOLCHAIN_PREFIX}-gcc)
set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PREFIX}-gcc)

# Force RV32 everywhere
set(CMAKE_C_FLAGS "-march=rv32imac -mabi=ilp32")
set(CMAKE_ASM_FLAGS "-march=rv32imac -mabi=ilp32")
set(CMAKE_EXE_LINKER_FLAGS "-march=rv32imac -mabi=ilp32")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
