#pragma once

#include <stdint.h>

#define BOOTINFO_MAX_MMAP 256

typedef enum {
    MEM_RESERVED = 0,
    MEM_USABLE,
    MEM_BOOT_RECLAIMABLE,
    MEM_FW_RECLAIMABLE,
    MEM_KERNEL,
    MEM_FRAMEBUFFER
} mem_type;

typedef struct {
    uint64_t base;
    uint64_t length;
    mem_type type;
} bootinfo_mmap_entry;

typedef struct {
    uint64_t phys;
    uint64_t virt;
} bootinfo_base;

typedef struct {
    uint64_t lfb;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint64_t bpp;
} bootinfo_video;

typedef struct {
    bootinfo_base       base;
    bootinfo_video      video;
    uint64_t            hhdm_off;

    uint64_t            mmap_count;
    bootinfo_mmap_entry mmap[BOOTINFO_MAX_MMAP];

    uint64_t            rsdp_addr;
    uint64_t            dtb_addr;
} bootinfo;
