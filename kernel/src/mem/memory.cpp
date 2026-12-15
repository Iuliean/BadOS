#include "mem/memory.hpp"

#include "limine.h"

__attribute__((used, section(".limine_requests")))
volatile struct limine_memmap_request limine_map{
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0,
    .response{}
};

__attribute__((used, section(".limine_requests")))
volatile struct limine_hhdm_request  limine_hddm{
    .id = LIMINE_HHDM_REQUEST,
    .revision = 0,
    .response{}
};

namespace os::mem
{
    std::size_t bootloader_hddm_offset()
    {
        return limine_hddm.response->offset;
    }

    void* ptr_to_hddm(phys_ptr addr)
    {
        return reinterpret_cast<void*>(addr + bootloader_hddm_offset());
    }

    phys_ptr hddm_to_physical(void* addr)
    {
        return reinterpret_cast<phys_ptr>(addr) - bootloader_hddm_offset();
    }

}
