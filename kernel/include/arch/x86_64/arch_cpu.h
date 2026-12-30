#pragma once

#include <arch/x86_64/gdt.h>

typedef struct {
    uint64_t    kernel_rsp;
    uint64_t    user_rsp;

    uint32_t    apic_id;
    uint32_t    acpi_uid;

    gdt_t       gdt;
    tss_t       tss;

    void        *ist_stack[3];
} arch_cpu;