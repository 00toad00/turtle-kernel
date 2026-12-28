#include <stdint.h>

#include <arch/irqflags.h>
#include <boot/bootinfo.h>

void main(bootinfo *binfo) {
    irq_disable();
    while (1);
}
