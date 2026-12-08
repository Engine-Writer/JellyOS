#pragma once

#include <bios/boot.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

namespace Jelly::Kernel::System
{
int initialize([[maybe_unused]] ZeroPage32 *args);
} // namespace Jelly::Kernel::System
