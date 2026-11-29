#include "cpu/cpu.h"
#include "utils.hpp"

namespace os::cpu
{
    info cpu_info()
    {
        const cpuid_result result = cpu_id(0, 0);
        bad::fixed_string<13> vendor;

        if (!vendor.append(bad::string_view{ reinterpret_cast<const char*>(&result.ebx), 4}))
            ::utils::panic();

        if (!vendor.append(bad::string_view{ reinterpret_cast<const char*>(&result.edx), 4}))
            ::utils::panic();

        if (!vendor.append(bad::string_view{ reinterpret_cast<const char*>(&result.ecx), 4}))
            ::utils::panic();

        return { .max_leaf = result.eax, .vendor_id = vendor };
    }

    std::uint8_t phys_address_width()
    {
        const cpuid_result result = cpu_id(0x80000008, 0);
        const std::uint8_t phys_size = result.eax &0x000000ff;
        const std::uint8_t guest_phys_size = result.eax & 0x00ff0000;
        return phys_size - guest_phys_size;
    }

    bool is_lass_supported()
    {
        const cpuid_result result = cpu_id(7, 1);
        return result.eax & (1 << 6);
    }
}