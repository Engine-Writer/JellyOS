#pragma once

#include "kstl/string_view.hpp"
#include <boot/boot.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

namespace Jelly::Kernel::System
{
int initialize([[maybe_unused]] Jelly::Boot::ZeroPage *args);
[[noreturn]] void panic(const char *);
} // namespace Jelly::Kernel::System
