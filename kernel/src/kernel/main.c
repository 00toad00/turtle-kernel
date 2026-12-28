#include <stdint.h>

#include <arch/x86_64/irqflags.h>
#include <boot/bootinfo.h>

void main(bootinfo *binfo) {
    irq_disable();
    while (1);
}
