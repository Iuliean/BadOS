#ifndef LIBBAD_DEBUGGER_HPP
#define LIBBAD_DEBUGGER_HPP

#include <source_location>
#include <utility>

extern void assert_handler(std::source_location location);

namespace bad::debugger
{


    namespace detail
    {
        [[noreturn]]
        inline void pseudo_break(std::source_location location)
        {
            assert_handler(location);
            asm volatile ("hlt");
            std::unreachable();
        }
    }

    inline constexpr void assert(bool condition, std::source_location location = std::source_location::current())
    {
        if (!condition)
            detail::pseudo_break(location);
    }
}

#endif //LIBBAD_DEBUGGER_HPP
