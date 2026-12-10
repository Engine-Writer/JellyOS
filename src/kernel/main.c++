#include <bios/boot.h++>
#include <core/system.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

extern "C" int32_t kmain([[maybe_unused]] ZeroPage32 *args)
{
    using namespace Jelly::Kernel::System;
    return initialize(args);
}
