#pragma once

#include "utilities/types.h++"
#include "utilities/concepts.h++"

namespace Jelly::Helpers {
    template<typename UintT>
    requires Concepts::is_integral_v<UintT> 
    constexpr uint8_t highest_set_bit(UintT n) noexcept
    {
        constexpr uint8_t bits = sizeof(n) * 8;
        return (bits - 1) - __builtin_clz(n);
    }
    
    template<typename UintT>
    requires Concepts::is_integral_v<UintT> 
    constexpr uint8_t lowest_set_bit(UintT n) noexcept
    {
        return n & -n;
    }
}
