#include "mem/physical.hpp"
#include "console/console.hpp"
#include "libbad/string.hpp"
#include "limine.h"
#include "mem/allocators/freelist.hpp"
#include "mem/memory.hpp"
#include <utility>

__attribute__((used, section(".limine_requests")))
static volatile struct limine_memmap_request limine_map = {
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0,
    .response{}
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_hhdm_request  limine_hddm{
    .id = LIMINE_HHDM_REQUEST,
    .revision = 0,
    .response{}
};

static os::mem::allocators::freelist g_phys_list;
static std::size_t g_page_size;

static phys_ptr hddm_offset() noexcept { return limine_hddm.response->offset; }

constexpr void* to_virtual(phys_ptr addr) noexcept
{
    return reinterpret_cast<void*>(addr + hddm_offset());
}

constexpr phys_ptr to_physical(void* addr) noexcept
{
    return reinterpret_cast<phys_ptr>(addr) - hddm_offset();
}

namespace os::mem::phys
{
    void init(page_size size)
    {
        g_page_size = std::to_underlying(size);

        os::console::get_console().print("HDDM Offset: ");
        os::console::get_console().println(bad::to_string(limine_hddm.response->offset));

        for(std::size_t count = 0; count < limine_map.response->entry_count; ++count)
        {
            const auto& entry = limine_map.response->entries[count];
            //don't forget to reclaim bootloader stuff
            //https://github.com/Limine-Bootloader/limine-protocol/blob/trunk/PROTOCOL.md#memory-map-feature
            if (entry->type != LIMINE_MEMMAP_USABLE)
                continue;

            for (std::size_t page = 0; page < (entry->length / g_page_size); ++page)
            {
                g_phys_list.append_page(to_virtual(entry->base + (page * g_page_size)));
            }
        }
    }

    phys_ptr allocate_page()
    {
        return to_physical(g_phys_list.allocate_page());
    }

    void free_page(phys_ptr addr)
    {
        return g_phys_list.free_page(to_virtual(addr));
    }

    std::size_t size()
    {
        return g_phys_list.total_pages_count() * g_page_size;
    }

    std::size_t used_memory()
    {
        return g_phys_list.available_pages_count() * g_page_size;
    }

}