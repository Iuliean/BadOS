#ifndef LIBBAD_STRING_HPP
#define LIBBAD_STRING_HPP
#include "libbad/algorithm.hpp"
#include "libbad/cctype.hpp"
#include "libbad/error.hpp"
#include "libbad/fixed_string.hpp"
#include "libbad/math.hpp"
#include <stdckdint.h>
#include <type_traits>
namespace bad
{

    template<typename T>
        requires std::is_integral_v<T>
    constexpr result<T> string_to_numeric(string_view string) noexcept
    {
        if (string.empty())
            return make_unexpected_error(generic_errors::invalid_argument, "Cannot convert empty string");

        T value{0};
        const bool is_positive = string.front() == '-' ? false : true;

        for (const char c : string)
        {
            if (!is_digit(c))
                return make_unexpected_error(generic_errors::invalid_argument, "String is not a valid number sequence");

            if(!ckcd_mul(&value, value, 10))
                return make_unexpected_error(generic_errors::overflow_error, "Overflow in string conversion");

            if (!ckcd_add(&value, value, c - '0'))
                return make_unexpected_error(generic_errors::overflow_error, "Overflow in string conversion");

        }

        return is_positive ? value : -value;
    }

    template<typename T>
        requires std::is_integral_v<T>
    constexpr fixed_string<100> to_string(T value, std::uint32_t base = 10) noexcept
    {
        constexpr static char s_alphabet[]{
            '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
            'a', 'b', 'c', 'd', 'e', 'f'
        };
        fixed_string<100> result;
        const bool is_negative = value < 0;

        if constexpr (std::is_signed_v<T>)
            if (is_negative)
                auto _ = result.append(1, '-');

        if (value == 0)
        {
            result.append(1, '0');
            return result;
        }

        while (value != 0)
        {
            result.insert(result.begin() + (1 * is_negative), 1, s_alphabet[absolute((value % base))]);
            value /= base;
        }




        return result;
    }
}

#endif //LIBBAD_STRING_HPP