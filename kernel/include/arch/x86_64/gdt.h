#pragma once

#include <stdint.h>

typedef struct {
    uint16_t    limit_low;
    uint16_t    base_low;
    uint8_t     base_mid;
    uint8_t     access;
    uint8_t     flags_limit;
    uint8_t     base_high;
} __attribute__((packed)) gdt_entry_t;

typedef struct {
    uint16_t    limit_low;
    uint16_t    base_low;
    uint8_t     base_mid;
    uint8_t     access;
    uint8_t     flags_limit;
    uint8_t     base_high;
    uint32_t    base_upper;
    uint32_t    reserved;
} __attribute__((packed)) tss_entry_t;

typedef struct {
    uint32_t    reserved0;
    uint64_t    rsp[3];
    uint64_t    reserved1;
    uint64_t    ist[7];
    uint64_t    reserved2;
    uint16_t    reserved3;
    uint16_t    iobp_offset;
} __attribute__((packed)) tss_t;

typedef struct {
    gdt_entry_t null;
    gdt_entry_t kcode;
    gdt_entry_t kdata;
    gdt_entry_t udata;
    gdt_entry_t ucode;
    tss_entry_t tss;
} __attribute__((packed)) gdt_t;

typedef struct {
    uint16_t    limit;
    uint64_t    base;
} __attribute__((packed)) gdtr_t;

void gdt_load(gdtr_t *g, uint16_t cs, uint16_t ds);
void gdt_init(gdt_t *gdt);
void tss_load(uint16_t sel);
void tss_init(gdt_t *gdt, tss_t *tss);
void tss_set_stack(tss_t *tss, int n, void *ist);

extern gdt_t bsp_gdt;
extern gdtr_t bsp_gdt_descriptor;
extern tss_t bsp_tss;
extern uint8_t bsp_ist_stacks[7][4*1024];
