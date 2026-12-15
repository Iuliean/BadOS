#ifndef MEM_VIRT_HPP
#define MEM_VIRT_HPP
#include <cstdint>

#include "mem/memory.hpp"
#include "utils.hpp"

namespace os::mem::virt
{
    void init();

    void* map_at(void* dest, phys_ptr phys_page, page_size size);
}

#endif //MEM_VIRT_HPP