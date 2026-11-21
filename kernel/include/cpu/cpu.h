#ifndef CPU_H
#define CPU_H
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

    extern "C" {
        int is_pml5_supported();
        void load_gdt_from(void* gdt);
        cpuid_result cpu_info(std::uint32_t eax, std::uint32_t ecx);
    }

    inline std::uint8_t phys_address_width()
    {
        const cpuid_result result = cpu_info(0x80000008, 0);
        const std::uint8_t phys_size = result.eax &0x000000ff;
        const std::uint8_t guest_phys_size = result.eax & 0x00ff0000;
        return phys_size - guest_phys_size;
    }
}

#endif //CPU_H