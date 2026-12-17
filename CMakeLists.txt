cmake_minimum_required(VERSION 3.20)
project(rv32i_emulator LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# src/io.c is left out until the debugger is ported to the new fault_t API.
add_executable(rv32
    src/main.c
    src/execute.c
    src/inst.c
    src/mem.c
    src/elf_loader.c
)

target_include_directories(rv32 PRIVATE include)

# elf_loader.c uses POSIX open/fstat/mmap, which strict C11 hides.
target_compile_definitions(rv32 PRIVATE _POSIX_C_SOURCE=200809L)

target_compile_options(rv32 PRIVATE
    -Wall -Wextra -Wpedantic
    -Wswitch-enum -Wconversion -Wsign-conversion
)
