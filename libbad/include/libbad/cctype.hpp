#ifndef LIBBAD_CCTYPE_HPP
#define LIBBAD_CCTYPE_HPP

namespace bad
{
    constexpr bool is_digit(char c) noexcept
    {
        return c >= '0' && c<= '9' ? true : false;
    }
}

#endif //LIBBAD_CCTYPE_HPP