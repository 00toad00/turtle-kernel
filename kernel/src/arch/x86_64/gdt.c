#include <arch/x86_64/gdt.h>

void gdt_load(gdtr_t *gdtr, uint16_t cs, uint16_t ds) {
    asm volatile (
        "lgdt (%0)\n\t"
        "pushq %q1\n\t"
        "leaq 1f(%%rip), %%rax\n\t"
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