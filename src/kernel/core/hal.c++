#include <arch/native/cpu.h++>
#include <arch/native/hal.h++>
#include <core/hal.h++>
#include <core/memory.h++>
#include <utilities/types.h++>

namespace Jelly::HAL
{
InitData initialize(InitArgs args)
{
    InitData ret;

    Jelly::Arch::Native::HAL::initialize();
    ProcessorInfo pinfo = Jelly::Arch::Native::CPU::get_processor_info();
    Jelly::Memory::initialize(args.zero_page);

    ret.processor_info = pinfo;
    return ret;
}
} // namespace Jelly::HAL
