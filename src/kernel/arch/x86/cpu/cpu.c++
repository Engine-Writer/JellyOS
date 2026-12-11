#include "arch/x86/cpu/cpu_asm.h++"
#include <arch/x86/cpu/cpu.h++>
#include <arch/x86/hal/hal.h++>
#include <core/hal.h++>
#include <core/memory.h++>
#include <utilities/types.h++>

Jelly::HAL::ProcessorInfo Jelly::Arch::x86::CPU::get_processor_info()
{
    auto ret = cpuid(1, 0);
    u32 ecx = ret.ecx;
    u32 edx = ret.edx;

    Jelly::HAL::ProcessorInfo pinfo;
    pinfo.capabilities.cap[0] = ecx;
    pinfo.capabilities.cap[1] = edx;

    return pinfo;
}

void Jelly::Arch::x86::CPU::raise_int(Jelly::HAL::InterruptID int_)
{
    switch (int_)
    {
    case Jelly::HAL::InterruptID::syscall:
        asm_int(0x80);
        break;
    case Jelly::HAL::InterruptID::illegal_instruction:
        asm_int(0x6);
        break;
    }
}
