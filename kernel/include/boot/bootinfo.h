#pragma once

#include <stdint.h>

typedef struct {
    uint64_t phys;
    uint64_t virt;
} bootinfo_base;

typedef struct {
    uint64_t    lfb;
    uint64_t    width;
    uint64_t    height;
    uint64_t    pitch;
    uint64_t    bpp;
} bootinfo_video;

typedef struct {
    bootinfo_base   base;
    bootinfo_video  video;

    uint64_t        rsdp_addr;
} bootinfo;