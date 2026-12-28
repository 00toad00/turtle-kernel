cmake_minimum_required(VERSION 3.20)
project(turtle-kernel C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)                 # gnu11: inline asm, __attribute__
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)      # compile_commands.json for clangd

add_subdirectory(kernel)

# ================================================================
#  Bootable ISO with Limine (BIOS + UEFI)
#    cmake -B build -DLIMINE_DIR=/path/to/limine-binary
# ================================================================
set(LIMINE_DIR "" CACHE PATH "Limine binary release (the -binary branch)")
set(LIMINE_CONF ${CMAKE_SOURCE_DIR}/limine.conf)

if(LIMINE_DIR)
    find_program(XORRISO xorriso REQUIRED)
    set(ISO_ROOT ${CMAKE_BINARY_DIR}/iso_root)
    set(ISO      ${CMAKE_BINARY_DIR}/turtle.iso)

    # the `limine` host tool, built from the binary release's limine.c
    add_custom_command(
        OUTPUT  ${CMAKE_BINARY_DIR}/limine-tool
        COMMAND cc -O2 -std=c99 ${LIMINE_DIR}/limine.c -o ${CMAKE_BINARY_DIR}/limine-tool
        DEPENDS ${LIMINE_DIR}/limine.c
        COMMENT "Building limine host tool")

    add_custom_command(
        OUTPUT  ${ISO}
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${ISO_ROOT}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${ISO_ROOT}/boot/limine ${ISO_ROOT}/EFI/BOOT
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:kernel> ${ISO_ROOT}/boot/kernel.elf
        COMMAND ${CMAKE_COMMAND} -E copy ${LIMINE_CONF}
                ${LIMINE_DIR}/limine-bios.sys ${LIMINE_DIR}/limine-bios-cd.bin
                ${LIMINE_DIR}/limine-uefi-cd.bin ${ISO_ROOT}/boot/limine/
        COMMAND ${CMAKE_COMMAND} -E copy ${LIMINE_DIR}/BOOTX64.EFI ${ISO_ROOT}/EFI/BOOT/
        COMMAND ${XORRISO} -as mkisofs -R -r -J
                -b boot/limine/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table
                -hfsplus -apm-block-size 2048
                --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part --efi-boot-image
                --protective-msdos-label
                ${ISO_ROOT} -o ${ISO} -quiet
        COMMAND ${CMAKE_BINARY_DIR}/limine-tool bios-install ${ISO} --quiet
        DEPENDS kernel ${LIMINE_CONF} ${CMAKE_BINARY_DIR}/limine-tool
        VERBATIM
        COMMENT "Building turtle.iso")
    add_custom_target(iso ALL DEPENDS ${ISO})

    set(OVMF_CODE /usr/share/OVMF/OVMF_CODE.fd CACHE FILEPATH "OVMF firmware for run-efi")
    add_custom_target(run
        COMMAND qemu-system-x86_64 -cdrom ${ISO} -serial stdio -m 512M
        DEPENDS iso USES_TERMINAL)
    add_custom_target(run-efi
        COMMAND qemu-system-x86_64 -cdrom ${ISO} -serial stdio -m 512M
                -drive if=pflash,format=raw,readonly=on,file=${OVMF_CODE}
        DEPENDS iso USES_TERMINAL)
endif()
