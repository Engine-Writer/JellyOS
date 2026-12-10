#pragma once

#include <core/hal.h++>

namespace Jelly {
    namespace Arch::x86 {
        struct MemoryMap {
            enum class MemoryType : uint32_t {
                Available = 1,
                Reserved = 2,
                ACPI_Freeable = 3,
                ACPI_NVS = 4,
            };
            struct Entry {
                uint64_t base;
                uint64_t size;
                MemoryType mem_type;
                uint32_t reserved0_u32;
            };

            static_assert(sizeof(Entry) == 24);

            uint64_t n_entries;
            Entry entries[];
        };

        inline constexpr void asm_int(uint8_t n) {
            switch (n) {
#include <autogen/interrupts.autogen>
            }
        }

        MemoryMap* get_memory_map();
        HAL::ProcessorInfo get_processor_info();
    }

    extern "C" void x86_init(HAL::InitArgs);
}
