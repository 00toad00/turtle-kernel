#include <stdint.h>
#include <libk/string.h>
#include <arch/x86_64/gdt.h>

gdt_t bsp_gdt;
tss_t bsp_tss;
gdtr_t bsp_gdt_descriptor = {
    .limit  = sizeof(bsp_gdt) - 1,
    .base   = (uint64_t)&bsp_gdt
};

uint8_t bsp_ist_stacks[7][4*1024];

void gdt_load(gdtr_t *gdtr, uint16_t cs, uint16_t ds) {
    asm volatile (
        "lgdt (%0)\n\t"
        "pushq %q1\n\t"
        "leaq 1f(%%rip), %%rax\n\t"
        "pushq %%rax\n\t"
        "lretq\n"
        "1:\n\t"
        "movw %w2, %%ds\n\t"
        "movw %w2, %%es\n\t"
        "movw %w2, %%ss\n\t"
        "movw %w2, %%fs\n\t"
        "movw %w2, %%gs\n\t"
        :
        : "r"(gdtr), "r"((uint64_t)cs), "r"(ds)
        : "rax", "memory"
    );
}

void gdt_init(gdt_t *gdt) {
    memset(gdt, 0, sizeof(gdt_t));
    gdt->kcode.access = 0x9A; gdt->kcode.flags_limit = 0xA0;
    gdt->kdata.access = 0x92; gdt->kdata.flags_limit = 0xC0;
    gdt->udata.access = 0xF2; gdt->udata.flags_limit = 0xC0;
    gdt->ucode.access = 0xFA; gdt->ucode.flags_limit = 0xA0;
}

void tss_load(uint16_t sel) {
    asm volatile ("ltr %w0" :: "r"(sel) : "memory");
}

void tss_init(gdt_t *gdt, tss_t *tss) {
    uint64_t base = (uint64_t)tss;
    memset(tss, 0, sizeof(tss_t));
    tss->iobp_offset = sizeof(tss_t);

    gdt->tss.limit_low   = sizeof(tss_t) - 1;
    gdt->tss.base_low    = base & 0xFFFF;
    gdt->tss.base_mid    = (base >> 16) & 0xFF;
    gdt->tss.access      = 0x89;
    gdt->tss.flags_limit = 0x00;
    gdt->tss.base_high   = (base >> 24) & 0xFF;
    gdt->tss.base_upper  = base >> 32;
    gdt->tss.reserved    = 0;
}

void tss_set_stack(tss_t *tss, int n, void *ist) {
    tss->ist[n] = (uint64_t)ist;
}
