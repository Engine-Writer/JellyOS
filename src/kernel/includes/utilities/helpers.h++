#pragma once

#include "utilities/concepts.h++"
#include "utilities/types.h++"

namespace Jelly::Helpers
{
template <typename UintT>
    requires Concepts::is_integral_v<UintT>
constexpr u8 highest_set_bit(UintT n) noexcept
{
    constexpr u8 bits = sizeof(n) * 8;
    return (bits - 1) - __builtin_clz(n);
}

template <typename UintT>
    requires Concepts::is_integral_v<UintT>
constexpr u8 lowest_set_bit(UintT n) noexcept
{
    return __builtin_ctz(n); // just realised that this returns index so the old is wrong
}

static inline void bitlset(u8 *base, u64 idx)
{
    base[idx / 8] |= 1u << (idx % 8);
}

static inline void bitlclear(u8 *base, u64 idx)
{
    base[idx / 8] &= ~(1u << (idx % 8));
}

static inline bool bitlget(u8 *base, u64 idx)
{
    return base[idx / 8] & (1u << (idx % 8));
}

template <typename UintT>
    requires Concepts::is_integral_v<UintT>
constexpr UintT alignup(UintT base, UintT alignment)
{
    return (base + alignment - 1) & ~(alignment - 1);
}
} // namespace Jelly::Helpers
