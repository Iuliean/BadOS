#ifndef CPU_H
#define CPU_H
#include "libbad/fixed_string.hpp"
#include <cstdint>

namespace os::cpu
{

    struct cpuid_result
    {
        std::uint32_t eax;
        std::uint32_t ebx;
        std::uint32_t ecx;
        std::uint32_t edx;
    };

    struct info
    {
        std::uint32_t max_leaf;
        bad::fixed_string<13> vendor_id;
    };

    extern "C" {
        int is_pml5_supported();
        void load_gdt_from(void* gdt);
        cpuid_result cpu_id(std::uint32_t eax, std::uint32_t ecx);
        std::uint64_t get_cr3_value();
        bool is_ept_enabled();
    }

    info cpu_info();
    std::uint8_t phys_address_width();
    bool is_lass_supported();
    
}

#endif //CPU_H