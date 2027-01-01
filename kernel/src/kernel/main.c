#include <stdint.h>

#include <arch/common/irqflags.h>
#include <arch/common/init.h>
#include <boot/bootinfo.h>

void main(bootinfo *binfo) {
    irq_disable();
    arch_init_early();

    while (1);
}
