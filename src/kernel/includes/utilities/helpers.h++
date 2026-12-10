#pragma once

#include "utilities/types.h++"
#include "utilities/concepts.h++"

namespace Jelly::Helpers {
    template<typename UintT>
    requires Concepts::is_integral_v<UintT> 
    constexpr u8 highest_set_bit(UintT n) noexcept
    {
        constexpr u8 bits = sizeof(n) * 8;
        return (bits - 1) - __builtin_clz(n);
    }
    
    template<typename UintT>
    requires Concepts::is_integral_v<UintT> 
    constexpr u8 lowest_set_bit(UintT n) noexcept
    {
        return n & -n;
    }
}
