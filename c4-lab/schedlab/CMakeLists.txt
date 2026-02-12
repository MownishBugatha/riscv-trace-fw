cmake_minimum_required(VERSION 3.15)
project(SchedulerLab C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

file(GLOB KERNEL_SRC kernel/*.c)
file(GLOB TRACE_SRC trace/*.c)
file(GLOB PLUGIN_SRC plugins/*.c)
file(GLOB WORKLOAD_SRC workloads/*.c)

add_executable(schedlab.elf
    main.c
    ${KERNEL_SRC}
    ${TRACE_SRC}
    ${PLUGIN_SRC}
    ${WORKLOAD_SRC}
)
