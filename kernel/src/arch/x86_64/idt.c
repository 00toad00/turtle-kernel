#include <arch/x86_64/idt.h>

idt_entry_t idt[256];
idtr_t idt_descriptor = {
    .base = (uint64_t)idt,
    .limit = sizeof(idt) - 1
};

void idt_load(idtr_t *idtr) {
    asm volatile("lidt (%0)" :: "r"(idtr) : "memory");
}

void idt_set_gate(int vec, void *handler, uint8_t attr, uint8_t ist) {
    if (vec > 255) { return; }
    uint64_t addr = (uint64_t)handler;

    idt[vec].offset_low = addr & 0xFFFF;
    idt[vec].selector   = 0x08;
    idt[vec].ist        = ist;
    idt[vec].attr       = attr;
    idt[vec].offset_mid = (addr >> 16) & 0xFFFF;
    idt[vec].offset_high = addr >> 32;
}
