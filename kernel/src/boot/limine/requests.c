#include <boot/limine/limine.h>

extern void limine_entry(void);

__attribute__((used, section(".limine_requests")))
volatile uint64_t base_revision[3] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_start")))
volatile uint64_t req_start[4] = LIMINE_REQUESTS_START_MARKER;



__attribute__((used, section(".limine_requests")))
volatile struct limine_hhdm_request limine_hhdm_req = { .id = LIMINE_HHDM_REQUEST_ID };

__attribute__((used, section(".limine_requests")))
volatile struct limine_rsdp_request limine_rsdp_req = { .id = LIMINE_RSDP_REQUEST_ID };

__attribute__((used, section(".limine_requests")))
volatile struct limine_framebuffer_request limine_fb_req = { .id = LIMINE_FRAMEBUFFER_REQUEST_ID };

__attribute__((used, section(".limine_requests")))
volatile struct limine_memmap_request limine_mmap_req = { .id = LIMINE_MEMMAP_REQUEST_ID };

__attribute__((used, section(".limine_requests")))
volatile struct limine_executable_address_request limine_kernel_base_req = { .id = LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID };

__attribute__((used, section(".limine_requests")))
static volatile struct limine_entry_point_request entry_point = { 
    .id = LIMINE_ENTRY_POINT_REQUEST_ID,
    .entry = limine_entry
};



__attribute__((used, section(".limine_requests_end")))
volatile uint64_t req_end[2] = LIMINE_REQUESTS_END_MARKER;