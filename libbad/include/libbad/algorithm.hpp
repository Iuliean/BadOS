#ifndef LIBBAD_ALGORITHM_HPP
#define LIBBAD_ALGORITHM_HPP

#include <iterator>
#include <utility>
namespace bad
{
    template<typename T>
    constexpr const T& min (const T& lhs, const T& rhs)
    {
        return lhs < rhs ? lhs : rhs;
    }

    template<typename T, typename ComparatorT>
    constexpr const T& min(const T& lhs, const T& rhs, ComparatorT comp)
    {
        return comp(lhs, rhs) ? lhs : rhs;
    }

    template<typename T>
    constexpr const T& max (const T& lhs, const T& rhs)
    {
        return lhs > rhs ? lhs : rhs;
    }

    template<typename T, typename ComparatorT>
    constexpr const T& max(const T& lhs, const T& rhs, ComparatorT comp)
    {
        return comp(lhs, rhs) ? lhs : rhs;
    }

    template<std::input_iterator It>
    constexpr void reverse(It first, It last)
    {
        while (first < last)
        {
            std::swap(*(first++), *(--last));
        }
    }
}

#endif  //LIBBAD_ALGORITHM_HPP
