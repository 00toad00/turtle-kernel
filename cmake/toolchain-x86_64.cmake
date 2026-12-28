# Freestanding x86_64 kernel, built with clang + ld.lld
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

set(CMAKE_C_COMPILER   clang)
set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET   x86_64-elf)
set(CMAKE_ASM_COMPILER_TARGET x86_64-elf)

# CMake test-compiles a program; a freestanding compiler can't link one
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
