#include <arch/native/cpu.h++>
#include <arch/native/hal.h++>
#include <core/hal.h++>
#include <core/memory.h++>
#include <utilities/types.h++>

namespace Jelly::HAL
{
InitData initialize(InitArgs args)
{
    InitData out;

    Jelly::Arch::Native::HAL::initialize();
    Jelly::Memory::initialize(args.zero_page);

    return out;
}
} // namespace Jelly::HAL
