#pragma once

#include <boot/boot.h++>
#include <kstl/string_view.hpp>
#include <kstl/vector.hpp>

namespace Jelly::HAL
{

struct InitData
{
};

struct InitArgs
{
    Jelly::Boot::ZeroPage *zero_page; // gotta check boot method yk
};

/// @brief Initialize arch specific shit
/// @note Requires kSTL init and a valid registered allocator
InitData initialize(InitArgs args);
} // namespace Jelly::HAL
