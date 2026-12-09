#pragma once

#include <core/hal.h++>

namespace Jelly {
    namespace Arch::x86 {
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

        inline constexpr void asm_int(u8 n) {
            switch (n) {
#include <autogen/interrupts.autogen>
            }
        }

        MemoryMap* get_memory_map();
        HAL::ProcessorInfo get_processor_info();
    }

    extern "C" void x86_init(HAL::InitArgs);
}
