#pragma once

#include <utilities/helpers.h++>
#include <utilities/types.h++>

struct [[gnu::packed]] ZeroPage32
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr_low;
    u32 uefi_system_table_ptr_high;

    const char *boot_command_line_string_low;
    u32 boot_command_line_string_high;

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

    u32 boot_flags; // did we boot off of UEFI and shi
    union [[gnu::packed]] ZeroPageData {
        struct [[gnu::packed]] BIOSData
        {
            u8 drive;
        } bios_data;
    };
};
