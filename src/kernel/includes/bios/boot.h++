#pragma once

#include <utilities/helpers.h++>
#include <utilities/types.h++>

enum class MemoryType : u32
{
    FREE_USE = 1,
    RESERVED = 2,
    ACPI_FREEABLE = 3,
    ACPI_NVS = 4
};

struct [[gnu::packed]] BIOSE820MemoryMapEntry
{
    u64 base_addr;
    u64 size;
    MemoryType memtype;
    u32 reserved_0;
};

struct [[gnu::packed]] BIOSMemoryMap
{
    u32 n_entries;
    u32 reserved_0;
    BIOSE820MemoryMapEntry entries[];
};

extern volatile BIOSMemoryMap mmap_ent;

struct [[gnu::packed]] ZeroPage32
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr_low;
    u32 uefi_system_table_ptr_high;

    const char *boot_command_line_string_low;
    u32 boot_command_line_string_high;

    const void *boot_code_ptr_low;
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
