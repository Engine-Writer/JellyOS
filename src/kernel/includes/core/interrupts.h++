#pragma once

#include <utilities/types.h++>

namespace Jelly::Interrupts
{
enum class InterruptID
{
    syscall, // 0x80 on i386, syscall instruction on x64
    illegal_instruction
};
} // namespace Jelly::Interrupts
