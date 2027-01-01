#pragma once

#include <stdbool.h>
#include <dev/device.h>
#include <arch/common/arch_cpu.h>

typedef struct {
    device      *dev;

    void        *thread;

    uint32_t    index;
    bool        online;
    bool        boot_cpu;

    arch_cpu    arch;
} cpu_device;
