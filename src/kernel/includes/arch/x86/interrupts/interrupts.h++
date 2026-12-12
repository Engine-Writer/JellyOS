#pragma once

#include <core/interrupts.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::Interrupts
{

inline constexpr void asm_int(u8 n)
{
    switch (n)
    {
#include <autogen/interrupts.autogen>
    }
}

void raise_int(Jelly::Interrupts::InterruptID int_);
} // namespace Jelly::Arch::x86::Interrupts
