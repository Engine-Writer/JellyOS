#pragma once

#include "cpu_asm.h++"
#include <core/interrupts.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::CPU
{
struct ProcessorInfo
{
    // Vendor and basic information
    alignas(u32) char vendor[13];
    alignas(u32) char brand[49];

    u32 max_basic_leaf;
    u32 max_extended_leaf;

    // CPUID leaf 1: processor signature
    u32 signature;
    u16 family;
    u16 model;
    u8 stepping;
    u8 processor_type;

    // Address capabilities
    u8 physical_address_bits;
    u8 virtual_address_bits;

    // CPUID leaf 1: legacy information
    u8 legacy_brand_index;
    u8 clflush_line_size;
    u8 logical_processor_count;
    u8 initial_apic_id;

    // CPUID leaf 1: features
    u32 features_ecx;
    u32 features_edx;

    // CPUID leaf 7, subleaf 0
    u32 structured_features_ebx;
    u32 structured_features_ecx;
    u32 structured_features_edx;

    // CPUID leaf 7, subleaf 1
    u32 structured_features_7_1_eax;
    u32 structured_features_7_1_ebx;
    u32 structured_features_7_1_ecx;
    u32 structured_features_7_1_edx;

    // Extended processor features
    u32 extended_features_ecx;
    u32 extended_features_edx;

    // XSAVE capabilities (CPUID leaf 0xD, subleaf 0)
    u64 xsave_supported_features;
    u32 xsave_enabled_area_size;
    u32 xsave_max_area_size;

    // XSAVE capabilities (CPUID leaf 0xD, subleaf 1)
    u32 xsave_features_eax;
    u32 xsave_area_size;

    // Extended power management (CPUID 0x80000007)
    u32 power_features_edx;
};
ProcessorInfo get_processor_info();

using CPUIDReturn = CPUIDReturnX86;

static inline u64 get_property(u32 msr)
{
    return get_property_x86(msr);
}

static inline void set_property(u32 msr, u64 value)
{
    set_property_x86(msr, value);
}

static inline void initialize()
{
    ProcessorInfo pinfo = get_processor_info();
    if (pinfo.features_edx & 1)
        initialize_x87();
}

static inline CPUIDReturn cpuid(u32 leaf, u64 subleaf)
{
    CPUIDReturn ret{};
    cpuid_x86(leaf, subleaf, &ret);
    return ret;
}

} // namespace Jelly::Arch::x86::CPU
