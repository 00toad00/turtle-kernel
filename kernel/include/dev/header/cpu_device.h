#pragma once

#include <dev/device.h>
#include <arch/common/arch_cpu.h>

#define MAX_CPUS

typedef struct {
    device      *dev;

    void        *thread;

    uint32_t    index;
    bool        online;
    bool        boot_cpu;

    arch_cpu    arch;
} cpu_device;