#pragma once

#include <stdint.h>

#define IDTEA_INT   0x8E
#define IDTEA_TRAP  0x8F
#define IDTEA_DPL3  0xEE

typedef struct {
    uint16_t    offset_low;
    uint16_t    selector;
    uint8_t     ist;
    uint8_t     attr;
    uint16_t    offset_mid;
    uint32_t    offset_high;
    uint32_t    reserved;
} __attribute__((packed)) idt_entry_t;

typedef struct {
    uint16_t    limit;
    uint64_t    base;
} __attribute__((packed)) idtr_t;

void idt_load(idtr_t *idtr);
void idt_set_gate(int vec, void *handler, uint8_t attr, uint8_t ist);

extern idt_entry_t idt[256];
extern idtr_t idt_descriptor;
