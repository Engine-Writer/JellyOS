#pragma once

#include "utilities/types.h++"
#include <kstl/vector.hpp>

namespace Jelly::Kernel::HAL {
    struct MemoryMap {
        struct Entry {
            uintptr_t start;
            uintptr_t end;
            u8 usage;
        };

        kstd::vector<Entry> entries;
    };

    struct ProcessorInfo {
        u32 cpus;
    };

    struct InitData {
        MemoryMap memory_map;
        ProcessorInfo processor_info;
    };
    
    // Currently nothing
    struct InitArgs {};

    enum class InterruptID {
        syscall, // 0x80 on i386, syscall instruction on x64
        illegal_instruction
    };

    InitData initialize(InitArgs args);
    void raise_int(InterruptID int_);
}
