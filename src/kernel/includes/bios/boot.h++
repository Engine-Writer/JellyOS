#pragma once

#include <utilities/helpers.h++>
#include <utilities/types.h++>

enum class MemoryType : uint32_t
{
    FREE_USE = 1,
    RESERVED = 2,
    ACPI_FREEABLE = 3,
    ACPI_NVS = 4
};

struct [[gnu::packed]] BIOSE820MemoryMapEntry
{
    uint64_t base_addr;
    uint64_t size;
    MemoryType memtype;
    uint32_t reserved_0;
};

struct [[gnu::packed]] BIOSMemoryMap
{
    uint32_t n_entries;
    uint32_t reserved_0;
    BIOSE820MemoryMapEntry entries[];
};

extern volatile BIOSMemoryMap mmap_ent;

struct [[gnu::packed]] ZeroPage32
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr_low;
    uint32_t uefi_system_table_ptr_high;

    const char *boot_command_line_string_low;
    uint32_t boot_command_line_string_high;

    const void *boot_code_ptr_low;
    uint32_t boot_code_ptr_high; // better pray that this shit be 0

    /// @brief Boot Flags, like Boot Method (UEFI, LegacyCSM)
    uint32_t boot_flags;

    union [[gnu::packed]] ZeroPageData
    {
        struct [[gnu::packed]] BIOSData
        {
            uint8_t drive;
        } bios_data;
    };
};

struct [[gnu::packed]] ZeroPage64
{
    const char boot_parition_uuid[16];

    const void *uefi_system_table_ptr;
    const char *boot_command_line_str;
    const void *boot_code_ptr;

    uint32_t boot_flags; // did we boot off of UEFI and shi
    union [[gnu::packed]] ZeroPageData 
    {
        struct [[gnu::packed]] BIOSData
        {
            uint8_t drive;
        } bios_data;
    };
};
