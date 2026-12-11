#pragma once

#include <arch/x86/cpu/cpu.h++>
#include <arch/x86/cpu/cpu_asm.h++>
#include <arch/x86/hal/hal.h++>
#include <core/hal.h++>
#include <utilities/types.h++>

// currently empty
void Jelly::Arch::x86::HAL::initialize()
{
    Jelly::Arch::x86::CPU::initialize();
}
