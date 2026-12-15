#ifndef MEM_MEMORY_HPP
#define MEM_MEMORY_HPP
#include <cstdint>

using phys_ptr = std::size_t;

namespace os::mem
{
    enum class page_size : std::size_t
    {
        _4k = 4096,
        _2m = 2'097'152,
        _4m = _2m * 2,
        _1g = 1073741824
    };

    std::size_t bootloader_hddm_offset();

    void*    ptr_to_hddm(phys_ptr addr);
    phys_ptr hddm_to_physical(void* addr);
}

#endif //MEM_MEMORY_HPP