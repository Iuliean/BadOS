#ifndef MEM_PHYSICAL_HPP
#define MEM_PHYSICAL_HPP

#include "mem/memory.hpp"

namespace os::mem::phys
{
    void init(page_size size);

    phys_ptr allocate_page();
    void free_page(phys_ptr addr);

    std::size_t size();
    std::size_t used_memory();

}

#endif //MEM_PHYSICAL_HPP