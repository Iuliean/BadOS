#include "mem/virt.hpp"
#include <cstdint>

class PACKED alignas(4096) pml4
{
public:
    static void init();
private:
    pml4() noexcept;
    ~pml4() = default;

    struct entry
    {
        std::uint8_t present : 1; //must be 1 if it references a PDP table
        std::uint8_t rw : 1; //if 0 no writes allowed in the 512GB region
        std::uint8_t us : 1; // if 0 no user mode access
        std::uint8_t pwt : 1; // 
        std::uint8_t pcd : 1;
        std::uint8_t accessed : 1;
        std::uint8_t ignored : 1;
        std::uint8_t reserved : 1; // must be o by default
        std::uint8_t ignored2 : 3;
        std::uint8_t halt_restart : 1; // valid only with HALT paging otherwise ignored
        std::uint8_t r;
    };
};

namespace os::mem::virt
{

}