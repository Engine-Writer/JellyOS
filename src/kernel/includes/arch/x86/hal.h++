#pragma once

#include <core/hal.h++>

using namespace Jelly::Kernel;

namespace Jelly::Kernel::Arch::x86 {
    struct MemoryMap {
        enum class MemoryType : u32 {
            Available = 1,
            Reserved = 2,
            ACPI_Freeable = 3,
            ACPI_NVS = 4,
        };
        struct Entry {
            u64 base;
            u64 size;
            MemoryType mem_type;
            u32 reserved0_u32;
        };

        static_assert(sizeof(Entry) == 24);

        u64 n_entries;
        Entry entries[];
    };
}

extern "C" void x86_init(HAL::InitData);
// This can be implemented directly in C++ tho
extern "C" Arch::x86::MemoryMap* x86_get_memory_map();
extern "C" HAL::ProcessorInfo x86_get_processor_info();
