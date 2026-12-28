file(GLOB_RECURSE KERNEL_SOURCES CONFIGURE_DEPENDS src/*.c src/*.S)

add_executable(kernel ${KERNEL_SOURCES})
target_include_directories(kernel PRIVATE include)

target_compile_options(kernel PRIVATE
    -ffreestanding
    -fno-stack-protector
    -fno-pic -fno-pie
    -mcmodel=kernel          # code and data in the top 2 GiB
    -mno-red-zone            # interrupts would overwrite it
    -mgeneral-regs-only      # no SSE: Limine leaves it off
    -Wall -Wextra
    -O2 -g)

target_link_options(kernel PRIVATE
    -nostdlib -static
    -fuse-ld=lld
    -Wl,--gc-sections
    -Wl,--build-id=none
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME kernel.elf
    LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld)
