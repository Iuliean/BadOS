#ifndef LIBBAD_MATH_HPP
#define LIBBAD_MATH_HPP

#include <type_traits>
namespace bad
{
    template<typename T>
        requires std::is_arithmetic_v<T>
    constexpr T absolute(T value)
    {
        return value < 0 ? -value : value;
    }
}


#endif //LIBBAD_MATH_HPP