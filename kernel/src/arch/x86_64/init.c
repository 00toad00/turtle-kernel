#include <arch/x86_64/irqflags.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt.h>

void arch_init_early() {
    irq_disable();

    // GDT setup
    gdt_init(&bsp_gdt);
    tss_init(&bsp_gdt, &bsp_tss);
    for (int i = 0; i < 7; i++) {
        tss_set_stack(&bsp_tss, i, bsp_ist_stacks[i] + sizeof(bsp_ist_stacks[i]));
    }
    gdt_load(&bsp_gdt_descriptor, 0x08, 0x10);
    tss_load(0x28);
}
