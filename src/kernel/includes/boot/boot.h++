#pragma once

#include <utilities/helpers.h++>
#include <utilities/types.h++>

namespace Jelly::Boot
{
namespace BIOS
{
struct MemoryMap
{
    enum class MemoryType : u32
    {
        Available = 1,
        Reserved = 2,
        ACPI_Freeable = 3,
        ACPI_NVS = 4,
    };
    struct Entry
    {
        u64 base;
        u64 size;
        MemoryType mem_type;
        u32 reserved0_u32;
    };

    static_assert(sizeof(Entry) == 24);

    u64 n_entries;
    Entry entries[];
};
} // namespace BIOS

struct [[gnu::packed]] ZeroPage32
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr;
    u32 uefi_system_table_ptr_high;

    const char *boot_command_line_string;
    u32 boot_command_line_string_high;

    const void *boot_code_ptr;
    u32 boot_code_ptr_high; // better pray that this shit be 0

    /// @brief Boot Flags, like Boot Method (UEFI, LegacyCSM)
    u32 boot_flags;

    union [[gnu::packed]] ZeroPageData {
        struct [[gnu::packed]] BIOSData
        {
            u8 drive;
        } bios_data;
    };
};

struct [[gnu::packed]] ZeroPage64
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr;
    const char *boot_command_line_str;
    const void *boot_code_ptr;

    u32 boot_flags; // did we boot off of UEFI and shi
    union [[gnu::packed]] ZeroPageData {
        struct [[gnu::packed]] BIOSData
        {
            u8 drive;
        } bios_data;
    };
};

#if defined(__i386__)
using ZeroPage = ZeroPage32;
#elif defined(__x86_64__)
using ZeroPage = ZeroPage64;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Boot

extern volatile Jelly::Boot::BIOS::MemoryMap mmap_ent;
