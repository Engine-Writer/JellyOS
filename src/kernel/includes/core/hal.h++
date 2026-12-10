#pragma once

#include "utilities/types.h++"
#include <kstl/vector.hpp>
#include <kstl/string_view.hpp>

namespace Jelly::HAL {
    struct MemoryMap {
        struct Entry {
            uintptr_t start;
            uintptr_t end;
            uint8_t usage; // 0 = free, > 1 = implementation defined (subtract one for the actual value)
        };

        kstd::vector<Entry> entries;
    };

    struct [[gnu::packed]] ProcessorInfo {
        struct {
            uint64_t cap[8];
        } capabilities;
        uint32_t cpus;
    };

    struct InitData {
        MemoryMap memory_map;
        ProcessorInfo processor_info;
    };
    
    // Currently nothing
    struct InitArgs {};

    enum class InterruptID {
        syscall, // 0x80 on int386_t, syscall instruction on x64
        illegal_instruction
    };

    /// @brief Initialize arch specific shit
    /// @note Requires kSTL init and a valid registered allocator
    InitData initialize(InitArgs args);

    /// @brief Raises an interrupt
    void raise_int(InterruptID int_);
}

#ifdef __i386__
#define HAL_Arch_x86
#else
#error "Unsupported architecture"
#endif
