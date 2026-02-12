#!/bin/bash

ROOT="riscv-trace-fw"

echo "Creating RISC-V Trace Firmware project structure..."

# Create directories
mkdir -p $ROOT/include
mkdir -p $ROOT/src
mkdir -p $ROOT/linker
mkdir -p $ROOT/startup
mkdir -p $ROOT/scripts
mkdir -p $ROOT/apps

# Create top-level file
touch $ROOT/CMakeLists.txt

# Include headers
touch $ROOT/include/trace.h
touch $ROOT/include/trace_buffer.h
touch $ROOT/include/trace_packet.h
touch $ROOT/include/uart_logger.h
touch $ROOT/include/rtos_lite.h

# Source files
touch $ROOT/src/main.c
touch $ROOT/src/trace.c
touch $ROOT/src/trace_buffer.c
touch $ROOT/src/uart_logger.c
touch $ROOT/src/rtos_lite.c

# Linker
touch $ROOT/linker/virt.ld

# Startup
touch $ROOT/startup/crt0.s

# Scripts
touch $ROOT/scripts/trace_analyzer.py

# Apps
touch $ROOT/apps/demo_app.c

echo "RISC-V Trace Firmware project structure created successfully!"
