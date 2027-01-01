#include <stdint.h>
#include <mm/pmm.h>
#include <sync/spinlock.h>

static uint64_t *bitmap;
static uint64_t total_pages;
static uint64_t next_hint;
static spinlock lock;

void pmm_init(bootinfo *b) {

}
