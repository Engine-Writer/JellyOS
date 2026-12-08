#pragma once

#include <kstl/utility.hpp>

namespace Jelly::Concepts {
    // Checks whether T is an integral type. Provides the member constant value which is equal to true, if T is the type bool, char, char8_t(since C++20), char16_t, char32_t, wchar_t, short, int, long, long long, or any implementation-defined extended integer types, including any signed, unsigned, and cv-qualified variants. Otherwise, value is equal to false.
    
    namespace detail {
        template<typename... Ts>
        struct is_in_list;

        template<>
        struct is_in_list<> {};

        template<typename T, typename... Ts>
        struct is_in_list<T, Ts...> {
            static constexpr bool value = (kstd::is_same_v<T, Ts> || ...);
        };
    }

    template<typename T>
    struct is_integral {
        static constexpr bool value = detail::is_in_list<
            kstd::remove_cvref_t<T>,
            bool,
            char8_t,
            char16_t,
            char32_t,
            wchar_t,
            signed char,
            signed short,
            signed int,
            signed long,
            signed long long,
            unsigned char,
            unsigned short,
            unsigned int,
            unsigned long,
            unsigned long long
        >::value;
    };

    template<typename T>
    inline constexpr bool is_integral_v = is_integral<T>::value;
}
