#include <boot/boot.h++>
#include <core/system.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

extern "C" int kmain([[maybe_unused]] Jelly::Boot::ZeroPage *args)
{
    using namespace Jelly::Kernel::System;
    return initialize(args);
}
