#pragma once

#include "cpu_asm.h++"
#include <arch/x86/hal/hal.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::CPU
{
using CPUIDReturn = CPUIDReturnX86;

static inline u64 get_property(u32 msr)
{
    return get_property_x86(msr);
}

static inline void set_property(u32 msr, u64 value)
{
    set_property_x86(msr, value);
}

static inline void initialize()
{
    init_x86();
}

static inline CPUIDReturn cpuid(u32 leaf, u64 subleaf)
{
    CPUIDReturn ret{};
    cpuid_x86(leaf, subleaf, &ret);
    return ret;
}

inline constexpr void asm_int(u8 n)
{
    switch (n)
    {
#include <autogen/interrupts.autogen>
    }
}

void raise_int(Jelly::HAL::InterruptID int_);

Jelly::HAL::ProcessorInfo get_processor_info();
} // namespace Jelly::Arch::x86::CPU
