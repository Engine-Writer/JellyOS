#pragma once

#include "kstl/string_view.hpp"
#include <bios/boot.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

namespace Jelly::Kernel::System
{
int initialize([[maybe_unused]] ZeroPage32 *args);
[[noreturn]] void panic(const char *);
} // namespace Jelly::Kernel::System
