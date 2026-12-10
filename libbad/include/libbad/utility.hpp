#ifndef LIBBAD_UTILITY_HPP
#define LIBBAD_UTILITY_HPP

#include "string_view.hpp"
#include <type_traits>
namespace bad
{
    // template<typename T>
    //     requires std::is_enum_v<T>
    // constexpr bad::string_view enum_as_string(T value)
    // {
    //     template for(auto info : std::meta::define_static_array(std::meta::enumerators_of(^^T)))
    //     {
    //         if ([: info :] == value)
    //             return identifier_of(info);
    //     }

    //     return "unkown enum value";
    // }
}

#endif //LIBBAD_UTILITY_HPP