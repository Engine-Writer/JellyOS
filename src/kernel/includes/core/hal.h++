#pragma once

#include <boot/boot.h++>
#include <kstl/string_view.hpp>
#include <kstl/vector.hpp>

namespace Jelly::HAL
{
struct [[gnu::packed]] ProcessorInfo
{
    struct
    {
        u64 cap[8];
    } capabilities;
    u32 cpus;
};

struct InitData
{
    ProcessorInfo processor_info;
};

struct InitArgs
{
    Jelly::Boot::ZeroPage *zero_page; // gotta check boot method yk
};

enum class InterruptID
{
    syscall, // 0x80 on i386, syscall instruction on x64
    illegal_instruction
};

/// @brief Initialize arch specific shit
/// @note Requires kSTL init and a valid registered allocator
InitData initialize(InitArgs args);
} // namespace Jelly::HAL

// this should be arch generic btw TODO: FIX
