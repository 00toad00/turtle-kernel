#include <boot/limine/limine.h>
#include <boot/bootinfo.h>

#include <libk/string.h>

extern volatile struct limine_hhdm_request limine_hhdm_req;
extern volatile struct limine_rsdp_request limine_rsdp_req;
extern volatile struct limine_framebuffer_request limine_fb_req;
extern volatile struct limine_memmap_request limine_mmap_req;
extern volatile struct limine_executable_address_request limine_kernel_base_req;

extern void main(bootinfo *binfo);

static bootinfo bi;

void limine_entry(void) {
    memset(&bi, 0, sizeof(bootinfo));

    if (!limine_hhdm_req.response) { while (1); }

    if (limine_kernel_base_req.response) {
        bi.base.phys = limine_kernel_base_req.response->physical_base;
        bi.base.virt = limine_kernel_base_req.response->virtual_base;
    }

    if (limine_rsdp_req.response) {
        bi.rsdp_addr = (uint64_t)(uintptr_t)limine_rsdp_req.response->address - limine_hhdm_req.response->offset;
    }

    if (limine_fb_req.response) {
        bi.video.lfb    = (uint64_t)(uintptr_t)limine_fb_req.response->framebuffers[0]->address;
        bi.video.width  = limine_fb_req.response->framebuffers[0]->width;
        bi.video.height = limine_fb_req.response->framebuffers[0]->height;
        bi.video.pitch  = limine_fb_req.response->framebuffers[0]->pitch;
        bi.video.bpp    = limine_fb_req.response->framebuffers[0]->bpp;
    }

    main(&bi);
}