#ifndef UTILS_HPP
#define UTILS_HPP
#include "console/console.hpp"
#include "libbad/fixed_string.hpp"
#include "libbad/memory.hpp"
#include <source_location>


#define PACKED __attribute__((packed))

namespace utils
{
    void panic(std::source_location location = std::source_location::current());

}

#endif //UTILS_HPP
