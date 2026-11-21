#ifndef LIBBAD_DEBUGGER_HPP
#define LIBBAD_DEBUGGER_HPP

#include <utility>
namespace bad::debugger
{

    namespace detail
    {
        [[noreturn]]
        inline void pseudo_break()
        {
            asm volatile ("hlt");
            std::unreachable();
        }
    }

    inline constexpr void assert(bool condition)
    {
        if (!condition)
            detail::pseudo_break();
    }
}

#endif //LIBBAD_DEBUGGER_HPP
