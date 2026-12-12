#pragma once

#include <arch/x86/cpu/cpu.h++>
#include <arch/x86/cpu/cpu_asm.h++>
#include <core/hal.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::HAL
{
void initialize();

Jelly::Arch::x86::CPU::ProcessorInfo get_processor_info();
} // namespace Jelly::Arch::x86::HAL
