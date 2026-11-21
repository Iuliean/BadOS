#include "limine.h"
#include <cstdint>
#include "mem/allocators/freelist.hpp"

__attribute__((used, section(".limine_requests")))
static volatile struct limine_memmap_request limine_map = {
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0,
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_hhdm_request  limine_hddm{
    .id = LIMINE_HHDM_REQUEST,
    .revision = 0,
};

namespace os::mem::phys
{
    void init()
    {
        allocators::freelist free;

        std::size_t sum = 0;
        for(std::size_t count = 0; count < limine_map.response->entry_count; ++count)
        {
            const auto& entry = limine_map.response->entries[count];
            if (entry->type == LIMINE_MEMMAP_USABLE || entry->type == LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE)
            {
                sum += entry->length;
            }
        }

    }
}